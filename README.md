
# STM32F407G-DISC1 Bare-Metal Peripheral Drivers

![MCU](https://img.shields.io/badge/MCU-STM32F407VGT6-blue)
![Core](https://img.shields.io/badge/Core-ARM%20Cortex--M4F-lightgrey)
![Language](https://img.shields.io/badge/Language-C%20(Register--Level)-orange)
![Dependencies](https://img.shields.io/badge/Dependencies-Zero%20HAL%20%2F%20Bare--Metal-green)

A complete, register-level embedded peripheral driver suite written from scratch in C for the **STM32F407VGT6** microcontroller on the **STM32F407G-DISC1 Discovery board**.

Built directly on memory-mapped peripheral registers using custom register definitions (`stm32f407xx.h`) and direct ARM Cortex-M4 NVIC register control.

**No STM32 HAL or Standard Peripheral Library dependencies.**

---

## Table of Contents

1. [Repository Architecture](#repository-architecture)
2. [MCU Device Layer](#1-mcu-device-layer)
3. [RCC Clock Driver](#2-rcc-clock-driver)
4. [GPIO and EXTI Driver](#3-gpio-and-exti-driver)
5. [SPI Driver](#4-spi-driver)
6. [I2C Driver](#5-i2c-driver)
7. [USART / UART Driver](#6-usart--uart-driver)
8. [Quick-Start Integration](#quick-start-integration)
9. [Example Application](#example-application)

---

## Repository Architecture

```text
Drivers/
│
├── Inc/
│   ├── stm32f407xx.h
│   ├── stm32f407xx_rcc_driver.h
│   ├── stm32f407xx_gpio_driver.h
│   ├── stm32f407xx_spi_driver.h
│   ├── stm32f407xx_i2c_driver.h
│   └── stm32f407xx_usart_driver.h
│
└── Src/
    ├── stm32f407xx_rcc_driver.c
    ├── stm32f407xx_gpio_driver.c
    ├── stm32f407xx_spi_driver.c
    ├── stm32f407xx_i2c_driver.c
    └── stm32f407xx_usart_driver.c
```

---

# 1. MCU Device Layer

**File:** `stm32f407xx.h`

Defines the foundational hardware abstraction layer directly from the STM32F407 Reference Manual (RM0090).

### ARM Cortex-M4 NVIC Registers

Direct register pointers for:

| Register | Base Address |
|---|---|
| NVIC_ISER0–ISER3 | `0xE000E100` |
| NVIC_ICER0–ICER3 | `0xE000E180` |
| NVIC Priority Registers | `0xE000E400` |

Additional definitions:

- `NO_OF_PR_IMPLEMENTED = 4` priority bits.
- `NVIC_IRQ_PRI0` through `NVIC_IRQ_PRI15` macros.

### Memory and Bus Map

Includes base addresses for:

- Main Flash: `0x08000000`
- SRAM1: `0x20000000`
- SRAM2: `0x2001C000`
- System ROM: `0x1FFF0000`
- APB1 and APB2
- AHB1 and AHB2

### Peripheral Register Structures

Custom volatile register structures (`*_RegDef_t`) for:

- GPIOA–GPIOI
- RCC
- EXTI
- SYSCFG
- SPI1–SPI4
- I2C1–I2C3
- USART1–USART3
- UART4–UART5
- USART6

### Clock Control and IRQ Definitions

Includes:

- Peripheral clock enable/disable macros (`*_PCLK_EN()` / `*_PCLK_DI()`).
- `GPIO_BASEADDR_TO_CODE(x)` port-to-EXTI mapper.
- Interrupt vector definitions (`IRQNO_EXTI0` through `IRQNO_USART6`).
- Peripheral register bit-position macros.

---

# 2. RCC Clock Driver

**Files:**
- `stm32f407xx_rcc_driver.h`
- `stm32f407xx_rcc_driver.c`

Dynamically calculates the active peripheral clock frequencies by reading RCC configuration registers.

### Supported Clock Sources

- HSI – 16 MHz
- HSE – 8 MHz
- PLLCLK – Decoded using `RCC->PLLCFGR`

The driver reads:

- `RCC->CFGR` – Clock source and prescaler configuration.
- `RCC->PLLCFGR` – PLL configuration.

It decodes:

- AHB prescaler (HPRE).
- APB1 prescaler (PPRE1).
- APB2 prescaler (PPRE2).

This allows I2C and USART timing registers to adapt to the configured system clock.

### Supported APIs

| API | Description |
|---|---|
| `RCC_GetPCLK1Value()` | Returns active APB1 peripheral clock frequency in Hz. |
| `RCC_GetPCLK2Value()` | Returns active APB2 peripheral clock frequency in Hz. |

**Peripheral clock mapping:**

| Bus | Connected Peripherals |
|---|---|
| APB1 | I2C1–I2C3, USART2–USART3, UART4–UART5 |
| APB2 | USART1, USART6 |

---

# 3. GPIO and EXTI Driver

**Files:**
- `stm32f407xx_gpio_driver.h`
- `stm32f407xx_gpio_driver.c`

Provides complete GPIO configuration, data I/O, and external interrupt handling.

## Configuration Structures

### `GPIO_PinConfig_t`

| Member | Description |
|---|---|
| `GPIO_PinNumber` | GPIO pin number (0–15). |
| `GPIO_PinMode` | Input, output, alternate function, analog, or interrupt mode. |
| `GPIO_PinPuPdControl` | No pull, pull-up, or pull-down. |
| `GPIO_PinOPType` | Push-pull or open-drain. |
| `GPIO_PinSpeed` | Low, medium, high, or very high. |
| `GPIO_PinAltFunMode` | Alternate function selection (AF0–AF15). |

### `GPIO_Handle_t`

Associates the GPIO peripheral pointer (`pGPIOx`) with its pin configuration structure (`GPIO_PinConfig`).

## Supported APIs

### Clock and Initialization

| API | Functionality |
|---|---|
| `GPIO_PeriClockControl()` | Enables/disables the AHB1 GPIO peripheral clock. |
| `GPIO_Init()` | Configures GPIO registers and EXTI when required. |
| `GPIO_DeInit()` | Resets the GPIO port using RCC AHB1 reset registers. |

The initialization routine configures:

- `MODER`
- `OTYPER`
- `OSPEEDR`
- `PUPDR`
- `AFR[0:1]`
- `SYSCFG->EXTICR`
- EXTI trigger and interrupt mask registers.

### Data I/O

| API | Functionality |
|---|---|
| `GPIO_ReadFromInputPin()` | Reads an individual pin using IDR. |
| `GPIO_ReadFromInputPort()` | Reads the complete 16-bit input port. |
| `GPIO_WriteToOutputPin()` | Writes to an individual output pin. |
| `GPIO_WriteToOutputPort()` | Writes to the output port. |
| `GPIO_ToggleOutputPin()` | Toggles an output pin while preserving other pins. |

### Interrupt Handling

| API | Functionality |
|---|---|
| `GPIO_IRQConfig()` | Enables/disables the corresponding NVIC interrupt. |
| `GPIO_IT_PriorityConfig()` | Configures NVIC interrupt priority. |
| `GPIO_IRQHandling()` | Handles EXTI interrupt pending flags. |

The driver directly configures NVIC ISER/ICER and IPR registers and clears pending flags in `EXTI->PR`.

---

# 4. SPI Driver

**Files:**
- `stm32f407xx_spi_driver.h`
- `stm32f407xx_spi_driver.c`

Implements master/slave SPI communication with blocking and interrupt-driven data transfer.

## Configuration Structures

### `SPI_Config_t`

| Member | Supported Configuration |
|---|---|
| `SPI_DeviceMode` | Master / Slave |
| `SPI_BusConfig` | Full Duplex / Half Duplex / Simplex RX |
| `SPI_DFF` | 8-bit / 16-bit |
| `SPI_CPHA` | Low / High |
| `SPI_CPOL` | Low / High |
| `SPI_SSM` | Software NSS enabled / disabled |
| `SPI_Speed` | Clock prescaler DIV2–DIV256 |

### `SPI_Handle_t`

Maintains:

- SPI peripheral pointer (`pSPIx`).
- SPI configuration structure.
- TX/RX buffer pointers.
- TX/RX transfer counters (`TxLen`, `RxLen`).
- Non-blocking transfer states:
  - `SPI_READY`
  - `SPI_BUSY_IN_TX`
  - `SPI_BUSY_IN_RX`

## Supported APIs

### Setup and Control

| API | Functionality |
|---|---|
| `SPI_PeriClockControl()` | Controls SPI peripheral clock. |
| `SPI_Init()` | Configures SPI CR1 and CR2 registers. |
| `SPI_DeInit()` | Resets the SPI peripheral. |
| `SPI_EnorDi()` | Enables/disables SPI using SPE. |
| `SPI_SSIEnable()` | Controls internal slave select. |
| `SPI_SSOEEnable()` | Controls hardware NSS output. |

### Blocking Data Transfer

| API | Functionality |
|---|---|
| `SPI_SendData()` | Polls TXE and transmits data. |
| `SPI_ReceiveData()` | Polls RXNE and receives data. |

Supports both 8-bit and 16-bit data frames through the SPI data register (DR).

### Interrupt-Driven Data Transfer

| API | Functionality |
|---|---|
| `SPI_SendDataIT()` | Starts non-blocking transmission. |
| `SPI_ReceiveDataIT()` | Starts non-blocking reception. |
| `SPI_IRQConfig()` | Configures SPI NVIC interrupt. |
| `SPI_IT_PriorityConfig()` | Configures interrupt priority. |
| `SPI_IRQHandling()` | Processes SPI interrupt events. |

Interrupt-driven transfers use:

- TXEIE – Transmit buffer empty interrupt.
- RXNEIE – Receive buffer not empty interrupt.
- ERRIE – Error interrupt enable.

Application callbacks:

- `SPI_EVENT_TX_CMPLT`
- `SPI_EVENT_RX_CMPLT`
- `SPI_EVENT_OVR_ERR`

### Stream Cleanup and Error Handling

| API | Functionality |
|---|---|
| `SPI_CloseTransmission()` | Disables TX interrupts and resets transfer state. |
| `SPI_CloseReception()` | Disables RX interrupts and resets transfer state. |
| `SPI_ClearOVRFlag()` | Clears overrun using the DR-then-SR read sequence. |

---

# 5. I2C Driver

**Files:**
- `stm32f407xx_i2c_driver.h`
- `stm32f407xx_i2c_driver.c`

Implements I2C master and slave communication with blocking and interrupt-driven transfer support.

## Configuration Structures

### `I2C_Config_t`

| Member | Supported Configuration |
|---|---|
| `I2C_SCLSpeed` | Standard Mode: 100 kHz |
| | Fast Mode: 200 kHz / 400 kHz |
| `I2C_DeviceAddress` | 7-bit own device address. |
| `I2C_ACKControl` | ACK enabled / disabled. |
| `I2C_FMDutyCycle` | Duty cycle 2 or 16/9. |

### `I2C_Handle_t`

Maintains:

- I2C peripheral pointer (`pI2Cx`).
- I2C configuration.
- TX/RX buffer pointers and lengths.
- Transfer state (`I2C_READY`, `BUSY_IN_RX`, `BUSY_IN_TX`).
- Target device address (`DevAddr`).
- Receive size (`RxSize`).
- Repeated START control (`Sr`).

## Supported APIs

### Setup and Control

| API | Functionality |
|---|---|
| `I2C_PeriClockControl()` | Controls I2C peripheral clock. |
| `I2C_Init()` | Configures I2C timing and control registers. |
| `I2C_DeInit()` | Resets I2C peripheral. |
| `I2C_EnorDi()` | Enables/disables I2C peripheral. |
| `I2C_ManageAcking()` | Enables/disables hardware ACK generation. |

The driver automatically calculates:

- CR2 FREQ.
- CCR timing values.
- TRISE.
- 7-bit own address using OAR1.

Timing calculations use `RCC_GetPCLK1Value()`.

### Blocking Master Communication

| API | Functionality |
|---|---|
| `I2C_MasterSendData()` | Sends data to a slave device. |
| `I2C_MasterReceiveData()` | Receives data from a slave device. |

Implements:

- START condition (SB).
- 7-bit address transmission (ADDR).
- TXE/BTF status checks.
- Single-byte and multi-byte receive handling.
- NACK-before-STOP sequence.
- STOP condition generation.

### Interrupt-Driven Master Communication

| API | Functionality |
|---|---|
| `I2C_MasterSendDataIT()` | Starts interrupt-driven master transmission. |
| `I2C_MasterReceiveDataIT()` | Starts interrupt-driven master reception. |
| `I2C_CloseSendData()` | Closes transmission. |
| `I2C_CloseReceiveData()` | Closes reception. |

Supports repeated START conditions (`Sr`) and uses:

- ITEVFEN – Event interrupt enable.
- ITBUFEN – Buffer interrupt enable.
- ITERREN – Error interrupt enable.

### Slave Communication

| API | Functionality |
|---|---|
| `I2C_SlaveSendData()` | Writes a byte to the I2C data register. |
| `I2C_SlaveReceiveData()` | Reads a byte from the I2C data register. |

Used inside `I2C_ApplicationEventCallback()`.

Supported events:

- `I2C_EV_DATA_REQ`
- `I2C_EV_DATA_RCV`

### Event and Error Interrupt Handling

| API | Functionality |
|---|---|
| `I2C_IRQConfig()` | Configures NVIC interrupt. |
| `I2C_IT_PriorityConfig()` | Configures interrupt priority. |
| `I2C_EV_IRQHandling()` | Handles I2C event interrupts. |
| `I2C_ER_IRQHandling()` | Handles I2C error interrupts. |

Supported event flags:

- SB
- ADDR
- BTF
- STOPF
- TXE
- RXNE

Supported error flags:

- BERR
- ARLO
- AF
- OVR
- TIMEOUT

Application notifications are provided through `I2C_ApplicationEventCallback()`.

---

# 6. USART / UART Driver

**Files:**
- `stm32f407xx_usart_driver.h`
- `stm32f407xx_usart_driver.c`

Implements USART/UART communication with configurable baud rate, framing, polling, and interrupt-driven data transfer.

## Configuration Structures

### `USART_Config_t`

| Member | Supported Configuration |
|---|---|
| `USART_Mode` | TX / RX / TXRX |
| `USART_Baud` | 1200 baud up to 3 Mbps |
| `USART_NoOfStopBits` | 1, 0.5, 2, 1.5 |
| `USART_WordLength` | 8-bit / 9-bit |
| `USART_ParityControl` | Disabled / Even / Odd |
| `USART_HWFlowControl` | None / CTS / RTS / CTS-RTS |

### `USART_Handle_t`

Maintains:

- USART peripheral pointer (`pUSARTx`).
- USART configuration.
- TX/RX buffer pointers.
- TX/RX transfer lengths.
- Independent `TxBusyState` and `RxBusyState`.

## Supported APIs

### Setup and Baud Rate Configuration

| API | Functionality |
|---|---|
| `USART_PeriClockControl()` | Controls USART peripheral clock. |
| `USART_Init()` | Configures USART control registers. |
| `USART_DeInit()` | Resets USART peripheral. |
| `USART_EnorDi()` | Enables/disables USART. |
| `USART_SetBaudRate()` | Configures baud rate dynamically. |

Configures:

- CR1 – TE, RE, word length, parity.
- CR2 – Stop bits.
- CR3 – Hardware flow control (CTSE/RTSE).
- BRR – Baud rate register.

Supports fractional baud rate generation with OVER8/OVER16 oversampling using APB1/APB2 clock frequencies.

### Blocking and Interrupt-Driven Data Transfer

| API | Functionality |
|---|---|
| `USART_SendData()` | Blocking transmission. |
| `USART_ReceiveData()` | Blocking reception. |
| `USART_SendDataIT()` | Interrupt-driven transmission. |
| `USART_ReceiveDataIT()` | Interrupt-driven reception. |

Supports 8-bit and 9-bit frames, including parity-bit masking when enabled.

### Flags and Interrupt Handling

| API | Functionality |
|---|---|
| `USART_GetFlagStatus()` | Reads USART status flags. |
| `USART_ClearFlag()` | Clears applicable USART status flags. |
| `USART_IRQInterruptConfig()` | Configures USART NVIC interrupt. |
| `USART_IRQPriorityConfig()` | Configures interrupt priority. |
| `USART_IRQHandling()` | Handles USART interrupt events. |

Supported events and flags:

- TC – Transmission complete.
- TXE – Transmit data register empty.
- RXNE – Receive data register not empty.
- CTS – Clear to send.
- IDLE – Idle line detection.
- ORE – Overrun error.
- FE – Framing error.
- NE – Noise error.

Application notifications are provided through `USART_ApplicationEventCallback()`.

---

# Quick-Start Integration

## Project Setup – STM32CubeIDE / ARM GCC

Follow these steps to integrate the driver suite into an STM32CubeIDE project.

**Step 1 – Copy Driver Files**

Copy the following directories into your STM32F407 project:

```text
Drivers/Inc
Drivers/Src
```

**Step 2 – Configure Include Paths**

Navigate to:

```text
Project Properties
    → C/C++ Build
        → Settings
            → MCU GCC Compiler
                → Include paths
```

Add:

```text
Drivers/Inc
```

**Step 3 – Add Source Files**

Ensure all `.c` files inside `Drivers/Src` are included in the project build.

**Step 4 – Include the Device Header**

Include the main device header in your application source files:

```c
#include "stm32f407xx.h"
```

This header provides access to the peripheral register definitions and driver APIs.

---

# Example Application

## Blinking the Onboard Green LED – PD12

The STM32F407G-DISC1 Discovery board has an onboard green LED connected to **GPIOD Pin 12**.

### Application Code

```c
#include "stm32f407xx.h"

int main(void)
{
    GPIO_Handle_t GpioLed;

    GpioLed.pGPIOx = GPIOD;

    GpioLed.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_NO_12;
    GpioLed.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUT;
    GpioLed.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_HIGH;
    GpioLed.GPIO_PinConfig.GPIO_PinOPType = GPIO_OTYPE_PP;
    GpioLed.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;

    GPIO_PeriClockControl(GPIOD, ENABLE);

    GPIO_Init(&GpioLed);

    while (1)
    {
        GPIO_ToggleOutputPin(GPIOD, GPIO_PIN_NO_12);

        for (volatile uint32_t i = 0; i < 500000; i++);
    }
}
```

### Expected Output

The onboard green LED (PD12) continuously toggles ON and OFF.

---

## Project Highlights

- [x] Custom STM32F407 device header.
- [x] Register-level GPIO configuration.
- [x] External interrupt (EXTI) support.
- [x] Dynamic RCC clock frequency calculation.
- [x] SPI master/slave communication.
- [x] SPI blocking and interrupt-driven transfers.
- [x] I2C master/slave communication.
- [x] I2C blocking and interrupt-driven transfers.
- [x] USART/UART polling and interrupt-driven communication.
- [x] Direct NVIC configuration.
- [x] No STM32 HAL dependency.

---

**Target MCU:** STM32F407VGT6  
**Development Board:** STM32F407G-DISC1 Discovery  
**Programming Language:** Embedded C  
**Development Environment:** STM32CubeIDE / ARM GCC  
**Driver Architecture:** Bare-Metal, Register-Level

