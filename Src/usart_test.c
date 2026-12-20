#include "stm32f401xx.h"
#include "stm32f401xx_usart_driver.h"

USART_Handle_t USART2Handle;

void delay(int d) {
    for (volatile int i = 0; i < d * 1000; i++);
}

void USART_GPIOInits(void) {
    // 1. FIX: Enable GPIOA Clock (PA2 = TX, PA3 = RX)
    GPIOA_PCLK_EN();

    GPIO_Handle_t USARTPins;
    USARTPins.GPIOx = GPIOA;
    USARTPins.GPIO_PinConfig.GPIO_PinAltFunMode = 7; // AF7 for USART2
    USARTPins.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_ALTFN;
    USARTPins.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP;
    USARTPins.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_PIN_PU;
    USARTPins.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_HIGH;

    // PA2 -> USART2_TX
    USARTPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_2;
    GPIO_Init(&USARTPins);

    // PA3 -> USART2_RX
    USARTPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_3;
    GPIO_Init(&USARTPins);
}

void USART_Inits(void) {
    // 2. FIX: Enable USART2 Peripheral Clock
    USART2_PCLK_EN();

    USART2Handle.pUSARTx = USART2;
    USART2Handle.USART_Config.USART_Baud = USART_STD_BAUD_9600; // Match Arduino 9600 Baud
    USART2Handle.USART_Config.USART_HWFlowControl = USART_HW_FLOW_CTRL_NONE;
    USART2Handle.USART_Config.USART_Mode = USART_MODE_TXRX;     // FIX: Enable RX and TX
    USART2Handle.USART_Config.USART_NoOfStopBits = USART_STOPBITS_1;
    USART2Handle.USART_Config.USART_ParityControl = USART_PARITY_DISABLE;
    USART2Handle.USART_Config.USART_WordLength = USART_WORDLEN_8BITS;

    USART_Init(&USART2Handle);
}

void led_init(void) {
    GPIOC_PCLK_EN();

    GPIO_Handle_t GPinLed;
    GPinLed.GPIOx = GPIOC;
    GPinLed.GPIO_PinConfig.GPIO_PinNumber = 13;
    GPinLed.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUT;
    GPinLed.GPIO_PinConfig.GPIO_PinOPType = GPIO_OP_TYPE_PP;
    GPinLed.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;
    GPinLed.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_HIGH;

    GPIO_Init(&GPinLed);
}

int main(void) {
    USART_GPIOInits();
    USART_Inits();
    led_init();

    uint8_t rx_byte = 0;

    while (1) {
        // Wait until a byte arrives from the Arduino and receive it
        USART_ReceiveData(&USART2Handle, &rx_byte, 1);

        // Toggle PC13 onboard LED whenever a byte is successfully received
        GPIO_ToggleOutputPin(GPIOC, 13);
    }
    return 0;
}
