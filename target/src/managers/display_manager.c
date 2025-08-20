// *******************************************************
// 
// display_manager.c
//
// Handles drawing to the device's screen, given its current state
//
//
// Mae Cradock
// Last modified:  20/08/25
// 
// *******************************************************

#include "stdlib.h"
#include "OrbitOLED/OrbitOLEDInterface.h"
#include "utils/ustdlib.h"

#include "display_manager.h"
#include "step_counter_main.h"
#include "goal_manager.h"
#include "step_manager.h"
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

typedef enum {
    UNITS_SI = 0,       // Steps  /km
    UNITS_ALTERNATE,    // Percent/miles
    UNITS_NUM_TYPES,
} displayUnits_t;

//********************************************************
// Constants and static vars
//********************************************************
#define KM_TO_MILES 62/100 // Multiply by 0.6215 to convert, this should be good enough
#define MS_TO_KMH 36/10
#define TIME_UNIT_SCALE 60
#define MS_PER_SECOND 1000
#define RATE_DISPLAY_UPDATE_HZ 5
#define RTOS_TICK_HZ configTICK_RATE_HZ
#define FLASH_MESSAGE_TIME 2 // seconds
#define DISPLAY_WIDTH 16
#define MAX_STR_LEN 16


// static displayMode_t displayMode = DISPLAY_STEPS;
// static displayUnits_t displayUnits= UNITS_SI;

/*******************************************
 *      Local prototypes
 *******************************************/
extern void vAssertCalled(const char * pcFile, unsigned long ulLine);
static void LineDisplay(char* inStr, uint8_t row, textAlignment_t alignment);
static void ValueDisplay(char* prefix, char* suffix, int32_t value, uint8_t row, textAlignment_t alignment, bool thousandsFormatting);
static void TimeDisplay(char* prefix, uint16_t time, uint8_t row, textAlignment_t alignment);

static displayMode_t displayMode;
static displayUnits_t displayUnits;
static bool debugMode;
static unsigned long flashTicksReamining;
static char *flashMessage;
static SemaphoreHandle_t displayMutex;

// String lookup tables
static const char* stepUnitStrs[UNITS_NUM_TYPES] = {
    "steps",        // UNITS_SI
    "% of goal",    // UNITS_ALTERNATE
};

static const char* distUnitStrs[UNITS_NUM_TYPES] = {
    "km",   // UNITS_SI
    "mi",   // UNITS_ALTERNATE
};

static const char* modeStrs[DISPLAY_NUM_STATES] = {
    "Steps",     // DISPLAY_STEPS
    "Distance",  // DISPLAY_DISTANCE
    "Set Goal",  // DISPLAY_SET_GOAL
    // DISPLAY_NUM_STATES is the size, so no string needed for it
};

static const char* debugModeStrs[2] = {
    "Operational Mode", // false (0)
    "Test Mode",        // true (1)
};


//*****************************************************************************
// Assertions (compile-time checks)
//*****************************************************************************
//*****************************************************************************
// Compile-time assertions
//*****************************************************************************

// Ensure your unit and display lookup tables match the enum sizes
_Static_assert(sizeof(stepUnitStrs)/sizeof(stepUnitStrs[0]) == UNITS_NUM_TYPES, 
               "stepUnitStrs array size must match UNITS_NUM_TYPES");

_Static_assert(sizeof(distUnitStrs)/sizeof(distUnitStrs[0]) == UNITS_NUM_TYPES, 
               "distUnitStrs array size must match UNITS_NUM_TYPES");

_Static_assert(sizeof(modeStrs)/sizeof(modeStrs[0]) == DISPLAY_NUM_STATES, 
               "modeStrs array size must match DISPLAY_NUM_STATES");

_Static_assert(sizeof(debugModeStrs)/sizeof(debugModeStrs[0]) == 2, 
               "debugModeStrs array size must be 2");

// Ensure display width constants are reasonable
_Static_assert(DISPLAY_WIDTH > 0 && MAX_STR_LEN <= DISPLAY_WIDTH, 
               "DISPLAY_WIDTH must be positive and <= MAX_STR_LEN");

// Ensure conversion constants are sane
_Static_assert(KM_TO_MILES == 62/100, "KM_TO_MILES conversion should be approximately 0.6215");
_Static_assert(MS_TO_KMH == 36/10, "MS_TO_KMH is a constant (3.6)");

