/*
 * stm32f401xx_gpio_driver.c
 *
 *  Created on: Aug 22, 2026
 *      Author: hossa
 */


#include<stm32f401xx.h>
#include <stm32f401xx_gpio_driver.h>



//APIS SUPPORTED
/*
 * @brief Enable or Disable the peripheral clock of a given GPIO port
 * @param pGPIOx : Base address of the GPIO peripheral
 * @param EnOrDi : Enable or Disable macro
 * @return none
 * @note this function must be used before using any GPIO function
 */
void GPIO_PeriClockControl(GPIO_RegDef_t *pGPIOx,uint8_t EnOrDi){
	 if (EnOrDi == ENABLE)
	    {
	        if (pGPIOx == GPIOA) { GPIOA_PCLK_EN(); }
	        else if (pGPIOx == GPIOB) { GPIOB_PCLK_EN(); }
	        else if (pGPIOx == GPIOC) { GPIOC_PCLK_EN(); }
	        else if (pGPIOx == GPIOD) { GPIOD_PCLK_EN(); }
	        else if (pGPIOx == GPIOE) { GPIOE_PCLK_EN(); }
	        else if (pGPIOx == GPIOH) { GPIOH_PCLK_EN(); }
	    }
	    else
	    {
	        if (pGPIOx == GPIOA) { GPIOA_PCLK_DI(); }
	        else if (pGPIOx == GPIOB) { GPIOB_PCLK_DI(); }
	        else if (pGPIOx == GPIOC) { GPIOC_PCLK_DI(); }
	        else if (pGPIOx == GPIOD) { GPIOD_PCLK_DI(); }
	        else if (pGPIOx == GPIOE) { GPIOE_PCLK_DI(); }
	        else if (pGPIOx == GPIOH) { GPIOH_PCLK_DI(); }
	    }
	}


//GPIO initializtion and Deinitalization

/**
 * @brief  Initializes a GPIO pin according to the configuration in the handle.
 * @param  pGPIOHandle : Pointer to GPIO handle structure containing port and pin config
 * @retval None
 *
 * @note   None
 */
