#include <stm32f401xx.h>


/*
 *
 * PB6  SCL		A5
 * PB7  SDA     A4
 */
I2C_Handle_t I2C1handle;

uint8_t data[]="hossam loves gogo";
uint8_t SlaveAddr=0x68;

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
	I2C1handle.I2C_Config.I2C_DeviceAddress=56;
	I2C1handle.I2C_Config.I2C_FMDutyCycle=I2C_FM_DUTY_2;
	I2C1handle.I2C_Config.I2C_SCLSpeed=I2C_SCL_SPEED_SM;
	I2C1handle.pI2Cx=I2C1;
	I2C_Init(&I2C1handle);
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
	I2CIntPin.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_IT_FT;
	//I2CIntPin.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_IN;
	I2CIntPin.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_HIGH;
	I2CIntPin.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_PIN_PU;

	GPIO_Init(&I2CIntPin);
	GPIO_IRQPirorityHandling(IRQ_NO_EXTI9_5, 15);
	GPIO_IRQConfig(IRQ_NO_EXTI9_5, ENABLE);

}

int main(void){

	I2C_GPIOInits();
	I2C_Inits();
	led();
	button();
	while(1);
	return 0;
}
void EXTI9_5_IRQHandler(void){
	GPIO_IRQHandling(GPIO_PIN_NO_5);
	I2C_MasterSendData(&I2C1handle, data, sizeof(data), SlaveAddr);
	GPIO_ToggleOutputPin(GPIOC, 13);
	delay(10000);
}