// Ensure update rates are positive
_Static_assert(RATE_DISPLAY_UPDATE_HZ > 0, "RATE_DISPLAY_UPDATE_HZ must be positive");
_Static_assert(MS_PER_SECOND == 1000, "Im pretty sure theres 1000ms in a second :)");


/*******************************************
 *      Global functions
 *******************************************/
// Init the screen library
void InitDisplay(void)
{
    OLEDInitialise();

    displayMode = DISPLAY_STEPS;
    displayUnits = UNITS_SI;
    debugMode = false;
    flashTicksReamining = 0;
    flashMessage = calloc(MAX_STR_LEN + 1, sizeof(char));
    displayMutex = xSemaphoreCreateMutex();

    configASSERT(flashMessage != NULL); // Ensure memory allocation was successful


}



// Update the display, called on a loop
void UpdateDisplay(deviceStateInfo_t deviceState, uint16_t secondsElapsed)
{

    // Check for flash message override
    if (flashTicksReamining != 0) {
        char* emptyLine = "                ";
        OLEDStringDraw (emptyLine, 0, 0);
        LineDisplay(flashMessage, 1, ALIGN_CENTRE);
        OLEDStringDraw (emptyLine, 0, 2);
        OLEDStringDraw (emptyLine, 0, 3);
        return;
    }


    uint32_t mTravelled = 0; // TODO: If I put this inside the case statement it won't compile. Work out why!
    uint32_t currentGoal = GetCurrentGoal();

    switch (displayMode) {
        case DISPLAY_STEPS:
            LineDisplay("", 0, ALIGN_CENTRE); // Clear the top line
            if (displayUnits == UNITS_SI) {
                ValueDisplay("", "steps", StepCounter_GetSteps(), 1, ALIGN_CENTRE, false);
            } else {
                ValueDisplay("", "% of goal", StepCounter_GetSteps() * 100 / currentGoal, 1, ALIGN_CENTRE, false);
            }
            TimeDisplay("Time:", secondsElapsed, 2, ALIGN_CENTRE);
            break;
        case DISPLAY_DISTANCE:
            TimeDisplay("Time:", secondsElapsed, 1, ALIGN_CENTRE);
            mTravelled = StepCounter_GetSteps() * M_PER_STEP;

            // Protection against division by zero
            uint16_t speed;
            if (secondsElapsed != 0) {
                speed = (mTravelled / secondsElapsed) * MS_TO_KMH; // in km/h
            } else {
                speed = mTravelled * MS_TO_KMH; // if zero seconds elapsed, act as if it's at least one
            }

            if (displayUnits == UNITS_SI) {
                ValueDisplay("Dist:", "km", mTravelled, 0, ALIGN_CENTRE, true);
                ValueDisplay("Speed", "kph", speed, 2, ALIGN_CENTRE, false);
            } else {
                ValueDisplay("Dist:", "mi", mTravelled * KM_TO_MILES, 0, ALIGN_CENTRE, true);
                ValueDisplay("Speed", "mph", speed * KM_TO_MILES, 2, ALIGN_CENTRE, false);
            }

            break;
        case DISPLAY_SET_GOAL:
            LineDisplay("Set goal:", 0, ALIGN_CENTRE);
            ValueDisplay("Current:", "", currentGoal, 2, ALIGN_CENTRE, false);

            // Display the step/distance preview
            char toDraw[DISPLAY_WIDTH+1]; // Must be one character longer to account for EOFs
            uint32_t newGoal = GetNewGoal();
            uint16_t distance = newGoal * M_PER_STEP;
            if (displayUnits != UNITS_SI) {
                distance = distance * KM_TO_MILES;
            }

            // if <10 km/miles, use a decimal point. Otherwise display whole units (to save space)
            if (distance < 10*1000) {
                usnprintf(toDraw, DISPLAY_WIDTH + 1, "%d stps/%d.%01d%s", newGoal, distance / 1000, (distance % 1000)/100, displayUnits == UNITS_SI ? "km" : "mi");
            } else {
                usnprintf(toDraw, DISPLAY_WIDTH + 1, "%d stps/%d%s", newGoal, distance / 1000, displayUnits == UNITS_SI ? "km" : "mi");
            }

            LineDisplay(toDraw, 1, ALIGN_CENTRE);

            break;
        case DISPLAY_NUM_STATES:
            // Optionally handle or ignore
            break;
        default:
            // Optionally handle unexpected values
            break;
    }
    
}


