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
	SPI2handle.SPI_Config.SPI_SclkSpeed=SPI_SCLK_SPEED_DIV256;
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
void button(void){
	GPIO_Handle_t button;
	button.GPIOx=GPIOA;
	button.GPIO_PinConfig.GPIO_PinNumber=10;
	button.GPIO_PinConfig.GPIO_PinMode=GPIO_MODE_IN;
	button.GPIO_PinConfig.GPIO_PinPuPdControl=GPIO_PIN_PU;
	button.GPIO_PinConfig.GPIO_PinSpeed=GPIO_SPEED_HIGH;
	GPIO_Init(&button);
}

int main (void){
	SPI_GPIOInits();
	//SPI_SSIConfig(SPI2, ENABLE);
	SPI_Inits();
	led();
	button();
	char UserData[] = "--hossam ahmed--";
	uint8_t RxData[10] = {0}; // Buffer to catch the Arduino's response
	SPI_SSIConfig(SPI2, ENABLE);
	SPI2->CR2 |= (1<<SPI_CR2_SSOE);
	SPI_PeripheralControl(SPI2,ENABLE);
	// 1. REMOVE SPI_PeripheralControl(SPI2,ENABLE); from here.

	int i=1;
	while(1){ // Changed to while(1) for infinite testing

		// Wait for button press (Assumes button pulls LOW when pressed)
		while(GPIO_ReadFromInputPin(GPIOA, 10));
		delay(1000); // Debounce delay

		// 2. Clear the receive buffer so old data doesn't mix with new data
		memset(RxData, 0, sizeof(RxData));

		// 3. ENABLE SPI -> This pulls NSS LOW and wakes up the Arduino
		SPI_PeripheralControl(SPI2, ENABLE);

		// 4. Send and Receive the data
		//SPI_TransmitReceive(SPI2, (uint8_t*)UserData, RxData, strlen(UserData), sizeof(RxData));
		SPI_SendData(SPI2,(uint8_t*) UserData, strlen(UserData));
		SPI_ReceiveData(SPI2, RxData,10);
		// 5. WAIT for the last byte to physically finish leaving the wire
		while(SPI2->SR & (1 << SPI_SR_BSY));

		// 6. DISABLE SPI -> This pulls NSS HIGH, resetting the Arduino for next time
		SPI_PeripheralControl(SPI2, DISABLE);

		GPIO_ToggleOutputPin(GPIOC, 13);

		// Wait a bit before allowing another button press
		delay(2000);
	}



	return 0;
}
