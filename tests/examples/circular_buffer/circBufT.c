// *******************************************************
// 
// circBufT.c
//
// Support for a circular buffer of uint32_t values on the 
//  Tiva processor.
// P.J. Bones UCECE
// Last modified:  8.3.2017
// 
// *******************************************************

/**
 * This module is designed to be used with FreeRTOS.
 * However, to simplify testing, we use standard library
 * dynamic memory handling functions so that we can run
 * the tests on a host computer.
 */
#ifdef UNIT_TEST
#include <stdlib.h>
#define MALLOC(size) malloc((size))
#define CALLOC(number, size) calloc((number), (size))  
#define FREE(ptr) free((ptr))
#else
#include <FreeRTOS.h>
#define MALLOC(size) pvPortMalloc((size))
#define CALLOC(number, size) pvPortCalloc((number), (size))  
#define FREE(ptr) vPortFree((ptr))
#endif


#include <stdint.h>
#include <stdbool.h>
#include "stdlib.h"
#include "circBufT.h"

struct circBuf {
	uint32_t size;		// Number of entries in buffer
	uint32_t windex;	// index for writing, mod(size)
	uint32_t rindex;	// index for reading, mod(size)
	int32_t *data;		// pointer to the data
};

static bool isBufEmpty (circBuf buffer);
static bool isBufFull (circBuf buffer);

// *******************************************************
// initCircBuf: Initialise the circBuf instance. Reset both indices to
// the start of the buffer.  Dynamically allocate and clear the the 
// memory and return a pointer for the data.  Return NULL if 
// allocation fails.
circBuf
initCircBuf (uint32_t capacity)
{
	if (capacity == 0 || capacity > UINT8_MAX)
	{
		return NULL;
	}

	circBuf buffer = MALLOC(sizeof(struct circBuf));

	buffer->windex = 0;
	buffer->rindex = 0;
	// need an extra element to distinguish between empty and full
	buffer->size = capacity + 1; 
	buffer->data = 
        (int32_t *) CALLOC (buffer->size, sizeof(int32_t));
	return buffer;
}
   // Note use of calloc() to clear contents.

// *******************************************************
// writeCircBuf: insert entry at the current windex location,
// advance windex, modulo (buffer size).
void
writeCircBuf (circBuf buffer, int32_t entry)
{
	if (isBufFull(buffer))
		return;

	buffer->data[buffer->windex] = entry;
	buffer->windex++;
	if (buffer->windex >= buffer->size)
	   buffer->windex = 0;
}

// *******************************************************
// readCircBuf: return entry at the current rindex location,
// advance rindex, modulo (buffer size). The function deos not check
// if reading has advanced ahead of writing.
int32_t
readCircBuf (circBuf buffer)
{
	if (isBufEmpty(buffer))
		return 0;

	int32_t entry = buffer->data[buffer->rindex];
	buffer->rindex++;
	if (buffer->rindex >= buffer->size)
	   	buffer->rindex = 0;
    return entry;
}

// *******************************************************
// freeCircBuf: Releases the memory allocated to the buffer data,
// sets pointer to NULL and other fields to 0. The buffer can
// re-initialised by another call to initCircBuf().
void
freeCircBuf (circBuf buffer)
{
	if(buffer == NULL) 
		return;

	buffer->windex = 0;
	buffer->rindex = 0;
	buffer->size = 0;

	if (buffer->data != NULL)
	{
		FREE (buffer->data);
		buffer->data = NULL;
	}
	
	FREE (buffer);
}

static bool isBufEmpty (circBuf buffer)
{
	return (buffer->rindex == buffer->windex);
}

static bool isBufFull (circBuf buffer)
{
	return ((buffer->rindex == 0) && (buffer->windex == buffer->size-1))
		|| (buffer->rindex == (buffer->windex + 1));
}
