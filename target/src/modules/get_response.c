// *******************************************************
// 
// get_response.h
//
// An interface for collecting and formatting device data
// for the fm!get command and sends it as a JSON response
// over serial.
//
// Jack Willson
// Last modified:  19/08/2025
// 
// *******************************************************

#include "get_response.h"
#include "utils/ustdlib.h"

#include "display_manager.h"
// #include "step_counter_manager.h"

#include "serial_manager.h"

#define MAX_SERIAL_STR_LEN 128

void SendGetResponse(uint32_t param) {
    // Collect device data
    uint32_t steps = 190;//GetStepsStepCounter();
    uint32_t distMeters = 200;//GetDistStepCounter(); // meters
    uint32_t stepGoal = 1000;//GetGoalStepCounter();

    char* stepUnit = GetStepUnitStrDisplay();
    char* distUnit = GetDistUnitStrDisplay();
    char* screenName = GetModeStrDisplay();
    char* modeName = GetDebugModeStrDisplay();

    unsigned long msSinceReset = 100;//GetResetTickStepCounter();

    // Format JSON response
    char response[MAX_SERIAL_STR_LEN];
    usprintf(response,
        "{"
            "\"status\":\"ok\","
            "\"steps\":%u,"
            "\"dist\":%u,"
            "\"goal\":%u,"
            "\"stepUnit\":\"%s\","
            "\"distUnit\":\"%s\","
            "\"screen\":\"%s\","
            "\"mode\":\"%s\","
            "\"msSinceReset\":%u"
        "}\r\n",
        steps,
        distMeters,
        stepGoal,
        stepUnit,
        distUnit,
        screenName,
        modeName,
        msSinceReset
    );
    
    // Send response over serial
    SendSerial(response);
}