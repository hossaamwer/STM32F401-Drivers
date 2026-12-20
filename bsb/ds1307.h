/*
 * ds1307.h
 *
 *  Created on: Sep 23, 2026
 *      Author: hossa
 */

#ifndef DS1307_H_
#define DS1307_H_


#include "stm32f401xx.h"

// Register addresses
#define DS1307_REG_SECONDS   0x00
#define DS1307_REG_MINUTES   0x01
#define DS1307_REG_HOURS     0x02
#define DS1307_REG_DAY       0x03
#define DS1307_REG_DATE      0x04
#define DS1307_REG_MONTH     0x05
#define DS1307_REG_YEAR      0x06
#define DS1307_REG_CONTROL   0x07

// I2C configuration
#define DS1307_I2C           I2C1
#define DS1307_PUPD_CONTROL  GPIO_NO_PUPD
#define DS1307_I2C_SPEED     I2C_SCL_SPEED_SM
#define DS1307_I2C_PORT      GPIOB
#define DS1307_I2C_SCL_PIN   GPIO_PIN_NO_6
#define DS1307_I2C_SDA_PIN   GPIO_PIN_NO_7
#define DS1307_I2C_ADDR      0x68

// Time format macros

#define DS1307_TIME_FORMAT_12_AM            0
#define DS1307_TIME_FORMAT_12_PM            1
#define DS1307_TIME_FORMAT_24       		2

// Data structures
typedef struct
{
    uint8_t seconds;
    uint8_t minutes;
    uint8_t hours;
    uint8_t am_pm;
    uint8_t mode_12h;
} DS1307_Time_t;

typedef struct
{
    uint8_t day;
    uint8_t date;
    uint8_t month;
    uint8_t year;
} DS1307_Date_t;



// Initialization
uint8_t DS1307_Init(void);

uint8_t ds1307_read(uint8_t reg_addr);
void ds1307_write(uint8_t value ,uint8_t reg_addr);


// Time functions
void DS1307_SetTime(DS1307_Time_t *time);
void DS1307_GetTime(DS1307_Time_t *time);

// Date functions
void DS1307_SetDate(DS1307_Date_t *date);
void DS1307_GetDate(DS1307_Date_t *date);


#endif /* DS1307_H_ */
