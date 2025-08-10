#ifndef ADC_READ_H_
#define ADC_READ_H_

#include <stdint.h>


void InitADC (void);
void PollADC(void);         // Called periodically at high frequency
uint32_t ReadADC(void);     // Call to read the stored reading
void PollAdcAndUpdateGoal(void);
#endif //ADC_READ_H_
