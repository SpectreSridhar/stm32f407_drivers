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