// Display Task
void TaskDisplay(void* args) {
    deviceStateInfo_t *deviceState = GetDeviceState();
    TickType_t lastWakeTime = xTaskGetTickCount();
    while (1) {
        if (flashTicksReamining > 0) {
            flashTicksReamining--;
        }
        uint16_t secondsElapsed = (xTaskGetTickCount() - deviceState->workoutStartTick) / RTOS_TICK_HZ;
        
        // Take the displayMutex for the entire function of display update for a consistant state
        xSemaphoreTake(displayMutex, portMAX_DELAY);
        UpdateDisplay(*deviceState, secondsElapsed);
        xSemaphoreGive(displayMutex);

        vTaskDelayUntil(&lastWakeTime, pdMS_TO_TICKS(MS_PER_SECOND / RATE_DISPLAY_UPDATE_HZ));
        
    }
}

/*******************************************
 *      Local Functions
 *******************************************/
// Draw a line to the OLED screen, with the specified alignment
static void LineDisplay(char* inStr, uint8_t row, textAlignment_t alignment)
{
    // Get the length of the string, but prevent it from being more than DISPLAY_WIDTH chars long
    uint8_t inStrLength = 0;
    while (inStr[inStrLength] != '\0' && inStrLength < DISPLAY_WIDTH) {
        inStrLength++;
    }

    // Create a 16-char long array to write to
    uint8_t i = 0;
    char toDraw[DISPLAY_WIDTH+1]; // Must be one character longer to account for EOFs
    for (i = 0; i < DISPLAY_WIDTH; i++) {
        toDraw[i] = ' ';
    }
    toDraw[DISPLAY_WIDTH] = '\0'; // Set the last character to EOF

    // Set the starting position based on the alignment specified
    uint8_t startPos = 0;
    switch (alignment) {
    case ALIGN_LEFT:
        startPos = 0;
        break;
    case ALIGN_CENTRE:
        startPos = (DISPLAY_WIDTH - inStrLength) /  2;
        break;
    case ALIGN_RIGHT:
        startPos = (DISPLAY_WIDTH - inStrLength);
        break;
    }

    // Copy the string we were given onto the 16-char row
    for (i = 0; i < inStrLength; i++) {
        toDraw[i + startPos] = inStr[i];
    }

    OLEDStringDraw (toDraw, 0, row);
}



// Display a value, with a prefix and suffix
// Can optionally divide the value by 1000, to mimic floats without actually having to use them
static void ValueDisplay(char* prefix, char* suffix, int32_t value, uint8_t row, textAlignment_t alignment, bool thousandsFormatting)
{
    char toDraw[DISPLAY_WIDTH+1]; // Must be one character longer to account for EOFs

    if (thousandsFormatting) {
        // Print a number/1000 to 3dp, with decimal point and sign
        // Use a mega cool ternary operator to decide whether to use a minus sign
        usnprintf(toDraw, DISPLAY_WIDTH + 1, "%s%c%d.%03d %s", prefix, value<0? '-':' ', abs(value / 1000), abs(value) % 1000, suffix);
    } else {
        usnprintf(toDraw, DISPLAY_WIDTH + 1, "%s %d %s", prefix, value, suffix); // Can use %4d if we want uniform spacing
    }

    LineDisplay(toDraw, row, alignment);
}



// Display a given number of seconds, formatted as mm:ss or hh:mm:ss
static void TimeDisplay(char* prefix, uint16_t time, uint8_t row, textAlignment_t alignment)
{
    char toDraw[DISPLAY_WIDTH+1]; // Must be one character longer to account for EOFs
    uint16_t minutes = (time / TIME_UNIT_SCALE) % TIME_UNIT_SCALE;
    uint16_t seconds = time % TIME_UNIT_SCALE;
    uint16_t hours =   time / (TIME_UNIT_SCALE * TIME_UNIT_SCALE);

    if (hours == 0) {
        usnprintf(toDraw, DISPLAY_WIDTH + 1, "%s %01d:%02d", prefix, minutes, seconds);
    } else {
        usnprintf(toDraw, DISPLAY_WIDTH + 1, "%s %01d:%02d:%02d", prefix, hours, minutes, seconds);
    }

    LineDisplay(toDraw, row, alignment);
}