void GPIO_Init(GPIO_Handle_t *pGPIOHandle){
	//clock enable
	GPIO_PeriClockControl(pGPIOHandle->GPIOx, ENABLE);
	//CONFIGURE THE MODE OF THE PIN
	//if the pin in normal mode
	uint32_t temp=0;
	if (pGPIOHandle->GPIO_PinConfig.GPIO_PinMode<=GPIO_MODE_ANALOG){
		//set the value of the temp to the actual pin mode
		temp=(pGPIOHandle->GPIO_PinConfig.GPIO_PinMode<<(2*(pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber)));
		//reset mode register
		pGPIOHandle->GPIOx->MODER &=~  (0x3<<(2*(pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber)));
		pGPIOHandle->GPIOx->MODER |= temp;
	}
	else{
			// 1. ENFORCE INPUT MODE: Clear MODER bits so the pin isn't accidentally left as an output
			pGPIOHandle->GPIOx->MODER &= ~(0x3 << (2 * pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber));

			//if it's assigned to failing edge trigger
			if(pGPIOHandle->GPIO_PinConfig.GPIO_PinMode==GPIO_MODE_IT_FT){
				EXTI->FTSR |=(1<<pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
				EXTI->RTSR &=~(1<<pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
			}
			//if it's assigned to rising edge detection
			else if(pGPIOHandle->GPIO_PinConfig.GPIO_PinMode==GPIO_MODE_IT_RT){
				EXTI->RTSR |=(1<<pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
				EXTI->FTSR &=~(1<<pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
			}
			//if it's assigned to rising or failing edge detection
			else if(pGPIOHandle->GPIO_PinConfig.GPIO_PinMode==GPIO_MODE_IT_RFT){
				EXTI->RTSR |=(1<<pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
				EXTI->FTSR |=(1<<pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
			}

			//ENABLE THE PIN MASKING FOR EXTI
			EXTI->IMR |=(1<<pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);

			//CONFIGURE THE REQUIRED PORT
			uint8_t EXTI_INDEX = pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber / 4;
			uint8_t EXTI_SHIFT = 4 * (pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber % 4);
			SYSCFG_PCLK_EN();

			// FIXED: Divide by 0x400 (Hex) to get the correct Port mapping (A=0, B=1, C=2)
			uint32_t PORT = ((uint32_t)pGPIOHandle->GPIOx - GPIOA_BASEADDR) / 0x400;

			SYSCFG->EXTICR[EXTI_INDEX] &=~ (0xf<<EXTI_SHIFT);
			SYSCFG->EXTICR[EXTI_INDEX] |= (PORT<<EXTI_SHIFT);
		}
	//configure the output type
	temp=0;
	temp=(pGPIOHandle->GPIO_PinConfig.GPIO_PinOPType<<(pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber));
	//reset the output type register
	pGPIOHandle->GPIOx->OTYPER &=~  (0x1<<(pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber));
	pGPIOHandle->GPIOx->OTYPER |=temp;

	//configure the output speed
	temp=0;
	temp=(pGPIOHandle->GPIO_PinConfig.GPIO_PinSpeed<<(2*(pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber)));
	//reset the output SPEED register
	pGPIOHandle->GPIOx->OSPEEDR &=~  (0x3<<(2*(pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber)));
	pGPIOHandle->GPIOx->OSPEEDR |=temp;

	//configure the pull up pull down register
	temp=0;
	temp=(pGPIOHandle->GPIO_PinConfig.GPIO_PinPuPdControl<<(2*(pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber)));
	//reset the PUPDR type register
	pGPIOHandle->GPIOx->PUPDR &=~  (0x3<<(2*(pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber)));
	pGPIOHandle->GPIOx->PUPDR |=temp;
	//CONFIGURE THE ALTERNATE FUNCTOIN REGISTER
	if(pGPIOHandle->GPIO_PinConfig.GPIO_PinMode==GPIO_MODE_ALTFN){
		temp =0;
		uint16_t AFIndex=pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber/8;
		uint16_t AFShift=pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber%8;
		AFShift=AFShift*(4);
		temp=(pGPIOHandle->GPIO_PinConfig.GPIO_PinAltFunMode<<(AFShift));
		pGPIOHandle->GPIOx->AF[AFIndex] &=~ (0xf<<(AFShift));
		pGPIOHandle->GPIOx->AF[AFIndex] |= temp;

	}



}
/*
 * @brief Deinitialize a GPIO PORT
 * @param pGPIOx: the gpio port address to access its regesters
 * @retval None
 * @note None\
 */



void GPIO_DeInit(GPIO_RegDef_t* pGPIOx){
		if (pGPIOx == GPIOA) { GPIOA_REG_RESET(); }
	    else if (pGPIOx == GPIOB) { GPIOB_REG_RESET(); }
	    else if (pGPIOx == GPIOC) { GPIOC_REG_RESET(); }
	    else if (pGPIOx == GPIOD) { GPIOD_REG_RESET(); }
	    else if (pGPIOx == GPIOE) { GPIOE_REG_RESET(); }
	    else if (pGPIOx == GPIOH) { GPIOH_REG_RESET(); }
}

//Data Read and write

uint8_t GPIO_ReadFromInputPin(GPIO_RegDef_t *pGPIOx,uint8_t PinNumber){
	uint8_t value =(uint8_t)(pGPIOx->IDR>>PinNumber)&(0x1);
	return value;
}
uint16_t GPIO_ReadFromInputPort(GPIO_RegDef_t *pGPIOx){
	uint16_t value =(uint16_t)pGPIOx->IDR;
	return value;
}

void GPIO_WriteOutputPin(GPIO_RegDef_t *pGPIOx,uint8_t PinNumber,uint8_t value){
	//set the pin
	if(value==GPIO_PIN_SET){
		pGPIOx->ODR |= (1<<PinNumber);
	}
	else{
		//reset the pin
		pGPIOx->ODR &=~ (1<<PinNumber);
	}
}
void GPIO_WriteOuputPort(GPIO_RegDef_t *pGPIOx,uint16_t value){
	pGPIOx->ODR = value;
}
void GPIO_ToggleOutputPin(GPIO_RegDef_t *pGPIOx,uint8_t PinNumber){
	//XOR the pin
	pGPIOx->ODR ^= (1<<PinNumber);
}

//interrupt handling

void GPIO_IRQConfig(uint8_t IRQNumber,uint8_t EnOrDi){
	{
	    if (EnOrDi == ENABLE)
	    {
	        if (IRQNumber <= 31)
	        {
	            *NVIC_ISER0 |= (1 << IRQNumber);
	        }
	        else if (IRQNumber > 31 && IRQNumber < 64)
	        {
	            *NVIC_ISER1 |= (1 << (IRQNumber % 32));
	            //*NVIC_ICER1 &=~ (1 << (IRQNumber % 32));
	        }
	        else if (IRQNumber >= 64 && IRQNumber < 96)
	        {
	            *NVIC_ISER2 |= (1 << (IRQNumber % 32));
	        }
	    }
	    else
	    {
	        if (IRQNumber <= 31)
	        {
	            *NVIC_ICER0 = (1 << IRQNumber);
	        }
	        else if (IRQNumber > 31 && IRQNumber < 64)
	        {
	            *NVIC_ICER1 = (1 << (IRQNumber % 32));
	        }
	        else if (IRQNumber >= 64 && IRQNumber < 96)
	        {
	            *NVIC_ICER2 = (1 << (IRQNumber % 32));
	        }
	    }
	}

}


void GPIO_IRQPirorityHandling(uint8_t IRQNumber,uint8_t IRQPirority){
	uint8_t IPR_INDEX=IRQNumber/4;
	uint8_t IPR_SECTION=IRQNumber%4;
	uint8_t SHIFT=IPR_SECTION*8+(8-NO_PR_BITS_IMPLEMENTED);
	*(NVIC_IPR +IPR_INDEX) &=~ (0xf<<SHIFT);
	*(NVIC_IPR +IPR_INDEX) |= (IRQPirority<<SHIFT);


}
void GPIO_IRQHandling(uint8_t PinNumber){
	if(EXTI->PR & (1<<PinNumber)){
		EXTI->PR = (1<<PinNumber);
	}
}

