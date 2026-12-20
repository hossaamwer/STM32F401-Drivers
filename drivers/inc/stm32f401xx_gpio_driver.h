/*
 * stm32f401xx_gpio_driver.h
 *
 *  Created on: Aug 22, 2026
 *      Author: hossa
 */

#ifndef INC_STM32F401XX_GPIO_DRIVER_H_
#define INC_STM32F401XX_GPIO_DRIVER_H_
//GPIO MACROS
//@GPIO PINS
#define GPIO_PIN_NO_0		0
#define GPIO_PIN_NO_1		1
#define GPIO_PIN_NO_2		2
#define GPIO_PIN_NO_3		3
#define GPIO_PIN_NO_4		4
#define GPIO_PIN_NO_5		5
#define GPIO_PIN_NO_6		6
#define GPIO_PIN_NO_7		7
#define GPIO_PIN_NO_8		8
#define GPIO_PIN_NO_9		9
#define GPIO_PIN_NO_10		10
#define GPIO_PIN_NO_11		11
#define GPIO_PIN_NO_12		12
#define GPIO_PIN_NO_13		13
#define GPIO_PIN_NO_14		14
#define GPIO_PIN_NO_15		15


//@GPIO INPUT MODES
#define GPIO_MODE_IN 		0
#define GPIO_MODE_OUT 		1
#define GPIO_MODE_ALTFN 	2
#define GPIO_MODE_ANALOG	3
#define GPIO_MODE_IT_FT     4
#define GPIO_MODE_IT_RT		5
#define GPIO_MODE_IT_RFT    6

//@GPIO OUTPUT MODES
#define GPIO_OP_TYPE_PP     0
#define GPIO_OP_TYPE_OD		1

//@GPIO OUTPUT SPEED
#define GPIO_SPEED_LOW      	 0
#define GPIO_SPEED_MEDIUM     	 1
#define GPIO_SPEED_HIGH     	 2
#define GPIO_SPEED_VERYHIGH      3

//@GPIO pull-up/pull-down register
#define GPIO_NO_PUPD		0
#define GPIO_PIN_PU				1
#define GPIO_PIN_PD				2


#include <stm32f401xx.h>

//the configuration of the pin
typedef struct {
    uint8_t GPIO_PinNumber;       // Pin number (0–15) @GPIO PINS
    uint8_t GPIO_PinMode;         // Input, Output, AF, Analog@GPIO INPUT MODES
    uint8_t GPIO_PinSpeed;        // Speed level @GPIO OUTPUT SPEED
    uint8_t GPIO_PinPuPdControl;  // Pull-up/pull-down@GPIO pull-up/pull-down register
    uint8_t GPIO_PinOPType;       // Output type@GPIO OUTPUT MODES
    uint8_t GPIO_PinAltFunMode;   // Alternate function number
} GPIO_PinConfig_t;



//handle structure of the gpio
typedef struct{
	//fist we need a pointer to hold the base ADDR of the GPIO peripheral
	GPIO_RegDef_t *GPIOx;
	GPIO_PinConfig_t GPIO_PinConfig;
}GPIO_Handle_t;

//APIS SUPPORTED

void GPIO_PeriClockControl(GPIO_RegDef_t *pGPIOx,uint8_t EnOrDi);


//GPIO initializtion and Deinitalization
void GPIO_Init(GPIO_Handle_t *pGPIOHandle);
void GPIO_DeInit(GPIO_RegDef_t* pGPIOx);

//Data Read and write

uint8_t GPIO_ReadFromInputPin(GPIO_RegDef_t *pGPIOx,uint8_t PinNumber);
uint16_t GPIO_ReadFromInputPort(GPIO_RegDef_t *pGPIOx);
void GPIO_WriteOutputPin(GPIO_RegDef_t *pGPIOx,uint8_t PinNumber,uint8_t value);
void GPIO_WriteOuputPort(GPIO_RegDef_t *pGPIOx,uint16_t value);
void GPIO_ToggleOutputPin(GPIO_RegDef_t *pGPIOx,uint8_t PinNumber);

//interrupt handling

void GPIO_IRQConfig(uint8_t IRQNumber,uint8_t EnOrDi);
void GPIO_IRQPirorityHandling(uint8_t IRQNumber,uint8_t IRQPirority);
void GPIO_IRQHandling(uint8_t PinNumber);



#endif /* INC_STM32F401XX_GPIO_DRIVER_H_ */
