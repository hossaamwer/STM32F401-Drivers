/*
 * stm32f401xx.h
 *
 *  Created on: Aug 22, 2026
 *      Author: hossa
 */

#ifndef INC_STM32F401XX_H_
#define INC_STM32F401XX_H_
#include<stdint.h>
#include<stddef.h>
#include<stdio.h>
#include<string.h>

//cpu nvic macros
// EXTI IRQ Numbers
#define IRQ_NO_EXTI0        6
#define IRQ_NO_EXTI1        7
#define IRQ_NO_EXTI2        8
#define IRQ_NO_EXTI3        9
#define IRQ_NO_EXTI4        10
#define IRQ_NO_EXTI9_5      23
#define IRQ_NO_EXTI15_10    40

//NVIC IRQ NUMBERS SPI
#define IRQ_NO_SPI1 35
#define IRQ_NO_SPI2 36
#define IRQ_NO_SPI3 51

//i2c irq numbers
#define I2C1_EV_IRQ   31   // Event interrupt line for I2C1
#define I2C1_ER_IRQ   32   // Error interrupt line for I2C1
#define I2C2_EV_IRQ   33   // Event interrupt line for I2C2
#define I2C2_ER_IRQ   34   // Error interrupt line for I2C2
#define I2C3_ER_IRQ   72   // Error interrupt line for I2C3
#define I2C3_EV_IRQ   73   // Event interrupt line for I2C3

//USART IRQ NUMBERS
#define IRQ_NO_USART1	 37
#define IRQ_NO_USART2 	 38
#define IRQ_NO_USART3 	 71

// Base addresses for NVIC registers (Cortex-M4 core)
#define NVIC_ISER0   ((__vo uint32_t*)0xE000E100) // IRQ 0–31
#define NVIC_ISER1   ((__vo uint32_t*)0xE000E104) // IRQ 32–63
#define NVIC_ISER2   ((__vo uint32_t*)0xE000E108) // IRQ 64–95

#define NVIC_ICER0   ((__vo uint32_t*)0xE000E180) // IRQ 0–31 disable
#define NVIC_ICER1   ((__vo uint32_t*)0xE000E184) // IRQ 32–63 disable
#define NVIC_ICER2   ((__vo uint32_t*)0xE000E188) // IRQ 64–95 disable
//base address of NVIC priority
#define NVIC_IPR ((__vo uint32_t*)0xE000E400) //IPR0 ADDRESS AND WE WILL ADD 32BIT TO MOVE TO THE SECOND ONE

#define NO_PR_BITS_IMPLEMENTED 4


//__vo definition
#define __vo volatile


//base addresses of the flash and sram
#define SRAM1_BASEADDR 0x20000000U
#define FLASH_BASEADDR 0x08000000U
#define SRAM1 SRAM
#define ROM_BASEADDR 0x1FFF0000U

//base addresses of the buses
#define PERIPH_BASEADDR      0x40000000U
#define APB1PERIPH_BASEADDR  PERIPH_BASEADDR
#define APB2PERIPH_BASEADDR  (PERIPH_BASEADDR + 0x00010000U)
#define AHB1PERIPH_BASEADDR  (PERIPH_BASEADDR + 0x00020000U)
#define AHB2PERIPH_BASEADDR  (PERIPH_BASEADDR + 0x10000000U)


//base addresses of connected peripherals on each bus

// AHB1
#define GPIOA_BASEADDR   0x40020000U
#define GPIOB_BASEADDR   0x40020400U
#define GPIOC_BASEADDR   0x40020800U
#define GPIOD_BASEADDR   0x40020C00U
#define GPIOE_BASEADDR   0x40021000U
#define GPIOH_BASEADDR   0x40021C00U
#define RCC_BASEADDR     0x40023800U


// APB1

#define SPI2_BASEADDR    0x40003800U
#define SPI3_BASEADDR    0x40003C00U
#define USART2_BASEADDR  0x40004400U
#define I2C1_BASEADDR    0x40005400U
#define I2C2_BASEADDR    0x40005800U
#define I2C3_BASEADDR    0x40005C00U

// APB2
#define USART1_BASEADDR  0x40011000U
#define USART6_BASEADDR  0x40011400U
#define SPI1_BASEADDR    0x40013000U
#define SYSCFG_BASEADDR  0x40013800U
#define EXTI_BASEADDR    0x40013C00U

