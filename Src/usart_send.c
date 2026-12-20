#include <stm32f401xx.h>


/*
 *AF7
 *usart 1
 *PB6    TX
 *PB7    RX
 *
 */
USART_Handle_t USART1Handle;
uint8_t tx_data[] = "Hello Arduino\n";
uint8_t rx_buffer[10]; // Buffer for response from Arduino;
void delay(int d){
	for(int i=0;i<d*100;i++);
}
//USARTPins INIALIZTION
void USART_GPIOInits(void){
	GPIO_Handle_t USARTPins;
	USARTPins.GPIOx=GPIOB;
	USARTPins.GPIO_PinConfig.GPIO_PinAltFunMode=7;
	USARTPins.GPIO_PinConfig.GPIO_PinMode=GPIO_MODE_ALTFN;
	USARTPins.GPIO_PinConfig.GPIO_PinOPType=GPIO_OP_TYPE_PP;
	USARTPins.GPIO_PinConfig.GPIO_PinPuPdControl=GPIO_PIN_PU;
	USARTPins.GPIO_PinConfig.GPIO_PinSpeed=GPIO_SPEED_HIGH;

	//TX
	USARTPins.GPIO_PinConfig.GPIO_PinNumber=GPIO_PIN_NO_6;
	GPIO_Init(&USARTPins);
	//RX
	USARTPins.GPIO_PinConfig.GPIO_PinNumber=GPIO_PIN_NO_7;
	GPIO_Init(&USARTPins);

}
void USART_Inits(void){
	USART1Handle.pUSARTx=USART1;
	USART1Handle.USART_Config.USART_Baud=USART_STD_BAUD_9600;
	USART1Handle.USART_Config.USART_HWFlowControl=USART_HW_FLOW_CTRL_NONE;
	USART1Handle.USART_Config.USART_Mode=USART_MODE_TXRX;
	USART1Handle.USART_Config.USART_NoOfStopBits=USART_STOPBITS_1;
	USART1Handle.USART_Config.USART_ParityControl=USART_PARITY_DISABLE;
	USART1Handle.USART_Config.USART_WordLength=USART_WORDLEN_8BITS;
	USART_Init(&USART1Handle);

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
	GPIO_Handle_t USARTIntPin;

	//this is led gpio configuration
	USARTIntPin.GPIOx = GPIOB;
	USARTIntPin.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_5;
	USARTIntPin.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_IN;
	USARTIntPin.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_IN;
	USARTIntPin.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_HIGH;
	USARTIntPin.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_PIN_PU;

	GPIO_Init(&USARTIntPin);
	//GPIO_IRQPirorityHandling(IRQ_NO_EXTI9_5, 15);
	//GPIO_IRQConfig(IRQ_NO_EXTI9_5, ENABLE);

}

int main(void){

	USART_GPIOInits();
	USART_Inits();
	led();
	button();



	while(1){
		// Wait until PB5 button is pressed (goes LOW)
		        while (GPIO_ReadFromInputPin(GPIOB, 5) == SET);

		        delay(50); // Button debounce

		        GPIO_ToggleOutputPin(GPIOC, 13); // Toggle LED on send

		        // 1. Send message to Arduino
		        USART_SendData(&USART1Handle, tx_data, strlen((char*)tx_data));

		        // 2. Receive 5 bytes back from Arduino ("ACK15")
		        memset(rx_buffer, 0, sizeof(rx_buffer));
		        USART_ReceiveData(&USART1Handle, rx_buffer, 5);

		        delay(500); // Cooldown before checking button again
	}
	return 0;
}

