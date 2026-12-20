# STM32F401 peripheral drivers in C

I wrote register-level drivers for **GPIO, SPI, I²C and USART** on the STM32F401CCU6 (Arm Cortex-M4) as part of my **MCU 1 coursework on Udemy**. I started by switching an LED on PC13, then used the same GPIO driver to configure buttons, route interrupts and connect the STM32 to an Arduino.

The project includes [18 standalone examples](#projects-and-examples). Two of them implement the same I²C exchange using polling and interrupts, so you can compare how the driver handles each byte.

## How I structured the code

- **Hardware definitions.** In [stm32f401xx.h](drivers/inc/stm32f401xx.h), I mapped peripheral base addresses to C structures with volatile register fields. This lets me access registers by name, such as `SPI2->SR`.
- **Driver interface.** In [drivers/inc](drivers/inc), I defined configuration structures, handles and function prototypes. The application selects a peripheral and its settings, then passes the handle to the initialization function.
- **Driver implementation.** In [drivers/src](drivers/src), I used bit masks and shifts to configure register fields. For interrupt-driven transfers, I kept the buffer position, remaining byte count and transfer state in the handle.
- **Application code.** Each [example](Src) sets up its pins and peripherals. In the interrupt examples, the application forwards the interrupt to the driver and uses a callback to act on the result.

## Drivers

### GPIO & external interrupts

[Header](drivers/inc/stm32f401xx_gpio_driver.h) · [Implementation](drivers/src/stm32f401xx_gpio_driver.c)

I used GPIO both for direct pin control and for connecting on-chip peripherals to physical pins.

- **Pin configuration.** I enabled the port clock and configured input, output and alternate-function modes, output speed, pull resistors and push-pull or open-drain outputs.
- **Digital I/O.** I wrote functions to read and write a single pin or an entire port, plus a toggle function for LED feedback.
- **Alternate functions.** I selected the appropriate field in the alternate-function registers to route signals such as USART2 RX to PA3.
- **External interrupts.** I mapped GPIO pins to EXTI lines through SYSCFG, selected the trigger edge and added functions to configure NVIC priority and clear pending events.

### SPI

[Header](drivers/inc/stm32f401xx_spi_driver.h) · [Implementation](drivers/src/stm32f401xx_spi_driver.c)

I used SPI2 to send framed messages to an Arduino and receive a reply while the STM32 supplied the clock.

- **Bus configuration.** I exposed the device mode, bus direction, clock divider, polarity, phase, frame size and slave-select settings through the SPI configuration structure.
- **Blocking transfers.** I checked the transmit and receive status flags before accessing the data register. The buffer advances by one byte for 8-bit frames and two for 16-bit frames.
- **Full-duplex communication.** I added a transmit/receive routine and practiced sending dummy bytes to generate clock pulses while reading data from the other board.
- **Interrupt handling.** I tracked transmit and receive buffers separately and used callbacks to report transfer completion or an overrun.

### I²C

[Header](drivers/inc/stm32f401xx_i2c_driver.h) · [Implementation](drivers/src/stm32f401xx_i2c_driver.c)

I implemented both sides of a command-based exchange. The STM32 can request a message as the master or respond to another controller as the slave.

- **Bus timing.** I calculated the clock-control value from the APB1 clock and requested SCL frequency, with separate calculations for standard and fast modes.
- **Master transfers.** I implemented START generation, address transmission, data transfer and STOP generation. For reads, I managed acknowledgements as the last bytes arrived.
- **Slave transfers.** I used callbacks to distinguish an incoming command from a request for the next byte.
- **Interrupts and errors.** I separated event handling from error handling so the application can distinguish a completed transfer from an acknowledgement failure, bus error, arbitration loss, overrun or timeout.

### USART

[Header](drivers/inc/stm32f401xx_usart_driver.h) · [Implementation](drivers/src/stm32f401xx_usart_driver.c)

I used USART1 and USART2 to practice serial communication, from reading one byte at a time to receiving a complete buffer through interrupts.

- **Baud rate.** I selected the peripheral clock for the USART instance and calculated the integer and fractional fields of the baud-rate register.
- **Frame configuration.** I configured transmit and receive modes, word length, parity and stop bits.
- **Polling.** I checked status flags before writing or reading the data register.
- **Interrupt-driven I/O.** I stored the buffer and byte count in the handle. In the three-byte receiver, the completion callback sets a flag and the main loop toggles the LED.

### DS1307 real-time clock · In progress

[Header](bsb/ds1307.h) · [Implementation](bsb/ds1307.c)

- I built this device driver on top of my I²C functions, using I²C1 on PB6 and PB7 with the 7-bit address `0x68`.
- I added register reads and writes, clock-halt control and binary-to-BCD conversion for setting the time in 12-hour or 24-hour format.
- Reading the time and accessing the date are unfinished. The LCD files in [bsb](bsb) are placeholders.

## Run the USART2 example

The default example is [rec_it_real.c](Src/rec_it_real.c). It waits for three bytes on USART2 and toggles PC13 each time a group arrives.

1. Import the repository in STM32CubeIDE with **File → Import → Existing Projects into Workspace**. Use a fresh workspace if you already have a project named `stm32f401_drivers`.
2. Build the Debug configuration and flash the board using an ST-Link.
3. Connect a 3.3 V USB-to-UART adapter's TX to PA3 (USART2 RX) and connect the grounds.
4. Open a terminal at **1200 baud, 8 data bits, no parity, 1 stop bit**. Disable automatic line endings. Send `abc` twice. With an LED on PC13, you should see it change state twice.

The receiver counts bytes. It doesn't check their contents. A terminal that appends CR and LF will put two extra bytes into the next group.

### Switch examples

Each example has its own `main()`. To switch examples, use **Resource Configurations → Exclude from Build** in the active configuration. Exclude the current example and include the one you want. Keep `syscalls.c`, `sysmem.c`, the startup code and the drivers enabled.

The Arduino examples need matching firmware on the other board. Check the pin assignments in the selected example before wiring it. The SPI routines take lengths in bytes, so use even lengths for 16-bit transfers.

### Build notes

- The 18 register-level examples were compiled and linked individually for Cortex-M4 using Clang, LLD and a temporary adaptation of the GNU linker script. This build check did not verify board behavior.
- [TEST.C](Src/TEST.C) is a separate SPI experiment using STM32F4 HAL. It requires the HAL libraries and is excluded from the 18 examples below.

## Projects and examples

### GPIO · From polling to interrupts

- **[Blink an LED](Src/001BlinkLed.c)** — I configured PC13 as a push-pull output and alternated high and low writes with a software delay.
- **[Poll a button](Src/002ButtonLed.c)** — I read PB13 in the main loop and toggled PC13 when the input was low.
- **[Handle a button interrupt](Src/003ButtonInterrupt.c)** — I configured a rising edge on PB13 and moved the LED toggle into `EXTI15_10_IRQHandler`, leaving the main loop empty.

### SPI · Communicating with an Arduino

- **[Send a length-prefixed message](Src/004SPISend.c)** — I split each transmission into a one-byte length followed by the bytes of `Hello World`.
- **[Repeat a transfer](Src/arduino.c)** — I configured SPI2 as the master and wrote a 100-iteration loop with an LED toggle and delay between messages.
- **[Send a raw string](Src/arduino2.c)** — I sent a single string without a length prefix to try a different message format.
- **[Compare the early SPI setup](Src/arduino_it.c)** — I kept this intermediate version of the repeated-send experiment. Its active transfer loop still calls the blocking `SPI_SendData()` function.
- **[Request a reply with a button](Src/spi_arduino_button.c)** — I used PA10 to trigger a message, requested ten response bytes and toggled PC13 after the exchange.
- **[Receive an interrupt-driven message](Src/spi_int_communication_arduino.c)** — I used an external interrupt as a data-ready signal, sent dummy bytes to clock in the reply and assembled the message in the receive callback until a null byte or the buffer limit.

### I²C · Building a command protocol

- **[Send on a button press](Src/i2c_send_button.c)** — I polled PB5, sent a fixed message over I²C1 and toggled PC13.
- **[Trigger the send with EXTI](Src/i2c_send_button_it.c)** — I moved button detection to the EXTI handler. The handler starts a blocking I²C write, so it stays busy until the write finishes.
- **[Read and echo a message](Src/communication_i2c.c)** — I sent `0x51` to request the length, checked it against a 50-byte buffer, sent `0x52` to request the payload and echoed the received bytes.
- **[Repeat the exchange with I²C interrupts](Src/i2c_communication_rxtxit.c)** — I used event and error handlers to process the transfer. The main loop waits for `I2C_READY` between commands while the interrupt handler moves individual bytes.
- **[Respond as an I²C slave](Src/i2c_slave_comm_ard.c)** — I reversed the roles. The STM32 returns the message length for `0x51` and supplies successive payload bytes for `0x52`.

### USART · Serial transmit and receive

- **[Exchange data with an Arduino](Src/usart_send.c)** — I used PB5 to trigger a USART1 transmission at 9600 baud, sent `Hello Arduino` followed by a newline and waited for five reply bytes.
- **[Receive one byte](Src/usart_test.c)** — I used a blocking USART2 read at 9600 baud and toggled PC13 after each byte.
- **[Transmit with interrupts](Src/usart_it_test_receive.c)** — I sent `abc` through USART2 at 9600 baud and used the transmit-complete callback to signal the main loop.
- **[Receive with interrupts](Src/rec_it_real.c)** — I armed a three-byte receive buffer at 1200 baud, toggled PC13 when the buffer filled and armed it again for the next group.