//the internal structure of GPIO
typedef struct {
    __vo uint32_t MODER;   // Mode register
    __vo uint32_t OTYPER;  // Output type
    __vo uint32_t OSPEEDR; // Output speed
    __vo uint32_t PUPDR;   // Pull-up/pull-down
    __vo uint32_t IDR;     // Input data
    __vo uint32_t ODR;     // Output data
    __vo uint32_t BSRR;    // Bit set/reset
    __vo uint32_t LCKR;    // Configuration lock
    __vo uint32_t AF[2];    // Alternate function low (pins 0–7)// Alternate function high (pins 8–15)

} GPIO_RegDef_t;

//link struct to the base address
#define GPIOA ((GPIO_RegDef_t*) GPIOA_BASEADDR)
#define GPIOB ((GPIO_RegDef_t*) GPIOB_BASEADDR)
#define GPIOC ((GPIO_RegDef_t*) GPIOC_BASEADDR)
#define GPIOD ((GPIO_RegDef_t*) GPIOD_BASEADDR)
#define GPIOE ((GPIO_RegDef_t*) GPIOE_BASEADDR)
#define GPIOH ((GPIO_RegDef_t*) GPIOH_BASEADDR)



//the internal structure of RCC
typedef struct {
    __vo uint32_t CR;           // Clock control
    __vo uint32_t PLLCFGR;      // PLL configuration
    __vo uint32_t CFGR;         // Clock configuration
    __vo uint32_t CIR;          // Clock interrupt
    __vo uint32_t AHB1RSTR;     // AHB1 peripheral reset
    __vo uint32_t AHB2RSTR;     // AHB2 peripheral reset
    uint32_t RESERVED0[2];          // Reserved
    __vo uint32_t APB1RSTR;     // APB1 peripheral reset
    __vo uint32_t APB2RSTR;     // APB2 peripheral reset
    uint32_t RESERVED1[2];          // Reserved
    __vo uint32_t AHB1ENR;      // AHB1 peripheral clock enable
    __vo uint32_t AHB2ENR;      // AHB2 peripheral clock enable
    uint32_t RESERVED2[2];          // Reserved
    __vo uint32_t APB1ENR;      // APB1 peripheral clock enable
    __vo uint32_t APB2ENR;      // APB2 peripheral clock enable
    uint32_t RESERVED3[2];          // Reserved
    __vo uint32_t AHB1LPENR;    // AHB1 low‑power enable
    __vo uint32_t AHB2LPENR;    // AHB2 low‑power enable
    uint32_t RESERVED4[2];          // Reserved
    __vo uint32_t APB1LPENR;    // APB1 low‑power enable
    __vo uint32_t APB2LPENR;    // APB2 low‑power enable
    uint32_t RESERVED5[2];          // Reserved
    __vo uint32_t BDCR;         // Backup domain control
    __vo uint32_t CSR;          // Control/status
    uint32_t RESERVED6[2];          // Reserved
    __vo uint32_t SSCGR;        // Spread spectrum clock generation
    __vo uint32_t PLLI2SCFGR;   // PLLI2S configuration
    uint32_t RESERVED7;          // Reserved
    __vo uint32_t DCKCFGR;      // Dedicated clock configuration
} RCC_RegDef_t;


//link the RCC base addr to the structure of it

#define RCC ((RCC_RegDef_t*)RCC_BASEADDR)

//ENABLE THE CLOCK PERIPHERAL FOR EACH GPIO
#define GPIOA_PCLK_EN() (RCC->AHB1ENR |=(1<<0))
#define GPIOB_PCLK_EN() (RCC->AHB1ENR |=(1<<1))
#define GPIOC_PCLK_EN() (RCC->AHB1ENR |=(1<<2))
#define GPIOD_PCLK_EN() (RCC->AHB1ENR |=(1<<3))
#define GPIOE_PCLK_EN() (RCC->AHB1ENR |=(1<<4))
#define GPIOH_PCLK_EN() (RCC->AHB1ENR |=(1<<7))


//ENABLE THE CLOCK PERIPHERAL FOR  I2CX
#define I2C1_PCLK_EN() (RCC->APB1ENR |= (1<<21))
#define I2C2_PCLK_EN() (RCC->APB1ENR |= (1<<22))
#define I2C3_PCLK_EN() (RCC->APB1ENR |= (1<<23))



