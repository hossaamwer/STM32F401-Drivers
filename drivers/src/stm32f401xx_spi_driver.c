

#include <stm32f401xx_spi_driver.h>
///////////////////////////////////////////////////////
//API FUNCTIONALITIES
//APIS SUPPORTED
////////////////////////////////////////////////////////


//helper functions

__attribute__((weak)) void SPI_ApplicationEventCallback(SPI_Handle_t *pHandle, uint8_t AppEvent)
{
    // User-defined: handle TX complete, RX complete, or error
}

static void SPI_TXE_InterruptHandle(SPI_Handle_t *pHandle)
{
    if (pHandle->TxLen > 0)
    {
    	//8 bits case
    	if(!(pHandle->pSPIx->CR1 & (1 << SPI_CR1_DFF))){
            pHandle->pSPIx->DR = *pHandle->pTxBuffer;
            pHandle->pTxBuffer++;
            pHandle->TxLen--;
    	}
    	else{
            pHandle->pSPIx->DR = *((uint16_t*)(pHandle->pTxBuffer));
            pHandle->pTxBuffer+=2;
            pHandle->TxLen-=2;
    	}

    }

    // If all data sent
    if (pHandle->TxLen == 0)
    {
        // Disable TXE interrupt
        pHandle->pSPIx->CR2 &= ~(1 << SPI_CR2_TXEIE);
        pHandle->TxState = SPI_READY;

        // Notify application layer
        SPI_ApplicationEventCallback(pHandle, SPI_EVENT_TX_CMPLT);
    }
}

static void SPI_OVR_ERR_InterruptHandle(SPI_Handle_t *pHandle)
{
    uint8_t temp;
    // Clear OVR flag by reading SR and DR
    temp = pHandle->pSPIx->SR;
    temp = pHandle->pSPIx->DR;
    (void)temp; // Prevent unused variable warning

    // Notify application layer
    SPI_ApplicationEventCallback(pHandle, SPI_EVENT_OVR_ERR);
}

static void SPI_RXNE_InterruptHandle(SPI_Handle_t *pHandle)
{
    if (pHandle->RxLen > 0)
    {
    	//if 8bits
    	if(!(pHandle->pSPIx->CR1 & (1 << SPI_CR1_DFF))){
            // Read data from DR
            *pHandle->pRxBuffer = (uint8_t)pHandle->pSPIx->DR;
            pHandle->pRxBuffer++;
            pHandle->RxLen--;
    	}
    	else{
    		*(uint16_t*)pHandle->pRxBuffer = (uint16_t)pHandle->pSPIx->DR;
			pHandle->pRxBuffer+=2;
			pHandle->RxLen-=2;
    	}

    }

    // If all data received
    if (pHandle->RxLen == 0)
    {
        // Disable RXNE interrupt
        pHandle->pSPIx->CR2 &= ~(1 << SPI_CR2_RXNEIE);
        pHandle->RxState = SPI_READY;

        // Notify application layer
        SPI_ApplicationEventCallback(pHandle, SPI_EVENT_RX_CMPLT);
    }
}

///////////////////////////////////////////////////////////////////////////


void SPI_PeriClockControl(SPI_RegDef_t* pSPIx, uint8_t EnOrDi)
{
    if(EnOrDi == ENABLE)
    {
        if(pSPIx == SPI1)
        {
            SPI1_PCLK_EN();   // Macro to enable SPI1 clock
        }
        else if(pSPIx == SPI2)
        {
            SPI2_PCLK_EN();   // Macro to enable SPI2 clock
        }
        else if(pSPIx == SPI3)
        {
            SPI3_PCLK_EN();   // Macro to enable SPI3 clock
        }
    }
    else
    {
        if(pSPIx == SPI1)
        {
            SPI1_PCLK_DI();   // Macro to disable SPI1 clock
        }
        else if(pSPIx == SPI2)
        {
            SPI2_PCLK_DI();   // Macro to disable SPI2 clock
        }
        else if(pSPIx == SPI3)
        {
            SPI3_PCLK_DI();   // Macro to disable SPI3 clock
        }
    }
}


