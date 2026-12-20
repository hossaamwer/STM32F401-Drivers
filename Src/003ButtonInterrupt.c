/*
 * main.c
 *
 *  Created on: Aug 23, 2026
 *      Author: hossa
 */
#define PIN 13
void delay(int d){
	for(int i=0;i<d*100;i++);
}
#include <stm32f401xx.h>
#include <string.h>

//memset(address,values,sizeof(address))
int main(void){
	//LED
	GPIO_Handle_t GPinLed;

	GPinLed.GPIOx=GPIOC;
	GPinLed.GPIO_PinConfig.GPIO_PinNumber=13;
	GPinLed.GPIO_PinConfig.GPIO_PinMode=GPIO_MODE_OUT;
	GPinLed.GPIO_PinConfig.GPIO_PinOPType=GPIO_OP_TYPE_PP;
	GPinLed.GPIO_PinConfig.GPIO_PinPuPdControl=GPIO_NO_PUPD;
	GPinLed.GPIO_PinConfig.GPIO_PinSpeed=GPIO_SPEED_HIGH;
	//button
	GPIO_Handle_t button;

	button.GPIOx=GPIOB;
	button.GPIO_PinConfig.GPIO_PinNumber=PIN;
	button.GPIO_PinConfig.GPIO_PinMode=GPIO_MODE_IT_RT;
	button.GPIO_PinConfig.GPIO_PinPuPdControl=GPIO_PIN_PU;
	button.GPIO_PinConfig.GPIO_PinSpeed=GPIO_SPEED_HIGH;



	GPIO_Init(&GPinLed);
	GPIO_Init(&button);
	GPIO_IRQConfig(IRQ_NO_EXTI15_10, ENABLE);
	GPIO_IRQPirorityHandling(PIN, 15);
	while(1){


	}




	return 0;
}

void EXTI15_10_IRQHandler(void){
	delay(800);
	GPIO_IRQHandling(PIN);
	GPIO_ToggleOutputPin(GPIOC, 13);
	//delay(200);
}