//ENABLE THE CLOCK PERIPHERAL FOR  USART
#define USART2_PCLK_EN()  (RCC->APB1ENR |= (1 << 17))
#define USART1_PCLK_EN()  (RCC->APB2ENR |= (1 << 4))
#define USART6_PCLK_EN()  (RCC->APB2ENR |= (1 << 5))


//SPI ENABLE Clock Macros
#define SPI2_PCLK_EN()    (RCC->APB1ENR |= (1 << 14))
#define SPI3_PCLK_EN()    (RCC->APB1ENR |= (1 << 15))
#define SPI1_PCLK_EN()    (RCC->APB2ENR |= (1 << 12))
#define SPI4_PCLK_EN()    (RCC->APB2ENR |= (1 << 13))



//DISABLE THE CLOCK PERIPHERAL FOR EACH GPIO
#define GPIOA_PCLK_DI() (RCC->AHB1ENR &= ~(1<<0))
#define GPIOB_PCLK_DI() (RCC->AHB1ENR &= ~(1<<1))
#define GPIOC_PCLK_DI() (RCC->AHB1ENR &= ~(1<<2))
#define GPIOD_PCLK_DI() (RCC->AHB1ENR &= ~(1<<3))
#define GPIOE_PCLK_DI() (RCC->AHB1ENR &= ~(1<<4))
#define GPIOH_PCLK_DI() (RCC->AHB1ENR &= ~(1<<7))

//DISABLE THE CLOCK PERIPHERAL FOR  I2CX
#define I2C1_PCLK_DI()   (RCC->APB1ENR &= ~(1 << 21))
#define I2C2_PCLK_DI()   (RCC->APB1ENR &= ~(1 << 22))
#define I2C3_PCLK_DI()   (RCC->APB1ENR &= ~(1 << 23))


//DISABLE THE CLOCK PERIPHERAL FOR  USART
#define USART2_PCLK_DI() (RCC->APB1ENR &= ~(1 << 17))
#define USART1_PCLK_DI() (RCC->APB2ENR &= ~(1 << 4))
#define USART6_PCLK_DI() (RCC->APB2ENR &= ~(1 << 5))


//SPI DISABLE Clock Macros
#define SPI2_PCLK_DI()   (RCC->APB1ENR &= ~(1 << 14))
#define SPI3_PCLK_DI()   (RCC->APB1ENR &= ~(1 << 15))
#define SPI1_PCLK_DI()   (RCC->APB2ENR &= ~(1 << 12))
#define SPI4_PCLK_DI()   (RCC->APB2ENR &= ~(1 << 13))


//Reset GPIO PORT MACROS
#define GPIOA_REG_RESET()   do { (RCC->AHB1RSTR |= (1 << 0));  RCC->AHB1RSTR &= ~(1 << 0); } while(0)
#define GPIOB_REG_RESET()   do { (RCC->AHB1RSTR |= (1 << 1));  RCC->AHB1RSTR &= ~(1 << 1); } while(0)
#define GPIOC_REG_RESET()   do { (RCC->AHB1RSTR |= (1 << 2));  RCC->AHB1RSTR &= ~(1 << 2); } while(0)
#define GPIOD_REG_RESET()   do { (RCC->AHB1RSTR |= (1 << 3));  RCC->AHB1RSTR &= ~(1 << 3); } while(0)
#define GPIOE_REG_RESET()   do { (RCC->AHB1RSTR |= (1 << 4));  RCC->AHB1RSTR &= ~(1 << 4); } while(0)
#define GPIOH_REG_RESET()   do { (RCC->AHB1RSTR |= (1 << 7));  RCC->AHB1RSTR &= ~(1 << 7); } while(0)

//RESET SPI macros
#define SPI1_REG_RESET()   do{ (RCC->APB2RSTR |= (1 << 12)); (RCC->APB2RSTR &= ~(1 << 12)); }while(0)
#define SPI2_REG_RESET()   do{ (RCC->APB1RSTR |= (1 << 14)); (RCC->APB1RSTR &= ~(1 << 14)); }while(0)
#define SPI3_REG_RESET()   do{ (RCC->APB1RSTR |= (1 << 15)); (RCC->APB1RSTR &= ~(1 << 15)); }while(0)