//GPIO initializtion and Deinitalization
void SPI_DeInit(SPI_RegDef_t* pSPIx){
    if(pSPIx == SPI1)
    {
        SPI1_REG_RESET();
    }
    else if(pSPIx == SPI2)
    {
        SPI2_REG_RESET();
    }
    else if(pSPIx == SPI3)
    {
        SPI3_REG_RESET();
    }
}

void SPI_Init(SPI_Handle_t *pSPIHandle){
	  // 1. Enable clock
	SPI_PeriClockControl(pSPIHandle->pSPIx, ENABLE);

	uint32_t tempreg = 0;

	// 2. Device mode
	    tempreg |= (pSPIHandle->SPI_Config.SPI_DeviceMode << SPI_CR1_MSTR);

	// 3. Bus config
	    if(pSPIHandle->SPI_Config.SPI_BusConfig == SPI_BUS_CONFIG_FD){
	    	tempreg &= ~(1 << SPI_CR1_BIDIMODE);
	    }

	    else if(pSPIHandle->SPI_Config.SPI_BusConfig == SPI_BUS_CONFIG_HD){
	    	tempreg |= (1 << SPI_CR1_BIDIMODE);
	    }

	    else if(pSPIHandle->SPI_Config.SPI_BusConfig == SPI_BUS_CONFIG_SIMPLEX_RXONLY){
	    	tempreg &= ~(1 << SPI_CR1_BIDIMODE);
			tempreg |= (1 << SPI_CR1_RXONLY);
	    }


	// 4. Baud rate
	    tempreg |= (pSPIHandle->SPI_Config.SPI_SclkSpeed << SPI_CR1_BR);

	// 5. CPOL & CPHA
	    tempreg |= (pSPIHandle->SPI_Config.SPI_CPOL << SPI_CR1_CPOL);
	    tempreg |= (pSPIHandle->SPI_Config.SPI_CPHA << SPI_CR1_CPHA);

	// 6. DFF
	    tempreg |= (pSPIHandle->SPI_Config.SPI_DFF << SPI_CR1_DFF);

	// 7. SSM
	    tempreg |= (pSPIHandle->SPI_Config.SPI_SSM << SPI_CR1_SSM);

	// Write to CR1,
	    pSPIHandle->pSPIx->CR1 = tempreg;
	    // 8. Enable SPI

	    // If SSM is enabled, set SSI before enabling SPE
	    if (pSPIHandle->SPI_Config.SPI_SSM) {
	        pSPIHandle->pSPIx->CR1 |= (1 << SPI_CR1_SSI);
	    }
	    SPI_PeripheralControl(pSPIHandle->pSPIx, ENABLE);
	}

//SNED AND RECEIVE DATA
void SPI_SendData(SPI_RegDef_t* pSPIx,uint8_t *pTxBuffer,uint32_t Len){
	//while there is something to send and the buffer is empty
	while(Len>0 ){
		//it's called blocking type pooling as it blocks other functions until this function return due to this while loop
		while(!(pSPIx->SR &(1<<SPI_SR_TXE) ));//wait until the tx buffer becomes empty
		//if the mode is 8 bit
		if(!(pSPIx->CR1&(1<<SPI_CR1_DFF))){
			pSPIx->DR=*pTxBuffer;
			pTxBuffer++;
			Len--;
		}
		//if the DDF is 16 bit
		else{
			pSPIx->DR=*((uint16_t*) pTxBuffer);
			pTxBuffer += 2;
			Len-=2;
		}
	}


}
/*
void SPI_SendData(SPI_RegDef_t* pSPIx, uint8_t *pTxBuffer, uint32_t Len){
    while(Len > 0){
        // 1. Wait until TX buffer is empty
        while(!(pSPIx->SR & (1 << SPI_SR_TXE)));

        // 2. Load the data into the data register
        if(!(pSPIx->CR1 & (1 << SPI_CR1_DFF))){
            pSPIx->DR = *pTxBuffer;
            pTxBuffer++;
            Len--;
        }
        else{
            pSPIx->DR = *((uint16_t*) pTxBuffer);
            pTxBuffer += 2;  // FIXED: Correct pointer increment for 16-bit
            Len -= 2;
        }

        // 3. FLUSH THE RX BUFFER TO PREVENT OVERRUN (OVR) ERROR
        // Wait for the dummy byte to arrive from the slave, then read it to clear RXNE
        while(!(pSPIx->SR & (1 << SPI_SR_RXNE)));
        uint32_t dummyRead = pSPIx->DR;
        (void)dummyRead; // Cast to void to prevent unused variable compiler warnings
    }
}
*/
void SPI_ReceiveData(SPI_RegDef_t* pSPIx,uint8_t *pRxBuffer,uint32_t Len){
	//while there is something to send and the buffer is empty
	while(Len>0 ){
		//it's called blocking type pooling as it blocks other functions until this function return due to this while loop
		pSPIx->DR = pSPIx->DR;
		while(!(pSPIx->SR &(1<<SPI_SR_RXNE) ));//wait until the rx buffer becomes busy
		//if the mode is 8 bit
		if(!(pSPIx->CR1&(1<<SPI_CR1_DFF))){
			*pRxBuffer=(pSPIx->DR);
			pRxBuffer++;
			Len--;
		}
		//if the DDF is 16 bit
		else{
			*((uint16_t*) pRxBuffer) = pSPIx->DR;
			pRxBuffer += 2;
			Len-=2;
		}
	}
}


