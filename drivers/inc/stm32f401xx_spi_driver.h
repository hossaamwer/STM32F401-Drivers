/*
 * stm32f401xx_spi_driver.h
 *
 *  Created on: Aug 27, 2026
 *      Author: hossa
 */

#ifndef INC_STM32F401XX_SPI_DRIVER_H_
#define INC_STM32F401XX_SPI_DRIVER_H_

#include<stm32f401xx.h>
//#include <stm32f401xx_spi_driver.h>

typedef struct{
    uint8_t SPI_DeviceMode;
    uint8_t SPI_BusConfig;
    uint8_t SPI_DFF;
    uint8_t SPI_CPHA;
    uint8_t SPI_CPOL;
    uint8_t SPI_SSM;
    uint8_t SPI_SclkSpeed;
}SPI_Config_t;


typedef struct {
	SPI_RegDef_t *pSPIx;
	SPI_Config_t SPI_Config;
	uint8_t *pTxBuffer;
	uint8_t *pRxBuffer;
	uint32_t TxLen;
	uint32_t RxLen;
	uint8_t TxState;
	uint8_t RxState;
}SPI_Handle_t;

//SPI USER CONFIGURATION MACROS
//STATE

#define SPI_READY 		0
#define SPI_BUSY_IN_TX 	1
#define SPI_BUSY_IN_RX 	2


//Device Mode

#define SPI_DEVICE_MODE_MASTER   1
#define SPI_DEVICE_MODE_SLAVE    0

// Bus Configuration

#define SPI_BUS_CONFIG_FD        1   // Full duplex
#define SPI_BUS_CONFIG_HD        2   // Half duplex
#define SPI_BUS_CONFIG_SIMPLEX_RXONLY 3

// Data Frame Format

#define SPI_DFF_8BITS            0
#define SPI_DFF_16BITS           1
// Clock Polarity & Phase

#define SPI_CPOL_LOW             0   // Clock idle LOW
#define SPI_CPOL_HIGH            1   // Clock idle HIGH

#define SPI_CPHA_FIRST_EDGE      0   // Sample on first edge
#define SPI_CPHA_SECOND_EDGE     1   // Sample on second edge

// Software Slave Management

#define SPI_SSM_DI               0   // Hardware NSS
#define SPI_SSM_EN               1   // Software NSS

//Baud Rate Prescaler

#define SPI_SCLK_SPEED_DIV2      0
#define SPI_SCLK_SPEED_DIV4      1
#define SPI_SCLK_SPEED_DIV8      2
#define SPI_SCLK_SPEED_DIV16     3
#define SPI_SCLK_SPEED_DIV32     4
#define SPI_SCLK_SPEED_DIV64     5
#define SPI_SCLK_SPEED_DIV128    6
#define SPI_SCLK_SPEED_DIV256    7



//EVENT STATUS MACROS
#define SPI_EVENT_OVR_ERR	3
#define SPI_EVENT_TX_CMPLT	2
#define SPI_EVENT_RX_CMPLT	1

////////////////////////////////////////////////////////
//API FUNCTIONALITIES
//APIS SUPPORTED
////////////////////////////////////////////////////////

void SPI_PeriClockControl(SPI_RegDef_t* pSPIx,uint8_t EnOrDi);


//GPIO initializtion and Deinitalization
void SPI_Init(SPI_Handle_t *pSPIHandle);
void SPI_DeInit(SPI_RegDef_t* pSPIx);

//SNED AND RECEIVE DATA
void SPI_SendData(SPI_RegDef_t* pSPIx,uint8_t *pTxBuffer,uint32_t Len);
void SPI_ReceiveData(SPI_RegDef_t* pSPIx,uint8_t *pRxBuffer,uint32_t Len);

uint8_t SPI_SendData_IT(SPI_Handle_t* SPIHandle ,uint8_t *pTxBuffer,uint32_t Len);
uint8_t SPI_ReceiveData_IT(SPI_Handle_t* SPIHandle ,uint8_t *pRxBuffer,uint32_t Len);
void SPI_TransmitReceive(SPI_RegDef_t* pSPIx, uint8_t *pTxBuffer, uint8_t *pRxBuffer, uint32_t TxLen, uint32_t RxMaxLen);



//interrupt handling

void SPI_IRQConfig(uint8_t IRQNumber,uint8_t EnOrDi);
void SPI_IRQPirorityHandling(uint8_t IRQNumber,uint8_t IRQPirority);
void SPI_IRQHandling(SPI_Handle_t *pSPIHandle);

//OTHER APIS
void SPI_SSIConfig(SPI_RegDef_t* pSPIx, uint8_t EnOrDi);
void SPI_PeripheralControl(SPI_RegDef_t* pSPIx, uint8_t EnOrDi);


#endif /* INC_STM32F401XX_SPI_DRIVER_H_ */