//RESET USART MACROS
#define USART1_REG_RESET()   do{ (RCC->APB2RSTR |=  (1 << 4));  (RCC->APB2RSTR &= ~(1 << 4)); }while(0)
#define USART2_REG_RESET()   do{ (RCC->APB1RSTR |=  (1 << 17)); (RCC->APB1RSTR &= ~(1 << 17)); }while(0)
#define USART6_REG_RESET()   do{ (RCC->APB2RSTR |=  (1 << 5));  (RCC->APB2RSTR &= ~(1 << 5)); }while(0)


//macros for EXTI
typedef struct{
    __vo uint32_t IMR;     // Interrupt Mask Register
    __vo uint32_t EMR;     // Event Mask Register
    __vo uint32_t RTSR;    // Rising Trigger Selection Register
    __vo uint32_t FTSR;    // Falling Trigger Selection Register
    __vo uint32_t SWIER;   // Software Interrupt Event Register
    __vo uint32_t PR;      // Pending Register

}EXTI_RegDef_t;


#define EXTI ((EXTI_RegDef_t*) EXTI_BASEADDR)


//macros for sysCONFIG
typedef struct {
	__vo uint32_t MEMRMP;
	__vo uint32_t SYSCFG_PMC;
	__vo uint32_t EXTICR[4];
	__vo uint32_t CMPCR;
}SYSCFG_RegDef_t;

#define SYSCFG ((SYSCFG_RegDef_t *) SYSCFG_BASEADDR)
//ENABLE CLOCK FOR THE SYSTEM CONFIGURATION
#define SYSCFG_PCLK_EN() (RCC->APB2ENR|=(1<<14))
//disable CLOCK FOR THE SYSTEM CONFIGURATION
#define SYSCFG_PCLK_DI() (RCC->APB2ENR&=~(1<<14))

//some system macros
#define ENABLE 1
#define DISABLE 0
#define SET ENABLE
#define RESET DISABLE
#define GPIO_PIN_SET SET
#define GPIO_PIN_RESET RESET


//SPI CONFIGURATION
typedef struct {
  __vo uint32_t CR1;
  __vo uint32_t CR2;
  __vo uint32_t SR;
  __vo uint16_t DR;   // <-- should be 16-bit
  uint16_t RESERVED;  // padding
  __vo uint32_t CRCPR;
  __vo uint32_t RXCRCR;
  __vo uint32_t TXCRCR;
  __vo uint32_t I2SCFGR;
  __vo uint32_t I2SPR;
} SPI_RegDef_t;
//SPI MACROS
#define SPI1 ((SPI_RegDef_t*)SPI1_BASEADDR)
#define SPI2 ((SPI_RegDef_t*)SPI2_BASEADDR)
#define SPI3 ((SPI_RegDef_t*)SPI3_BASEADDR)

//SPI PERIPHERAL REGESTERS MACROS (CR1 ,CR2 ,SR)
// Bit positions for SPI_CR1
#define SPI_CR1_CPHA        0   // Clock phase
#define SPI_CR1_CPOL        1   // Clock polarity
#define SPI_CR1_MSTR        2   // Master selection
#define SPI_CR1_BR          3   // Baud rate control (3 bits: BR[2:0])
#define SPI_CR1_SPE         6   // SPI enable
#define SPI_CR1_LSBFIRST    7   // Frame format (LSB/MSB first)
#define SPI_CR1_SSI         8   // Internal slave select
#define SPI_CR1_SSM         9   // Software slave management
#define SPI_CR1_RXONLY      10  // Receive only mode
#define SPI_CR1_DFF         11  // Data frame format (0=8bit, 1=16bit)
#define SPI_CR1_CRCNEXT     12  // CRC transfer next
#define SPI_CR1_CRCEN       13  // CRC enable
#define SPI_CR1_BIDIOE      14  // Output enable in bidirectional mode
#define SPI_CR1_BIDIMODE    15  // Bidirectional data mode enable

// Bit positions for SPI_CR2
#define SPI_CR2_RXDMAEN     0   // Rx buffer DMA enable
#define SPI_CR2_TXDMAEN     1   // Tx buffer DMA enable
#define SPI_CR2_SSOE        2   // SS output enable (master drives NSS)
#define SPI_CR2_FRF         4   // Frame format (TI mode)
#define SPI_CR2_ERRIE       5   // Error interrupt enable
#define SPI_CR2_RXNEIE      6   // RX buffer not empty interrupt enable
#define SPI_CR2_TXEIE       7   // TX buffer empty interrupt enable

