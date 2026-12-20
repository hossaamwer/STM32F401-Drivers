/*
 * ds1307.c
 *
 *  Created on: Sep 23, 2026
 *      Author: hossa
 */

#include "ds1307.h"

I2C_Handle_t ds1307_i2c_handle;

static void  ds1307_i2c_config(void)
{
	ds1307_i2c_handle.I2C_Config.I2C_AckControl=I2C_ACK_ENABLE;
	ds1307_i2c_handle.I2C_Config.I2C_DeviceAddress=DS1307_I2C_ADDR;
	ds1307_i2c_handle.I2C_Config.I2C_FMDutyCycle=I2C_FM_DUTY_2;
	ds1307_i2c_handle.I2C_Config.I2C_SCLSpeed=DS1307_I2C_SPEED;
	ds1307_i2c_handle.pI2Cx=DS1307_I2C;
	I2C_Init(&ds1307_i2c_handle);

}

static void ds1307_i2c_pins_config(void){
	GPIO_Handle_t I2CPins;
	I2CPins.GPIOx=DS1307_I2C_PORT;
	I2CPins.GPIO_PinConfig.GPIO_PinAltFunMode=4;
	I2CPins.GPIO_PinConfig.GPIO_PinMode=GPIO_MODE_ALTFN;
	I2CPins.GPIO_PinConfig.GPIO_PinOPType=GPIO_OP_TYPE_OD;
	I2CPins.GPIO_PinConfig.GPIO_PinPuPdControl=DS1307_PUPD_CONTROL;
	I2CPins.GPIO_PinConfig.GPIO_PinSpeed=GPIO_SPEED_HIGH;

	//SCL
	I2CPins.GPIO_PinConfig.GPIO_PinNumber=DS1307_I2C_SCL_PIN;
	GPIO_Init(&I2CPins);
	//SDA
	I2CPins.GPIO_PinConfig.GPIO_PinNumber=DS1307_I2C_SDA_PIN;
	GPIO_Init(&I2CPins);
}

uint8_t DS1307_Init(void){
	//configure the I2C GPIO PINS
	ds1307_i2c_pins_config();

	//configure the i2c peripheral
	ds1307_i2c_config();

	//configure the CH bit to be zero
	//make the clock halt zero
	ds1307_write(ds1307_read(DS1307_REG_SECONDS) & 0x7f, DS1307_REG_SECONDS);

	uint8_t clock_state=ds1307_read( DS1307_REG_SECONDS);
	//check weather it's initialized correctly or not
	//read back clock halt
	return (clock_state>>7)&0x1;

}

void ds1307_write(uint8_t value ,uint8_t reg_addr){
	uint8_t tx[2]={reg_addr,value};
	I2C_MasterSendData(&ds1307_i2c_handle, tx, 2, DS1307_I2C_ADDR);
}


uint8_t ds1307_read(uint8_t reg_addr){
	uint8_t tx[]={reg_addr};
	uint8_t data;
	I2C_MasterSendData(&ds1307_i2c_handle, tx, 1, DS1307_I2C_ADDR);
	I2C_MasterReceiveData(&ds1307_i2c_handle, &data, 1, DS1307_I2C_ADDR);
	return data;
}

static uint8_t BinaryToBcd(uint8_t value){
    return ((value / 10) << 4) | (value % 10);
}

void DS1307_SetTime(DS1307_Time_t *time){
    uint8_t data[4];
    data[0] = DS1307_REG_SECONDS;
    data[1] = BinaryToBcd(time->seconds) & 0x7f;
    data[2] = BinaryToBcd(time->minutes);
    data[3] = BinaryToBcd(time->hours);
    if(time->mode_12h != DS1307_TIME_FORMAT_24){
        data[3] |= (1 << 6);
        if(time->mode_12h == DS1307_TIME_FORMAT_12_PM)
            data[3] |= (1 << 5);
    }
    I2C_MasterSendData(&ds1307_i2c_handle, data, 4, DS1307_I2C_ADDR);
}