void SPI_TransmitReceive(SPI_RegDef_t* pSPIx, uint8_t *pTxBuffer, uint8_t *pRxBuffer, uint32_t TxLen, uint32_t RxMaxLen) {
    while(TxLen > 0) {
        // 1. Wait for TX buffer to be empty
        while(!(pSPIx->SR & (1 << SPI_SR_TXE)));

        // 2. Write the actual data byte
        if(!(pSPIx->CR1 & (1 << SPI_CR1_DFF))) {
            pSPIx->DR = *pTxBuffer;
            pTxBuffer++;
        } else {
            pSPIx->DR = *((uint16_t*) pTxBuffer);
            pTxBuffer += 2;
        }

        // 3. Wait for the slave's simultaneous byte to arrive
        while(!(pSPIx->SR & (1 << SPI_SR_RXNE)));

        // 4. Fetch the byte to clear RXNE, but only save if space exists
        if(!(pSPIx->CR1 & (1 << SPI_CR1_DFF))) {
            uint8_t dummyRead = pSPIx->DR;
            if (RxMaxLen > 0) {
                *pRxBuffer = dummyRead;
                pRxBuffer++;
                RxMaxLen--;
            }
            TxLen--;
        } else {
            uint16_t dummyRead = pSPIx->DR;
            if (RxMaxLen >= 2) {
                *((uint16_t*) pRxBuffer) = dummyRead;
                pRxBuffer += 2;
                RxMaxLen -= 2;
            }
            TxLen -= 2;
        }
    }
}/*
void SPI_ReceiveData(SPI_RegDef_t* pSPIx, uint8_t *pRxBuffer, uint32_t Len){
    while(Len > 0){
        // 1. Wait until TX buffer is empty
        while(!(pSPIx->SR & (1 << SPI_SR_TXE)));

        // 2. Send a dummy byte to generate the SCLK pulses
        // If 16-bit mode, send a 16-bit dummy, else 8-bit dummy
        if(!(pSPIx->CR1 & (1 << SPI_CR1_DFF))){
            pSPIx->DR = 0xFF;
        } else {
            pSPIx->DR = 0xFFFF;
        }

        // 3. NOW wait until the rx buffer becomes full (RXNE goes high)
        while(!(pSPIx->SR & (1 << SPI_SR_RXNE)));

        // 4. Read the actual received data from the slave
        if(!(pSPIx->CR1 & (1 << SPI_CR1_DFF))){
            *pRxBuffer = pSPIx->DR;
            pRxBuffer++;
            Len--;
        }
        else{
            *((uint16_t*) pRxBuffer) = pSPIx->DR;
            // FIXED pointer arithmetic
            pRxBuffer += 2;
            // FIXED subtraction assignment
            Len -= 2;
        }
    }
}*/

//interrupt handling