// Bit positions for SPI_SR
#define SPI_SR_RXNE         0   // Receive buffer not empty
#define SPI_SR_TXE          1   // Transmit buffer empty
#define SPI_SR_CHSIDE       2   // Channel side
#define SPI_SR_UDR          3   // Underrun flag
#define SPI_SR_CRCERR       4   // CRC error flag
#define SPI_SR_MODF         5   // Mode fault
#define SPI_SR_OVR          6   // Overrun flag
#define SPI_SR_BSY          7   // Busy flag
#define SPI_SR_FRE          8   // TI frame format error


//I2C
//peripheral register archtiture
typedef struct
{
    volatile uint32_t CR1;     // Control register 1
    volatile uint32_t CR2;     // Control register 2
    volatile uint32_t OAR1;    // Own address register 1
    volatile uint32_t OAR2;    // Own address register 2
    volatile uint32_t DR;      // Data register
    volatile uint32_t SR1;     // Status register 1
    volatile uint32_t SR2;     // Status register 2
    volatile uint32_t CCR;     // Clock control register
    volatile uint32_t TRISE;   // TRISE register
    volatile uint32_t FLTR;    // Filter register
} I2C_RegDef_t;

#define I2C1  ((I2C_RegDef_t*) I2C1_BASEADDR)
#define I2C2  ((I2C_RegDef_t*) I2C2_BASEADDR)
#define I2C3  ((I2C_RegDef_t*) I2C3_BASEADDR)


//Bit Position Definitions of I²C Peripheral


// I2C_CR1 bit positions
#define I2C_CR1_PE        0   // Peripheral enable
#define I2C_CR1_SMBUS     1   // SMBus mode
#define I2C_CR1_SMBTYPE   3   // SMBus type (host/device)
#define I2C_CR1_ENARP     4   // ARP enable
#define I2C_CR1_ENPEC     5   // PEC enable
#define I2C_CR1_ENGC      6   // General call enable
#define I2C_CR1_NOSTRETCH 7   // Clock stretching disable
#define I2C_CR1_START     8   // Generate START condition
#define I2C_CR1_STOP      9   // Generate STOP condition
#define I2C_CR1_ACK       10  // Acknowledge enable
#define I2C_CR1_POS       11  // ACK position
#define I2C_CR1_PEC       12  // PEC value
#define I2C_CR1_ALERT     13  // SMBus alert
#define I2C_CR1_SWRST     15  // Software reset

// I2C_CR2 bit positions
#define I2C_CR2_FREQ      0   // [5:0] Peripheral clock frequency
#define I2C_CR2_ITERREN   8   // Error interrupt enable
#define I2C_CR2_ITEVTEN   9   // Event interrupt enable
#define I2C_CR2_ITBUFEN   10  // Buffer interrupt enable
#define I2C_CR2_DMAEN     11  // DMA enable
#define I2C_CR2_LAST      12  // DMA last transfer

// I2C_SR1 bit positions
#define I2C_SR1_SB        0   // Start bit (master mode)
#define I2C_SR1_ADDR      1   // Address sent/matched
#define I2C_SR1_BTF       2   // Byte transfer finished
#define I2C_SR1_ADD10     3   // 10-bit header sent
#define I2C_SR1_STOPF     4   // Stop detection (slave mode)
#define I2C_SR1_RXNE      6   // Data register not empty
#define I2C_SR1_TXE       7   // Data register empty
#define I2C_SR1_BERR      8   // Bus error
#define I2C_SR1_ARLO      9   // Arbitration lost
#define I2C_SR1_AF        10  // Acknowledge failure
#define I2C_SR1_OVR       11  // Overrun/Underrun
#define I2C_SR1_PECERR    12  // PEC error
#define I2C_SR1_TIMEOUT   14  // Timeout/Tlow error
#define I2C_SR1_SMBALERT  15  // SMBus alert


// I2C_SR2 bit positions
#define I2C_SR2_MSL       0   // Master/slave mode
#define I2C_SR2_BUSY      1   // Bus busy
#define I2C_SR2_TRA       2   // Transmitter/receiver
#define I2C_SR2_GENCALL   4   // General call address detected
#define I2C_SR2_SMBDEFAULT 5  // SMBus default address
#define I2C_SR2_SMBHOST   6   // SMBus host header
#define I2C_SR2_DUALF     7   // Dual address flag
#define I2C_SR2_PEC       8   // [15:8] Packet error checking value


