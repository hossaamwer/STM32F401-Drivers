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

//SPI INIALIZTION PINS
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
	GPIO_Init(&SPIPins);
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
	SPI2handle.SPI_Config.SPI_SSM=SPI_SSM_EN;
	SPI2handle.SPI_Config.SPI_SclkSpeed=SPI_SCLK_SPEED_DIV2;
	SPI2handle.pSPIx=SPI2;
	SPI_Init(&SPI2handle);
}



int main (void){
	SPI_GPIOInits();
	SPI_SSIConfig(SPI2, ENABLE);
	SPI_Inits();

	char UserData[] = "Hello World";
	uint8_t datalen=strlen(UserData);
	while(1){
		SPI_SendData(SPI2,&datalen,1);

		SPI_SendData(SPI2,(uint8_t*) UserData, strlen(UserData));
	}


	//while (1);
	//CLOSE THE SENDING
	//wait until the spi bsy flag is zero
	while (!(SPI2->SR & (1 << SPI_SR_BSY)));
	SPI_PeripheralControl(SPI2, DISABLE);
	return 0;
}
