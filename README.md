# stm32f407_drivers
Bare-metal peripheral drivers (GPIO, SPI, I2C, UART) for STM32F407G-DISC1
# STM32F407G-DISC1 Bare-Metal Peripheral Drivers

![MCU](https://img.shields.io/badge/MCU-STM32F407VGT6-blue)
![Core](https://img.shields.io/badge/Core-ARM%20Cortex--M4F-lightgrey)
![Language](https://img.shields.io/badge/Language-C%20(Register--Level)-orange)
![Dependencies](https://img.shields.io/badge/Dependencies-Zero%20HAL%20%2F%20Bare--Metal-green)

A complete, register-level embedded peripheral driver suite written from scratch in C for the **STM32F407VGT6** microcontroller on the **STM32F407G-DISC1** Discovery board. Built directly on memory-mapped register structures (`stm32f407xx.h`) with direct ARM Cortex-M4 NVIC register control—zero ST HAL or Standard Peripheral Library dependencies.

---

## Table of Contents
- [Repository Architecture](#repository-architecture)
- [MCU Device Layer (`stm32f407xx.h`)](#mcu-device-layer-stm32f407xxh)
- [RCC Clock Driver (`stm32f407xx_rcc_driver`)](#rcc-clock-driver-stm32f407xx_rcc_driver)
- [GPIO & EXTI Driver (`stm32f407xx_gpio_driver`)](#gpio--exti-driver-stm32f407xx_gpio_driver)
- [SPI Driver (`stm32f407xx_spi_driver`)](#spi-driver-stm32f407xx_spi_driver)
- [I2C Driver (`stm32f407xx_i2c_driver`)](#i2c-driver-stm32f407xx_i2c_driver)
- [USART / UART Driver (`stm32f407xx_usart_driver`)](#usart--uart-driver-stm32f407xx_usart_driver)
- [Quick-Start Integration & Examples](#quick-start-integration--examples)

---

## Repository Architecture

```text
Drivers/
├── Inc/
│   ├── stm32f407xx.h               # Memory map, peripheral register structs, clock macros, NVIC & IRQ definitions
│   ├── stm32f407xx_rcc_driver.h    # Runtime APB1 (PCLK1) & APB2 (PCLK2) clock frequency query prototypes
│   ├── stm32f407xx_gpio_driver.h   # GPIO pin/handle structures, mode/speed/AF macros & API prototypes
│   ├── stm32f407xx_spi_driver.h    # SPI config/handle structures, bus/frame/clock macros & API prototypes
│   ├── stm32f407xx_i2c_driver.h    # I2C config/handle structures, SM/FM speed macros & API prototypes
│   └── stm32f407xx_usart_driver.h  # USART/UART config/handle structures, baud/framing macros & API prototypes
└── Src/
    ├── stm32f407xx_rcc_driver.c    # RCC_CFGR clock source (HSI/HSE/PLL) & AHB/APB1/APB2 prescaler decoding
    ├── stm32f407xx_gpio_driver.c   # Port clock control, MODER/OTYPER/OSPEEDR/PUPDR/AFR, SYSCFG EXTI & NVIC
    ├── stm32f407xx_spi_driver.c    # Master/Slave SPI, 8/16-bit DFF, NSS/SSI/SSOE & TXE/RXNE/OVR IRQ engine
    ├── stm32f407xx_i2c_driver.c    # Standard/Fast mode CCR & TRISE setup, 7-bit addressing, EV/ER IRQ handlers
    └── stm32f407xx_usart_driver.c  # Fractional baud rate generator (OVER8/16), polling & interrupt TX/RX

## MCU Device Layer (`stm32f407xx.h`)

Defines the foundational hardware abstraction layer directly from the **STM32F407 Reference Manual (RM0090)**:

* **ARM Cortex-M4 NVIC Registers:** Direct pointers to `NVIC_ISER0`–`ISER3` (`0xE000E100`), `NVIC_ICER0`–`ICER3` (`0xE000E180`), and `NVIC_PR_BASE_ADDR` (`0xE000E400`) with `NO_OF_PR_IMPLEMENTED = 4` priority bits and `NVIC_IRQ_PRI0`–`NVIC_IRQ_PRI15` macros.
* **Memory & Bus Map:** Base addresses for Main Flash (`0x08000000`), SRAM1 (`0x20000000`), SRAM2 (`0x2001C000`), System ROM (`0x1FFF0000`), `APB1`, `APB2`, `AHB1`, and `AHB2`.
* **Peripheral Register Structures (`*_RegDef_t`):** `volatile` memory-mapped register structs for `GPIOA`–`GPIOI`, `RCC`, `EXTI`, `SYSCFG`, `SPI1`–`SPI4`, `I2C1`–`I2C3`, and `USART1`–`USART3` / `UART4`–`UART5` / `USART6`.
* **Clock Control & IRQ Definitions:** `*_PCLK_EN()` / `*_PCLK_DI()` macros for all supported peripherals, `GPIO_BASEADDR_TO_CODE(x)` port-to-EXTI mapper, vector table IRQ numbers (`IRQNO_EXTI0` through `IRQNO_USART6`), and register bit-position macros.

---

## RCC Clock Driver (`stm32f407xx_rcc_driver`)

Dynamically resolves peripheral bus frequencies at runtime by reading `RCC->CFGR` (`SWS` clock source bits `[3:2]` for `16 MHz` HSI, `8 MHz` HSE, or `PLLCLK` decoded from `RCC->PLLCFGR`, along with `HPRE`, `PPRE1`, and `PPRE2` prescaler tables) so I2C and USART timing registers automatically adapt to any system clock configuration.

| API Prototype | Description |
| :--- | :--- |
| `uint32_t RCC_GetPCLK1Value(void)` | Returns the active **APB1** peripheral clock frequency in Hz (used by `I2C1`–`I2C3`, `USART2`–`USART3`, and `UART4`–`UART5`). |
| `uint32_t RCC_GetPCLK2Value(void)` | Returns the active **APB2** peripheral clock frequency in Hz (used by `USART1` and `USART6`). |

---

## GPIO & EXTI Driver (`stm32f407xx_gpio_driver`)

### Configuration Structures
* **`GPIO_PinConfig_t`:** `GPIO_PinNumber` (`GPIO_PIN_NO_0`–`15`), `GPIO_PinMode` (`GPIO_MODE_IN`, `OUT`, `ALTFN`, `ANALOG`, `IT_FT`, `IT_RT`, `IT_FRT`), `GPIO_PinPuPdControl` (`GPIO_NO_PUPD`, `PU`, `PD`), `GPIO_PinOPType` (`GPIO_OTYPE_PP`, `OD`), `GPIO_PinSpeed` (`GPIO_SPEED_LOW`, `MEDIUM`, `HIGH`, `VERY_HIGH`), `GPIO_PinAltFunMode` (`GPIO_PIN_ALTFN_0`–`15`).
* **`GPIO_Handle_t`:** Associates `*pGPIOx` (`GPIOA`–`GPIOI`) with `GPIO_PinConfig`.

### Supported APIs

| Category | API Prototype | Functionality |
| :--- | :--- | :--- |
| **Clock & Init** | `GPIO_PeriClockControl(pGPIOx, EnorDi)`<br>`GPIO_Init(pGPIOHandle)`<br>`GPIO_DeInit(pGPIOx)` | Enables/disables AHB1 port clock; configures `MODER`, `OTYPER`, `OSPEEDR`, `PUPDR`, `AFR[0:1]`, or `SYSCFG->EXTICR` + `EXTI` trigger/mask registers; resets port via `RCC->AHB1RSTR`. |
| **Data I/O** | `GPIO_ReadFromInputPin(pGPIOx, PinNumber)`<br>`GPIO_ReadFromInputPort(pGPIOx)`<br>`GPIO_WriteToOutputPin(pGPIOx, PinNumber, value)`<br>`GPIO_WriteToOutputPort(pGPIOx, value)`<br>`GPIO_ToggleOutputPin(pGPIOx, PinNumber)` | Reads single pin (`IDR`) or full 16-bit port; writes or XOR-toggles output pins (`ODR`) while preserving upper reserved bits. |
| **Interrupts** | `GPIO_IRQConfig(IRQNumber, EnorDi)`<br>`GPIO_IT_PriorityConfig(IRQNumber, IRQPriority)`<br>`GPIO_IRQHandling(PinNumber)` | Configures NVIC `ISER`/`ICER` and `IPR` registers; clears pending interrupt flag in `EXTI->PR`. |

---

## SPI Driver (`stm32f407xx_spi_driver`)

### Configuration Structures
* **`SPI_Config_t`:** `SPI_DeviceMode` (`SPI_DEVICE_MODE_MASTER`, `SLAVE`), `SPI_BusConfig` (`SPI_BUS_CONFIG_FD`, `HD`, `SIM_RXONLY`), `SPI_DFF` (`SPI_DFF_8BITS`, `16BITS`), `SPI_CPHA` (`SPI_CPHA_LOW`, `HIGH`), `SPI_CPOL` (`SPI_CPOL_LOW`, `HIGH`), `SPI_SSM` (`SPI_SSM_DI`, `EN`), `SPI_Speed` (`SPI_SPEED_DIV2`–`DIV256`).
* **`SPI_Handle_t`:** Holds `*pSPIx` (`SPI1`–`SPI3`), `SPIConfig`, TX/RX buffer pointers, byte counters (`TxLen`, `RxLen`), and non-blocking states (`SPI_READY`, `SPI_BUSY_IN_TX`, `SPI_BUSY_IN_RX`).

### Supported APIs

| Category | API Prototype | Functionality |
| :--- | :--- | :--- |
| **Setup & Control** | `SPI_PeriClockControl(pSPIx, EnorDi)`<br>`SPI_Init(pSPIHandle)` / `SPI_DeInit(pSPIx)`<br>`SPI_EnorDi(pSPIx, EnorDi)`<br>`SPI_SSIEnable(pSPIx, EnorDi)`<br>`SPI_SSOEEnable(pSPIx, EnorDi)` | Configures `CR1`/`CR2` parameters, toggles peripheral enable (`SPE`), manages internal slave select (`SSI` to prevent `MODF`), and controls hardware NSS output (`SSOE`). |
| **Blocking I/O** | `SPI_SendData(pSPIx, pTxBuffer, Len)`<br>`SPI_ReceiveData(pSPIx, pRxBuffer, Len)` | Polls `TXE` / `RXNE` flags in `SR` and transfers 8-bit or 16-bit frames via `DR`. |
| **Interrupt I/O** | `SPI_SendDataIT(pSPIHandle, pTxBuffer, Len)`<br>`SPI_ReceiveDataIT(pSPIHandle, pRxBuffer, Len)`<br>`SPI_IRQConfig(...)` / `SPI_IT_PriorityConfig(...)`<br>`SPI_IRQHandling(pHandle)` | Non-blocking transfers driven by `TXEIE`, `RXNEIE`, and `ERRIE` (Overrun error handling), invoking `SPI_ApplicationEventCallback()` on `SPI_EVENT_TX_CMPLT`, `RX_CMPLT`, or `OVR_ERR`. |
| **Stream Cleanup** | `SPI_CloseTransmission(pHandle)`<br>`SPI_CloseReception(pHandle)`<br>`SPI_ClearOVRFlag(pSPIx)` | Disables buffer interrupts, resets handle state to `SPI_READY`, and clears overrun (`OVR`) flags via the `DR`-then-`SR` sequence. |

---

## I2C Driver (`stm32f407xx_i2c_driver`)

### Configuration Structures
* **`I2C_Config_t`:** `I2C_SCLSpeed` (`I2C_SCL_SPEED_SM` 100 kHz, `FM2K` 200 kHz, `FM4K` 400 kHz), `I2C_DeviceAddress` (7-bit own address), `I2C_ACKControl` (`I2C_ACK_ENABLE`, `DISABLE`), `I2C_FMDutyCycle` (`I2C_FM_DUTY_2`, `I2C_FM_DUTY_16_9`).
* **`I2C_Handle_t`:** Holds `*pI2Cx` (`I2C1`–`I2C3`), `I2C_Config`, TX/RX buffers & lengths, `TxRxState` (`I2C_READY`, `BUSY_IN_RX`, `BUSY_IN_TX`), target `DevAddr`, `RxSize`, and Repeated Start flag (`Sr`: `I2C_ENABLE_SR` / `I2C_DISABLE_SR`).

### Supported APIs

| Category | API Prototype | Functionality |
| :--- | :--- | :--- |
| **Setup & Control** | `I2C_PeriClockControl(pI2Cx, EnorDi)`<br>`I2C_Init(pI2CHandle)` / `I2C_DeInit(pI2Cx)`<br>`I2C_EnorDi(pI2Cx, EnorDi)`<br>`I2C_ManageAcking(pI2Cx, EnorDi)` | Computes `CR2->FREQ`, `CCR` (Standard/Fast duty cycles), and `TRISE` automatically from `RCC_GetPCLK1Value()`; programs 7-bit `OAR1` and manages hardware ACK generation. |
| **Master Blocking** | `I2C_MasterSendData(pI2CHandle, pTxBuffer, Len, SlaveAddr)`<br>`I2C_MasterReceiveData(pI2CHandle, pRxBuffer, Len, SlaveAddr)` | Executes `START` (`SB`), 7-bit address phase (`ADDR`), single-byte and multi-byte NACK-before-STOP sequences, `TXE`/`BTF` checks, and `STOP`. |
| **Master Interrupt** | `I2C_MasterSendDataIT(..., Sr)`<br>`I2C_MasterReceiveDataIT(..., Sr)`<br>`I2C_CloseSendData(...)` / `I2C_CloseReceiveData(...)` | Non-blocking state machine supporting Repeated Start (`Sr`), enabling `ITEVFEN`, `ITBUFEN`, and `ITERREN`. |
| **Slave I/O** | `I2C_SlaveSendData(pI2Cx, data)`<br>`I2C_SlaveReceiveData(pI2Cx)` | Byte-level `DR` read/write used inside `I2C_ApplicationEventCallback()` on `I2C_EV_DATA_REQ` and `I2C_EV_DATA_RCV`. |
| **Event & Error ISRs** | `I2C_IRQConfig(...)` / `I2C_IT_PriorityConfig(...)`<br>`I2C_EV_IRQHandling(pI2CHandle)`<br>`I2C_ER_IRQHandling(pI2CHandle)` | Handles `SB`, `ADDR`, `BTF`, `STOPF`, `TXE`, and `RXNE` events plus `BERR`, `ARLO`, `AF`, `OVR`, and `TIMEOUT` errors via `I2C_ApplicationEventCallback()`. |

---

## USART / UART Driver (`stm32f407xx_usart_driver`)

### Configuration Structures
* **`USART_Config_t`:** `USART_Mode` (`USART_MODE_ONLY_TX`, `ONLY_RX`, `TXRX`), `USART_Baud` (`USART_STD_BAUD_1200` up to `USART_STD_BAUD_3M`), `USART_NoOfStopBits` (`USART_STOPBITS_1`, `0_5`, `2`, `1_5`), `USART_WordLength` (`USART_WORDLEN_8BITS`, `9BITS`), `USART_ParityControl` (`USART_PARITY_DISABLE`, `EN_EVEN`, `EN_ODD`), `USART_HWFlowControl` (`USART_HW_FLOW_CTRL_NONE`, `CTS`, `RTS`, `CTS_RTS`).
* **`USART_Handle_t`:** Holds `*pUSARTx` (`USART1`–`USART3`, `UART4`–`UART5`, `USART6`), `USART_Config`, TX/RX buffers, lengths, and independent `TxBusyState` / `RxBusyState` flags.

### Supported APIs

| Category | API Prototype | Functionality |
| :--- | :--- | :--- |
| **Setup & Baud** | `USART_PeriClockControl(pUSARTx, EnorDi)`<br>`USART_Init(pUSARTHandle)` / `USART_DeInit(pUSARTx)`<br>`USART_EnorDi(pUSARTx, EnOrDi)`<br>`USART_SetBaudRate(pUSARTx, BaudRate)` | Configures `CR1` (`TE`/`RE`, word length, parity), `CR2` (stop bits), `CR3` (`CTSE`/`RTSE`), and calculates `BRR` mantissa & fraction for 8x or 16x oversampling using `PCLK1`/`PCLK2`. |
| **Blocking & IT I/O** | `USART_SendData(...)` / `USART_ReceiveData(...)`<br>`USART_SendDataIT(...)` / `USART_ReceiveDataIT(...)` | Supports both 8-bit and 9-bit frames (masking parity bit when enabled) in polling or interrupt-driven modes. |
| **Flags & ISRs** | `USART_GetFlagStatus(pUSARTx, FlagName)`<br>`USART_ClearFlag(pUSARTx, StatusFlagName)`<br>`USART_IRQInterruptConfig(...)` / `USART_IRQPriorityConfig(...)`<br>`USART_IRQHandling(pHandle)` | Handles `TC`, `TXE`, `RXNE`, `CTS`, `IDLE`, and error flags (`ORE`, `FE`, `NE`), notifying the application via `USART_ApplicationEventCallback()`. |

---

## Quick-Start Integration & Examples

### Project Setup (STM32CubeIDE / ARM GCC)
1. Copy `Drivers/Inc` and `Drivers/Src` into your STM32F407 project directory.
2. Add `Drivers/Inc` under **Project Properties → C/C++ Build → Settings → MCU GCC Compiler → Include paths**.
3. Ensure `Drivers/Src` is registered as a **Source Location** so all `.c` driver files compile and link cleanly.
4. Include `#include "stm32f407xx.h"` in your application source files—it automatically includes all peripheral driver headers.

### Example: Toggling Onboard Green LED (`PD12`) on STM32F407G-DISC1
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