// I2C_CCR bit positions
#define I2C_CCR_CCR       0   // [11:0] Clock control value
#define I2C_CCR_DUTY      14  // Fast mode duty cycle
#define I2C_CCR_FS        15  // Fast mode select




//USART
typedef struct
{
    volatile uint32_t SR;     // Status Register
    volatile uint32_t DR;     // Data Register
    volatile uint32_t BRR;    // Baud Rate Register
    volatile uint32_t CR1;    // Control Register 1
    volatile uint32_t CR2;    // Control Register 2
    volatile uint32_t CR3;    // Control Register 3
    volatile uint32_t GTPR;   // Guard Time and Prescaler Register
} USART_RegDef_t;


//EACH USART DEVICE DEFINATION
#define USART1   ((USART_RegDef_t*)USART1_BASEADDR)
#define USART2   ((USART_RegDef_t*)USART2_BASEADDR)
#define USART6   ((USART_RegDef_t*)USART6_BASEADDR)





//SR macros
#define USART_SR_PE      0   // Parity Error
#define USART_SR_FE      1   // Framing Error
#define USART_SR_NF      2   // Noise Error
#define USART_SR_ORE     3   // Overrun Error
#define USART_SR_IDLE    4   // IDLE Line Detected
#define USART_SR_RXNE    5   // Read Data Register Not Empty
#define USART_SR_TC      6   // Transmission Complete
#define USART_SR_TXE     7   // Transmit Data Register Empty
#define USART_SR_LBD     8   // LIN Break Detection Flag
#define USART_SR_CTS     9   // CTS Flag
//CR1
#define USART_CR1_SBK     0   // Send Break
#define USART_CR1_RWU     1   // Receiver Wakeup
#define USART_CR1_RE      2   // Receiver Enable
#define USART_CR1_TE      3   // Transmitter Enable
#define USART_CR1_IDLEIE  4   // IDLE Interrupt Enable
#define USART_CR1_RXNEIE  5   // RXNE Interrupt Enable
#define USART_CR1_TCIE    6   // TC Interrupt Enable
#define USART_CR1_TXEIE   7   // TXE Interrupt Enable
#define USART_CR1_PEIE    8   // PE Interrupt Enable
#define USART_CR1_PS      9   // Parity Selection
#define USART_CR1_PCE     10  // Parity Control Enable
#define USART_CR1_WAKE    11  // Wakeup Method
#define USART_CR1_M       12  // Word Length
#define USART_CR1_UE      13  // USART Enable
#define USART_CR1_OVER8   15  // Oversampling Mode
//CR2
#define USART_CR2_ADD     0   // Address of USART node
#define USART_CR2_LBDL    5   // LIN Break Detection Length
#define USART_CR2_LBDIE   6   // LIN Break Detection Interrupt Enable
#define USART_CR2_STOP    12  // STOP bits
#define USART_CR2_CLKEN   11  // Clock Enable
#define USART_CR2_CPOL    10  // Clock Polarity
#define USART_CR2_CPHA    9   // Clock Phase
#define USART_CR2_LBCL    8   // Last Bit Clock Pulse
//CR3
#define USART_CR3_EIE     0   // Error Interrupt Enable
#define USART_CR3_IREN    1   // IrDA Enable
#define USART_CR3_IRLP    2   // IrDA Low Power
#define USART_CR3_HDSEL   3   // Half Duplex Selection
#define USART_CR3_NACK    4   // Smartcard NACK Enable
#define USART_CR3_SCEN    5   // Smartcard Mode Enable
#define USART_CR3_DMAR    6   // DMA Enable Receiver
#define USART_CR3_DMAT    7   // DMA Enable Transmitter
#define USART_CR3_RTSE    8   // RTS Enable
#define USART_CR3_CTSE    9   // CTS Enable
#define USART_CR3_CTSIE   10  // CTS Interrupt Enable


#include <stm32f401xx_gpio_driver.h>
#include <stm32f401xx_spi_driver.h>
#include <stm32f401xx_i2c_driver.h>
#include<stm32f401xx_usart_driver.h>

#endif /* INC_STM32F401XX_H_ */

