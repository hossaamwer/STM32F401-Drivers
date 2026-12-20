# STM32F401 | Bare-metal peripheral drivers in C

I wrote GPIO, SPI, I²C and USART drivers for the **STM32F401CCU6 (Arm Cortex-M4)** while working through the **MCU 1 course on Udemy**. I wanted to understand how a call like `GPIO_Init()` changes the hardware and how a driver keeps track of a transfer when bytes arrive one interrupt at a time.

I started with an LED on PC13 and a push button. The project grew into **18 standalone examples**, including data exchanges with an Arduino and an interrupt-driven serial receiver.

## What I implemented

| Driver | Skills I practiced | Examples |
| --- | --- | --- |
| [GPIO & EXTI](drivers/src/stm32f401xx_gpio_driver.c) | Configuring pin modes, output types, pull resistors and alternate functions. Routing external interrupts and setting NVIC priorities. | [LED](Src/001BlinkLed.c) · [Button polling](Src/002ButtonLed.c) · [Button interrupt](Src/003ButtonInterrupt.c) |
| [SPI](drivers/src/stm32f401xx_spi_driver.c) | Configuring clock polarity and phase, handling 8-bit and 16-bit frames, and tracking transmit and receive buffers during interrupts. | [Blocking send](Src/004SPISend.c) · [SPI2 with Arduino](Src/spi_int_communication_arduino.c) |
| [I²C](drivers/src/stm32f401xx_i2c_driver.c) | Calculating clock timing, generating START and STOP conditions, handling addresses and acknowledgements, and separating event and error interrupts. | [Polling](Src/communication_i2c.c) · [Interrupts](Src/i2c_communication_rxtxit.c) · [Slave mode](Src/i2c_slave_comm_ard.c) |
| [USART](drivers/src/stm32f401xx_usart_driver.c) | Calculating baud rates from the peripheral clock, configuring word length, parity and stop bits, and handling receive completion through a callback. | [Transmit](Src/usart_send.c) · [USART2 receiver](Src/rec_it_real.c) |

## How I built the drivers

1. **Map the hardware.** In the [device header](drivers/inc/stm32f401xx.h), I defined peripheral base addresses, register layouts and bit positions. Volatile register fields let the C code read and write memory-mapped hardware directly.
2. **Configure each peripheral.** The [driver headers](drivers/inc) define configuration structures and handles. The initialization functions enable clocks and use bit masks to set the relevant register fields.
3. **Implement blocking transfers.** I started by polling status flags to decide when to write the next byte or read incoming data.
4. **Move transfers into interrupts.** The driver stores the buffer pointer, remaining length and transfer state in a handle. The interrupt handler advances the transfer and calls back into the application when it finishes.

### One exchange, two implementations

In the I²C example, the STM32 sends `0x51` to ask the other board for the message length. It then sends `0x52`, reads that many bytes and sends the payload back.

The [polling version](Src/communication_i2c.c) completes each transfer before the function returns. In the [interrupt version](Src/i2c_communication_rxtxit.c), the I²C event handler moves the bytes. The main loop still waits for the driver to return to `I2C_READY` before issuing the next command. Comparing them helped me understand which work moves into the interrupt handler and where the application still waits.

## Run the USART2 example

The default example is [rec_it_real.c](Src/rec_it_real.c). It waits for three bytes on USART2 and toggles PC13 each time a group arrives.

1. Import the repository in STM32CubeIDE with **File → Import → Existing Projects into Workspace**. Use a fresh workspace if you already have a project named `stm32f401_drivers`.
2. Build the Debug configuration and flash the board using an ST-Link.
3. Connect a 3.3 V USB-to-UART adapter's TX to PA3 (USART2 RX) and connect the grounds.
4. Open a terminal at **1200 baud, 8 data bits, no parity, 1 stop bit**. Disable automatic line endings. Send `abc` twice. With an LED on PC13, you should see it change state twice.

The receiver counts bytes. It doesn't check their contents. A terminal that appends CR and LF will put two extra bytes into the next group.

## Switch examples

Each example has its own `main()`. To switch examples, use **Resource Configurations → Exclude from Build** in the active configuration. Exclude the current example and include the one you want. Keep `syscalls.c`, `sysmem.c`, the startup code and the drivers enabled.

The Arduino examples need matching firmware on the other board. Check the pin assignments in the selected example before wiring it. The SPI routines take lengths in bytes, so use even lengths for 16-bit transfers.

## Work in progress

- [bsb](bsb) contains the DS1307 work and LCD placeholders. The RTC uses I2C1 on PB6/PB7 with external pull-ups. Reading the time and the date APIs are unfinished.
- [TEST.C](Src/TEST.C) is a separate HAL experiment. It needs STM32F4 HAL and stays excluded from the register-level builds.
- All 18 register-level examples were compiled and linked individually for Cortex-M4 with Clang and LLD using a temporary adaptation of the GNU linker script. This check covers the build only. Board behavior still needs verification.