// Flash a message onto the screen, overriding everything else
void FlashMessage(char* toShow)
{
    // Take the displayMutex for the entire function of display update for a consistant state 
    xSemaphoreTake(displayMutex, portMAX_DELAY);

    flashTicksReamining = RATE_DISPLAY_UPDATE_HZ * FLASH_MESSAGE_TIME;

    uint8_t i = 0;
    while (toShow[i] != '\0' && i < MAX_STR_LEN) {
        (flashMessage)[i] = toShow[i];

        i++;
    }

    flashMessage[i] = '\0';

    //Give the displayMutex back to allow other tasks to use it 
    xSemaphoreGive(displayMutex);
}


// Functions to handle commands from the command manager
// These functions are called by the command manager when a command is received

void NextScreenDisplay(uint32_t param)
{
    // Take the displayMutex for the entire function of display update for a consistant state 
    xSemaphoreTake(displayMutex, portMAX_DELAY);

    // Can't use mod, as enums behave like an unsigned int, so (0-1)%n != n-1
    if (displayMode > 0) {
        displayMode--;
    } else {
        displayMode = DISPLAY_NUM_STATES-1;
    }

    //Give the displayMutex back to allow other tasks to use it 
    xSemaphoreGive(displayMutex);
}


void PrevScreenDisplay(uint32_t param)
{   
    // Take the displayMutex for the entire function of display update for a consistant state 
    xSemaphoreTake(displayMutex, portMAX_DELAY);

    // Can't use mod, as enums behave like an unsigned int, so (n+1)%n != 0
    displayMode = (displayMode + 1) % DISPLAY_NUM_STATES;      //flicker when pressing button

    //Give the displayMutex back to allow other tasks to use it 
    xSemaphoreGive(displayMutex);
}

void ChangeUnitsDisplay(uint32_t param)
{
    // Take the displayMutex for the entire function of display update for a consistant state 
    xSemaphoreTake(displayMutex, portMAX_DELAY);

    if (displayUnits == UNITS_SI) {
        displayUnits = UNITS_ALTERNATE;
    } else {
        displayUnits = UNITS_SI;
    }

    //Give the displayMutex back to allow other tasks to use it 
    xSemaphoreGive(displayMutex);
}

void SetDebugModeDisplay(uint32_t param)
{
    // Take the displayMutex for the entire function of display update for a consistant state 
    xSemaphoreTake(displayMutex, portMAX_DELAY);

    if (param == 0) {
        debugMode = false;
    } else {
        debugMode = true;
    }

    //Give the displayMutex back to allow other tasks to use it 
    xSemaphoreGive(displayMutex);
}

displayMode_t GetModeDisplay(void)
{
    xSemaphoreTake(displayMutex, portMAX_DELAY);
    displayMode_t currentMode = displayMode;
    xSemaphoreGive(displayMutex);
    return currentMode;
}

bool GetDebugModeDisplay(void)
{
    xSemaphoreTake(displayMutex, portMAX_DELAY);
    bool currentDebugMode = debugMode;
    xSemaphoreGive(displayMutex);
    return currentDebugMode;
}

void NotifyGoalCompleteDisplay(uint32_t param)
{
    // Flash a message to the screen
    FlashMessage("Goal reached!");

}

void NotifyResetDisplay(uint32_t param)
{
    // Flash a message to the screen
    FlashMessage("Resetting...");
}


// Return strings for displaying names

char* GetStepUnitStrDisplay(void)
{
    xSemaphoreTake(displayMutex, portMAX_DELAY);
    displayUnits_t currentUnits = displayUnits;
    xSemaphoreGive(displayMutex);
    return (char*)stepUnitStrs[currentUnits];
}

char* GetDistUnitStrDisplay(void)
{
    xSemaphoreTake(displayMutex, portMAX_DELAY);
    displayUnits_t currentUnits = displayUnits;
    xSemaphoreGive(displayMutex);
    return (char*)distUnitStrs[currentUnits];
}

char* GetModeStrDisplay(void)
{
    xSemaphoreTake(displayMutex, portMAX_DELAY);
    displayMode_t currentMode = displayMode;
    xSemaphoreGive(displayMutex);
    if (currentMode < DISPLAY_NUM_STATES) {
        return (char*)modeStrs[currentMode];
    }
    return "Unknown Mode"; // safety fallback
}

char* GetDebugModeStrDisplay(void)
{
    xSemaphoreTake(displayMutex, portMAX_DELAY);
    bool currentDebugMode = debugMode;
    xSemaphoreGive(displayMutex);
    return (char*)debugModeStrs[currentDebugMode ? 1 : 0];
}