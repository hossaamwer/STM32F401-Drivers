#include <stm32f401xx.h>


/*
 *
 * PB6  SCL		A5
 * PB7  SDA     A4
 */
I2C_Handle_t I2C1handle;
uint8_t Tx_buf[32]  = "hossam loves gogo .";

uint8_t FIRST_COMMAND[] = {0x51};
uint8_t SECOND_COMMAND[] = {0x52};


uint8_t data[50];
#define MYADDR SlaveAddr
uint8_t SlaveAddr=0x68;
uint8_t len;
void delay(int d){
	for(int i=0;i<d*100;i++);
}
//I2C INIALIZTION PINS
void I2C_GPIOInits(void){
	GPIO_Handle_t I2CPins;
	I2CPins.GPIOx=GPIOB;
	I2CPins.GPIO_PinConfig.GPIO_PinAltFunMode=4;
	I2CPins.GPIO_PinConfig.GPIO_PinMode=GPIO_MODE_ALTFN;
	I2CPins.GPIO_PinConfig.GPIO_PinOPType=GPIO_OP_TYPE_OD;
	I2CPins.GPIO_PinConfig.GPIO_PinPuPdControl=GPIO_NO_PUPD;
	I2CPins.GPIO_PinConfig.GPIO_PinSpeed=GPIO_SPEED_HIGH;

	//SCL
	I2CPins.GPIO_PinConfig.GPIO_PinNumber=GPIO_PIN_NO_6;
	GPIO_Init(&I2CPins);
	//SDA
	I2CPins.GPIO_PinConfig.GPIO_PinNumber=GPIO_PIN_NO_7;
	GPIO_Init(&I2CPins);

	GPIO_Init(&I2CPins);

}
void I2C_Inits(void){
	I2C1handle.I2C_Config.I2C_AckControl=I2C_ACK_ENABLE;
	I2C1handle.I2C_Config.I2C_DeviceAddress=MYADDR;
	I2C1handle.I2C_Config.I2C_FMDutyCycle=I2C_FM_DUTY_2;
	I2C1handle.I2C_Config.I2C_SCLSpeed=I2C_SCL_SPEED_SM;
	I2C1handle.pI2Cx=I2C1;
	I2C_Init(&I2C1handle);
	I2C1handle.pI2Cx->CR1 &= ~(1 << I2C_CR1_NOSTRETCH); // Enable Clock Stretching
	I2C_IRQInterruptConfig(I2C1_EV_IRQ, ENABLE);
	I2C_IRQInterruptConfig(I2C1_ER_IRQ, ENABLE);
	I2C_SlaveEnableDisableCallbackEvents(I2C1,ENABLE);
}
void led(void){
	GPIO_Handle_t GPinLed;
	GPinLed.GPIOx=GPIOC;
	GPinLed.GPIO_PinConfig.GPIO_PinNumber=13;
	GPinLed.GPIO_PinConfig.GPIO_PinMode=GPIO_MODE_OUT;
	GPinLed.GPIO_PinConfig.GPIO_PinOPType=GPIO_OP_TYPE_PP;
	GPinLed.GPIO_PinConfig.GPIO_PinPuPdControl=GPIO_PIN_PU;
	GPinLed.GPIO_PinConfig.GPIO_PinSpeed=GPIO_SPEED_HIGH;

	GPIO_Init(&GPinLed);
}
//interrupt pin configuration
void button(void)
{
	GPIO_Handle_t I2CIntPin;

	//this is led gpio configuration
	I2CIntPin.GPIOx = GPIOB;
	I2CIntPin.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_5;
	I2CIntPin.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_IN;
	I2CIntPin.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_IN;
	I2CIntPin.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_HIGH;
	I2CIntPin.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_PIN_PU;

	GPIO_Init(&I2CIntPin);

}

int main(void){

	I2C_GPIOInits();
	I2C_Inits();
	led();
	button();



	while(1);
	return 0;
}
void I2C_ApplicationEventCallback(I2C_Handle_t *pI2CHandle,uint8_t event){
	static uint8_t command;
	static uint8_t cnt =0;
	//reading the incomming commands from the arduino
	if (event == I2C_EV_DATA_RCV){
	    delay(10);
		command= I2C_SlaveReceiveData(I2C1);
	}
	else if (event == I2C_EV_DATA_REQ){
		//send the len of the data


		if(command==0x51){

			I2C_SlaveSendData(I2C1,strlen((char*)Tx_buf));
		}
		else if(command ==0x52){
			I2C_SlaveSendData(I2C1, Tx_buf[cnt++]);
		}
	}
	//while the slave is in tx to make it stop
	else if (event == I2C_ERROR_AF){
		command = 0xff;
		cnt = 0;

	}
	else if (event == I2C_EV_STOP){
		//this happens in slave rx

	}

}
void I2C1_EV_IRQHandler(void){
	I2C_EV_IRQHandling(&I2C1handle);
}
void I2C1_ER_IRQHandler(void){
	I2C_ER_IRQHandling(&I2C1handle);
}
