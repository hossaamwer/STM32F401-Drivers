/*
 * 004SPISend.c
 *
 *  Created on: Aug 31, 2026
 *      Author: hossa
 */
/*SPI2 PERIPHERAL PINS
 * PB12 -> NSS
 * PB13 ->SCLK
 * PB14 ->MISO
 * PB15 ->MOSI
 */

#include <stm32f401xx.h>
#include <string.h>
void delay(int d){
	for(int i=0;i<d*100;i++);
}
//SPI INIALIZTION PINS and interrupt pin initialization
void SPI_GPIOInits(void){
	GPIO_Handle_t SPIPins;
	SPIPins.GPIOx=GPIOB;
	SPIPins.GPIO_PinConfig.GPIO_PinAltFunMode=5;
	SPIPins.GPIO_PinConfig.GPIO_PinMode=GPIO_MODE_ALTFN;
	SPIPins.GPIO_PinConfig.GPIO_PinOPType=GPIO_OP_TYPE_PP;
	SPIPins.GPIO_PinConfig.GPIO_PinPuPdControl=GPIO_NO_PUPD;
	SPIPins.GPIO_PinConfig.GPIO_PinSpeed=GPIO_SPEED_HIGH;

	//NSS
	SPIPins.GPIO_PinConfig.GPIO_PinNumber=GPIO_PIN_NO_12;
	GPIO_Init(&SPIPins);
	//SCLK
	SPIPins.GPIO_PinConfig.GPIO_PinNumber=GPIO_PIN_NO_13;
	GPIO_Init(&SPIPins);
	//MISO
	SPIPins.GPIO_PinConfig.GPIO_PinNumber=GPIO_PIN_NO_14;
	//GPIO_Init(&SPIPins);
	//MOSI
	SPIPins.GPIO_PinConfig.GPIO_PinNumber=GPIO_PIN_NO_15;
	GPIO_Init(&SPIPins);

}
void SPI_Inits(void){
	SPI_Handle_t SPI2handle;
	SPI2handle.SPI_Config.SPI_BusConfig=SPI_BUS_CONFIG_FD;
	SPI2handle.SPI_Config.SPI_CPHA=SPI_CPHA_FIRST_EDGE;
	SPI2handle.SPI_Config.SPI_CPOL=SPI_CPOL_LOW;
	SPI2handle.SPI_Config.SPI_DFF=SPI_DFF_8BITS;//8BITS
	SPI2handle.SPI_Config.SPI_DeviceMode=SPI_DEVICE_MODE_MASTER;
	SPI2handle.SPI_Config.SPI_SSM=SPI_SSM_DI;
	SPI2handle.SPI_Config.SPI_SclkSpeed=SPI_SCLK_SPEED_DIV8;
	SPI2handle.pSPIx=SPI2;
	SPI_Init(&SPI2handle);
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
void Slave_GPIO_InterruptPinInit(void)
{
	GPIO_Handle_t spiIntPin;

	//this is led gpio configuration
	spiIntPin.GPIOx = GPIOB;
	spiIntPin.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_6;
	spiIntPin.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_IT_FT;
	spiIntPin.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_LOW;
	spiIntPin.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_PIN_PU;

	GPIO_Init(&spiIntPin);

	//GPIO_IRQConfig(IRQ_NO_EXTI9_5, EnOrDi)(IRQ_NO_EXTI9_5,NVIC_IRQ_PRI15);
	//GPIO_IRQInterruptConfig(IRQ_NO_EXTI9_5,ENABLE);

}





int main (void){
	SPI_GPIOInits();
	//SPI_SSIConfig(SPI2, ENABLE);
	SPI_Inits();
	led();
	char UserData[] = "Hello World";
	uint8_t datalen=strlen(UserData);
	//SPI_SSIConfig(SPI2, ENABLE);
	SPI2->CR2 |= (1<<SPI_CR2_SSOE);
	SPI_PeripheralControl(SPI2,ENABLE);
	int i=100;
	while(i){
		SPI_SendData(SPI2,&datalen,1);

		SPI_SendData(SPI2,(uint8_t*) UserData, strlen(UserData));
		GPIO_ToggleOutputPin(GPIOC, 13);
		delay(2000);
		i--;
	}


	//while (1);
	//CLOSE THE SENDING
	//wait until the spi bsy flag is zero
	while (!(SPI2->SR & (1 << SPI_SR_BSY)));
	SPI_PeripheralControl(SPI2, DISABLE);
	return 0;
}
