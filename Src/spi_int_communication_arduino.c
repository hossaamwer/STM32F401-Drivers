
/*SPI2 PERIPHERAL PINS
 * PB12 -> NSS
 * PB13 ->SCLK
 * PB14 ->MISO
 * PB15 ->MOSI
 */

#include <stm32f401xx.h>
#include <string.h>
#include<stdio.h>
#include <stdio.h>

SPI_Handle_t SPI2handle;

#define MAX_LEN 500

char RcvBuff[MAX_LEN];

uint8_t ReadByte;


volatile uint8_t rcvStop = 0;
volatile uint8_t dataAvailable = 0;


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
//interrupt pin configuration
void Slave_GPIO_InterruptPinInit(void)
{
	GPIO_Handle_t spiIntPin;

	//this is led gpio configuration
	spiIntPin.GPIOx = GPIOB;
	spiIntPin.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_5;
	spiIntPin.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_IT_FT;
	spiIntPin.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_HIGH;
	spiIntPin.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_PIN_PD;

	GPIO_Init(&spiIntPin);
	GPIO_IRQPirorityHandling(IRQ_NO_EXTI9_5, 15);
	GPIO_IRQConfig(IRQ_NO_EXTI9_5, ENABLE);

}



int main (void){

	uint8_t dummy = 0xff;

	SPI_GPIOInits();
	SPI_SSIConfig(SPI2, ENABLE);
	SPI_Inits();
	led();
	Slave_GPIO_InterruptPinInit();
	SPI2->CR2 |= (1<<SPI_CR2_SSOE);

	GPIO_IRQConfig(IRQ_NO_SPI2,ENABLE);

	while(1){
		rcvStop = 0;

		while(!dataAvailable); //wait till data available interrupt from transmitter device(slave)

		GPIO_IRQConfig(IRQ_NO_EXTI9_5,DISABLE);

		//enable the SPI2 peripheral
		SPI_PeripheralControl(SPI2,ENABLE);
		while(!rcvStop){
					/* Queue the byte to be sent and received*/
					while (SPI_SendData_IT(&SPI2handle, &dummy, 1) == SPI_BUSY_IN_TX);
					while (SPI_ReceiveData_IT(&SPI2handle, &ReadByte, 1) == SPI_BUSY_IN_RX);

					// ADD THESE TWO LINES: Force the loop to wait until the current byte
					// is fully processed by the IRQ handler before moving to the next one.
					//while(SPI2handle.TxState == SPI_BUSY_IN_TX);
					//while(SPI2handle.RxState == SPI_BUSY_IN_RX);
				}



		// 5. WAIT for the last byte to physically finish leaving the wire
		while(SPI2->SR & (1 << SPI_SR_BSY));

		// 6. DISABLE SPI -> This pulls NSS HIGH, resetting the Arduino for next time
		SPI_PeripheralControl(SPI2, DISABLE);

		printf("Rcvd data = %s\n",RcvBuff);

		dataAvailable = 0;

		GPIO_IRQConfig(IRQ_NO_EXTI9_5,ENABLE);
		GPIO_ToggleOutputPin(GPIOC, 13);
		memset(RcvBuff,0,sizeof(RcvBuff));

		// Wait a bit before allowing another button press
	}



	return 0;
}


void SPI2_IRQHandler(void)
{

	SPI_IRQHandling(&SPI2handle);
}


void SPI_ApplicationEventCallback(SPI_Handle_t *pSPIHandle,uint8_t AppEv)
{
	static uint32_t i = 0;
	/* In the RX complete event , copy data in to rcv buffer . '\0' indicates end of message(rcvStop = 1) */
	if(AppEv == SPI_EVENT_RX_CMPLT)
	{
				RcvBuff[i++] = ReadByte;
				if(ReadByte == '\0' || ( i == MAX_LEN)){
					rcvStop = 1;
					RcvBuff[i-1] = '\0';
					i = 0;
				}
	}

}
/* Slave data available interrupt handler */
void EXTI9_5_IRQHandler(void)
{
	GPIO_ToggleOutputPin(GPIOC, 13);delay(2000);GPIO_ToggleOutputPin(GPIOC, 13);delay(2000);GPIO_ToggleOutputPin(GPIOC, 13);delay(2000);

	GPIO_IRQHandling(GPIO_PIN_NO_5);
	dataAvailable = 1;
}
