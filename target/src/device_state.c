// Temporary file for device state information

#include "device_state.h"

deviceStateInfo_t deviceState; // Stored as one global so it can be accessed by other helper libs within this main module

deviceStateInfo_t* GetDeviceState(void) {
    return &deviceState;
}