void SPI_IRQConfig(uint8_t IRQNumber,uint8_t EnOrDi){
    if (EnOrDi == ENABLE)
    {
        if (IRQNumber <= 31)
            *NVIC_ISER0 |= (1 << IRQNumber);
        else if (IRQNumber > 31 && IRQNumber < 64)
            *NVIC_ISER1 |= (1 << (IRQNumber % 32));
        else if (IRQNumber >= 64 && IRQNumber < 96)
            *NVIC_ISER2 |= (1 << (IRQNumber % 32));
    }
    else
    {
        if (IRQNumber <= 31)
            *NVIC_ICER0 = (1 << IRQNumber);
        else if (IRQNumber > 31 && IRQNumber < 64)
            *NVIC_ICER1 = (1 << (IRQNumber % 32));
        else if (IRQNumber >= 64 && IRQNumber < 96)
            *NVIC_ICER2 = (1 << (IRQNumber % 32));
    }

}
void SPI_IRQPirorityHandling(uint8_t IRQNumber,uint8_t IRQPriority){
    uint8_t iprx = IRQNumber / 4;
    uint8_t iprx_section = IRQNumber % 4;
    uint8_t shift_amount = (8 * iprx_section) + (8 - NO_PR_BITS_IMPLEMENTED);
    *(NVIC_IPR + iprx) |= (IRQPriority << shift_amount);

}
void SPI_IRQHandling(SPI_Handle_t *pHandle){
	uint8_t temp1, temp2;
	// RXNE event
	temp1 = pHandle->pSPIx->SR & (1 << SPI_SR_RXNE);
	temp2 = pHandle->pSPIx->CR2 & (1 << SPI_CR2_RXNEIE);
	if (temp1 && temp2)
		SPI_RXNE_InterruptHandle(pHandle);

	// TXE event
	temp1 = pHandle->pSPIx->SR & (1 << SPI_SR_TXE);
	temp2 = pHandle->pSPIx->CR2 & (1 << SPI_CR2_TXEIE);
	if (temp1 && temp2)
		SPI_TXE_InterruptHandle(pHandle);

	// Error event overrun
	temp1 = pHandle->pSPIx->SR & (1 << SPI_SR_OVR);
	temp2 = pHandle->pSPIx->CR2 & (1 << SPI_CR2_ERRIE);
	if (temp1 && temp2)
		SPI_OVR_ERR_InterruptHandle(pHandle);
}


//other apis
// 8. Enable SPI
void SPI_PeripheralControl(SPI_RegDef_t* pSPIx, uint8_t EnOrDi)
{
    if(EnOrDi == ENABLE){
    	 pSPIx->CR1 |= (1 << SPI_CR1_SPE);
    }
    else{
    	pSPIx->CR1 &= ~(1 << SPI_CR1_SPE);
    }

}
void SPI_SSIConfig(SPI_RegDef_t* pSPIx, uint8_t EnOrDi)
{
    if(EnOrDi == ENABLE){
    	 pSPIx->CR1 |= (1 << SPI_CR1_SSI);
    }
    else{
    	pSPIx->CR1 &= ~(1 << SPI_CR1_SSI);
    }

}



uint8_t SPI_SendData_IT(SPI_Handle_t* SPIHandle ,uint8_t *pTxBuffer,uint32_t Len){
	uint8_t state =SPIHandle->TxState;
	if(state != SPI_BUSY_IN_TX){
		//store the tx buffer and len in the handle
		SPIHandle->pTxBuffer=pTxBuffer;
		SPIHandle->TxLen=Len;
		//mark SPI as busy
		SPIHandle->TxState=SPI_BUSY_IN_TX;
		//enable txeie interrupt
		SPIHandle->pSPIx->CR2 |= (1<<SPI_CR2_TXEIE);
		//let ISR handle the transition
	}
	return state;



}

uint8_t SPI_ReceiveData_IT(SPI_Handle_t* SPIHandle ,uint8_t *pRxBuffer,uint32_t Len){

	uint8_t state =SPIHandle->RxState;
	if(state != SPI_BUSY_IN_RX){
		//store the TX buffer and LEN in the handle
		SPIHandle->pRxBuffer=pRxBuffer;
		SPIHandle->RxLen=Len;
		//mark SPI as busy
		SPIHandle->RxState=SPI_BUSY_IN_RX;
		//enable TXEIE interrupt
		SPIHandle->pSPIx->CR2 |= (1<<SPI_CR2_RXNEIE);
		//let ISR handle the transition
	}
	return state;



}




