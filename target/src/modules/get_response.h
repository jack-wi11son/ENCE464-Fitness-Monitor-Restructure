#ifndef GET_RESPONSE_H_
#define GET_RESPONSE_H_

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

#include <stdint.h>

void SendGetResponse(uint32_t param);


#endif // GET_RESPONSE_H_