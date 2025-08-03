#ifndef ADC_READ_H_
#define ADC_READ_H_

#include <stdint.h>


void initADC (void);
void pollADC(void);         // Called periodically at high frequency
uint32_t readADC(void);     // Call to read the stored reading

#endif //ADC_READ_H_
