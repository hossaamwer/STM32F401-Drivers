# STM32F401 peripheral drivers

I started with an LED on PC13 and a push button, then worked up to exchanging data with an Arduino over SPI and I2C. I wrote the drivers in C to understand what happens between configuring a pin and handling an interrupt.

The target is the **STM32F401CCU6** (Arm Cortex-M4). The [device header](drivers/inc/stm32f401xx.h) contains the register layouts, addresses and clock macros. The [drivers](drivers/src) access those registers directly.

## Try the USART receiver

The default example is [rec_it_real.c](Src/rec_it_real.c). It waits for three bytes on USART2 and toggles PC13 each time a group arrives.

1. Import the repository in STM32CubeIDE with **File → Import → Existing Projects into Workspace**. Use a fresh workspace if you already have a project named `stm32f401_drivers`.
2. Build the Debug configuration and flash the board using an ST-Link.
3. Connect a 3.3 V USB-to-UART adapter's TX to PA3 (USART2 RX) and connect the grounds.
4. Open a terminal at **1200 baud, 8 data bits, no parity, 1 stop bit**. Disable automatic line endings. Send `abc` twice. With an LED on PC13, you should see it change state twice.

The receiver counts bytes. It doesn't check their contents. A terminal that appends CR and LF will put two extra bytes into the next group.

## Examples

| Peripheral | Start here | What to look for |
| --- | --- | --- |
| GPIO | [Blink](Src/001BlinkLed.c) · [Button](Src/002ButtonLed.c) · [EXTI](Src/003ButtonInterrupt.c) | Compare polling a pin with handling an edge interrupt. |
| SPI | [Send](Src/004SPISend.c) · [Arduino interrupt example](Src/spi_int_communication_arduino.c) | Follow the receive buffer from SPI2 to the completion callback. |
| I2C | [Polling](Src/communication_i2c.c) · [Interrupts](Src/i2c_communication_rxtxit.c) · [Slave](Src/i2c_slave_comm_ard.c) | The master asks for the message length with 0x51, then requests the payload with 0x52. |
| USART | [Send](Src/usart_send.c) · [Receive](Src/rec_it_real.c) | Trace USART2_IRQHandler through the driver to the application callback. |

Each example has its own `main()`. To switch examples, use **Resource Configurations → Exclude from Build** in the active configuration. Exclude the current example and include the one you want. Keep `syscalls.c`, `sysmem.c`, the startup code and the drivers enabled.

The Arduino examples need matching firmware on the other board. Check the pin assignments in the selected example before wiring it. The SPI routines take lengths in bytes, so use even lengths for 16-bit transfers.

## Work in progress

- [bsb](bsb) contains the DS1307 work and LCD placeholders. The RTC uses I2C1 on PB6/PB7 with external pull-ups. Reading the time and the date APIs are unfinished.
- [TEST.C](Src/TEST.C) is a separate HAL experiment. It needs STM32F4 HAL and stays excluded from the register-level builds.
- All 18 register-level examples were compiled and linked individually for Cortex-M4 with Clang and LLD using a temporary adaptation of the GNU linker script. This check covers the build only. Board behavior still needs verification.
