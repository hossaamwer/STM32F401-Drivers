/*
 * main.c
 *
 *  Created on: Aug 23, 2026
 *      Author: hossa
 */
void delay(int d){
	for(int i=0;i<d*100;i++);
}
#include <stm32f401xx.h>
int main(void){
	GPIO_Handle_t GPinLed;
	GPinLed.GPIOx=GPIOC;
	GPinLed.GPIO_PinConfig.GPIO_PinNumber=13;
	GPinLed.GPIO_PinConfig.GPIO_PinMode=GPIO_MODE_OUT;
	GPinLed.GPIO_PinConfig.GPIO_PinOPType=GPIO_OP_TYPE_PP;
	GPinLed.GPIO_PinConfig.GPIO_PinPuPdControl=GPIO_PIN_PU;
	GPinLed.GPIO_PinConfig.GPIO_PinSpeed=GPIO_SPEED_LOW;

	GPIO_Init(&GPinLed);
	while(1){
		//GPIO_ToggleOutputPin(GPIOC, 13);
		//delay(5000);
		GPIO_WriteOutputPin(GPIOC, 13,0);
		delay(5000);
		GPIO_WriteOutputPin(GPIOC, 13,1);
		delay(5000);

	}


	return 0;
}

