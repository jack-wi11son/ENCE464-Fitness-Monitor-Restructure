#ifndef I2C_DRIVER_H_
#define I2C_DRIVER_H_

// *******************************************************
// 
// i2c_driver.h
//
// Support for communicating with peripherals
//
// Mae Cradock
// Last modified:  18/8/25
// 
// *******************************************************


/*
 * I2C Control
 */
#define I2CPort         GPIO_PORTB_BASE
#define I2CSDAPort      GPIO_PORTB_BASE
#define I2CSCLPort      GPIO_PORTB_BASE
#define I2CSDA_PIN      GPIO_PIN_3
#define I2CSCL_PIN      GPIO_PIN_2
#define I2CSCL          GPIO_PB2_I2C0SCL
#define I2CSDA          GPIO_PB3_I2C0SDA
#define READ            1
#define WRITE           0

void DelayMsI2C(void);
char GenTransmitI2C(char * pbData, int32_t cSize, bool fRW, char bAddr);
bool GenIsNotIdleI2C();


#endif /* I2C_DRIVER_H_ */
