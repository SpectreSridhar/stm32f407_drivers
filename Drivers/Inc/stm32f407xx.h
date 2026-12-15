/*
 * @file    stm32f407xx.h
 * @brief   Device-specific header file for STM32F407xx microcontrollers
 *          (targeted for the STM32F407G-DISC1 discovery board).
 *          Defines ARM Cortex-M4 NVIC registers, memory & bus base addresses,
 *          peripheral register map structures, peripheral base pointers, RCC
 *          clock enable/disable macros, IRQ numbers, and register bit positions.
 *
 *  Created on: Sep 29, 2026
 *      Author: Sridharan. S
 */

#ifndef INC_STM32F407XX_H_
#define INC_STM32F407XX_H_

#include <stddef.h>
#include <stdint.h>

/* ============================================================================
 *                ARM Cortex-M4 Processor-Specific NVIC Registers
 * ============================================================================
 */

/* Interrupt Set-Enable Registers (NVIC_ISER0 - NVIC_ISER3) for IRQ 0 to 81 */
#define NVIC_ISER0_BASE_ADDR       ((volatile uint32_t*) 0xE000E100U)
#define NVIC_ISER1_BASE_ADDR       ((volatile uint32_t*) 0xE000E104U)
#define NVIC_ISER2_BASE_ADDR       ((volatile uint32_t*) 0xE000E108U)
#define NVIC_ISER3_BASE_ADDR       ((volatile uint32_t*) 0xE000E10CU)

/* Interrupt Clear-Enable Registers (NVIC_ICER0 - NVIC_ICER3) for IRQ 0 to 81 */
#define NVIC_ICER0_BASE_ADDR       ((volatile uint32_t*) 0xE000E180U)
#define NVIC_ICER1_BASE_ADDR       ((volatile uint32_t*) 0xE000E184U)
#define NVIC_ICER2_BASE_ADDR       ((volatile uint32_t*) 0xE000E188U)
#define NVIC_ICER3_BASE_ADDR       ((volatile uint32_t*) 0xE000E18CU)

/* Interrupt Priority Registers base address (NVIC_IPR0 - NVIC_IPR59) */
#define NVIC_PR_BASE_ADDR          ((volatile uint32_t*) 0xE000E400U)

/* Number of priority bits implemented per 8-bit field in STM32F4 NVIC (upper 4 bits) */
#define NO_OF_PR_IMPLEMENTED       4

/* ============================================================================
 *             Base Addresses of Embedded Memory Regions (Flash, SRAM, ROM)
 * ============================================================================
 */
#define FLASH_BASE_ADDR            0x08000000U  /* Main Flash memory base address (up to 1 MB on STM32F407VG) */
#define SRAM1_BASE_ADDR            0x20000000U  /* Main SRAM1 base address (112 KB) */
#define SRAM2_BASE_ADDR            0x2001C000U  /* Auxiliary SRAM2 base address (16 KB) */
#define SRAM                       SRAM1_BASE_ADDR
#define ROM_BASE_ADDR              0x1FFF0000U  /* System memory (embedded bootloader ROM) base address */


/* ============================================================================
 *             Base Addresses of AHBx and APBx Peripheral Buses
 * ============================================================================
 */
#define PERIPH_BASE_ADDR           0x40000000U
#define APB1PERIPH_BASE_ADDR       PERIPH_BASE_ADDR  /* APB1 bus base address (max 42 MHz) */
#define APB2PERIPH_BASE_ADDR       0x40010000U       /* APB2 bus base address (max 84 MHz) */
#define AHB1PERIPH_BASE_ADDR       0x40020000U       /* AHB1 bus base address (max 168 MHz) */
#define AHB2PERIPH_BASE_ADDR       0x50000000U       /* AHB2 bus base address */


/* ============================================================================
 *             Base Addresses of Peripherals Hanging on AHB1 Bus
 * ============================================================================
 */
#define GPIOA_BASE_ADDR            (AHB1PERIPH_BASE_ADDR + 0x0000U)
#define GPIOB_BASE_ADDR            (AHB1PERIPH_BASE_ADDR + 0x0400U)
#define GPIOC_BASE_ADDR            (AHB1PERIPH_BASE_ADDR + 0x0800U)
#define GPIOD_BASE_ADDR            (AHB1PERIPH_BASE_ADDR + 0x0C00U)
#define GPIOE_BASE_ADDR            (AHB1PERIPH_BASE_ADDR + 0x1000U)
#define GPIOF_BASE_ADDR            (AHB1PERIPH_BASE_ADDR + 0x1400U)
#define GPIOG_BASE_ADDR            (AHB1PERIPH_BASE_ADDR + 0x1800U)
#define GPIOH_BASE_ADDR            (AHB1PERIPH_BASE_ADDR + 0x1C00U)
#define GPIOI_BASE_ADDR            (AHB1PERIPH_BASE_ADDR + 0x2000U)
#define GPIOJ_BASE_ADDR            (AHB1PERIPH_BASE_ADDR + 0x2400U)
#define GPIOK_BASE_ADDR            (AHB1PERIPH_BASE_ADDR + 0x2800U)
#define RCC_BASE_ADD               (AHB1PERIPH_BASE_ADDR + 0x3800U)


/* ============================================================================
 *             Base Addresses of Peripherals Hanging on APB1 Bus
 * ============================================================================
 */
#define I2C1_BASE_ADDR             (APB1PERIPH_BASE_ADDR + 0x5400U)
#define I2C2_BASE_ADDR             (APB1PERIPH_BASE_ADDR + 0x5800U)
#define I2C3_BASE_ADDR             (APB1PERIPH_BASE_ADDR + 0x5C00U)

#define SPI2_BASE_ADDR             (APB1PERIPH_BASE_ADDR + 0x3800U)
#define SPI3_BASE_ADDR             (APB1PERIPH_BASE_ADDR + 0x3C00U)

#define USART2_BASE_ADDR           (APB1PERIPH_BASE_ADDR + 0x4400U)
#define USART3_BASE_ADDR           (APB1PERIPH_BASE_ADDR + 0x4800U)
#define UART4_BASE_ADDR            (APB1PERIPH_BASE_ADDR + 0x4C00U)
#define UART5_BASE_ADDR            (APB1PERIPH_BASE_ADDR + 0x5000U)
#define UART7_BASE_ADDR            (APB1PERIPH_BASE_ADDR + 0x7800U)
#define UART8_BASE_ADDR            (APB1PERIPH_BASE_ADDR + 0x7C00U)

/* ============================================================================
 *             Base Addresses of Peripherals Hanging on APB2 Bus
 * ============================================================================
 */
#define EXTI_BASE_ADDR             (APB2PERIPH_BASE_ADDR + 0x3C00U)
#define SPI1_BASE_ADDR             (APB2PERIPH_BASE_ADDR + 0x3000U)
#define SPI4_BASE_ADDR             (APB2PERIPH_BASE_ADDR + 0x3400U)
#define SYSCFG_BASE_ADDR           (APB2PERIPH_BASE_ADDR + 0x3800U)
#define USART1_BASE_ADDR           (APB2PERIPH_BASE_ADDR + 0x1000U)
#define USART6_BASE_ADDR           (APB2PERIPH_BASE_ADDR + 0x1400U)


/* ============================================================================
 *             Peripheral Register Definition Structures
 * ============================================================================
 */

/**
 * @brief   GPIO peripheral register map structure (offsets 0x00 to 0x24).
 *          Note: Registers of a peripheral are specific to the MCU (see RM0090).
 */
typedef struct{
	volatile uint32_t MODER;     /* 0x00: GPIO port mode register (volatile: updated every AHB1 cycle) */
	volatile uint32_t OTYPER;    /* 0x04: GPIO port output type register */
	volatile uint32_t OSPEEDR;   /* 0x08: GPIO port output speed register */
	volatile uint32_t PUPDR;     /* 0x0C: GPIO port pull-up/pull-down register */
	volatile uint32_t IDR;       /* 0x10: GPIO port input data register */
	volatile uint32_t ODR;       /* 0x14: GPIO port output data register */
	volatile uint32_t BSRR;      /* 0x18: GPIO port bit set/reset register */
	volatile uint32_t LCKR;      /* 0x1C: GPIO port configuration lock register */
	volatile uint32_t AFR[2];    /* 0x20-0x24: AFR[0]-> AFRL (pins 0..7) and AFR[1]-> AFRH (pins 8..15) */
}GPIO_RegDef_t;

/**
 * @brief   RCC (Reset and Clock Control) register map structure (offsets 0x00 to 0x8C).
 */
typedef struct{
	volatile uint32_t CR;          /* 0x00: Clock control register */
	volatile uint32_t PLLCFGR;     /* 0x04: PLL configuration register */
	volatile uint32_t CFGR;        /* 0x08: Clock configuration register */
	volatile uint32_t CIR;         /* 0x0C: Clock interrupt register */
	volatile uint32_t AHB1RSTR;    /* 0x10: AHB1 peripheral reset register */
	volatile uint32_t AHB2RSTR;    /* 0x14: AHB2 peripheral reset register */
	volatile uint32_t AHB3RSTR;    /* 0x18: AHB3 peripheral reset register */
	uint32_t RESERVED0;            /* 0x1C: Reserved */
	volatile uint32_t APB1RSTR;    /* 0x20: APB1 peripheral reset register */
	volatile uint32_t APB2RSTR;    /* 0x24: APB2 peripheral reset register */
	uint32_t RESERVED1[2];         /* 0x28-0x2C: Reserved */
	volatile uint32_t AHB1ENR;     /* 0x30: AHB1 peripheral clock enable register */
	volatile uint32_t AHB2ENR;     /* 0x34: AHB2 peripheral clock enable register */
	volatile uint32_t AHB3ENR;     /* 0x38: AHB3 peripheral clock enable register */
	uint32_t RESERVED2;            /* 0x3C: Reserved */
	volatile uint32_t APB1ENR;     /* 0x40: APB1 peripheral clock enable register */
	volatile uint32_t APB2ENR;     /* 0x44: APB2 peripheral clock enable register */
	uint32_t RESERVED3[2];         /* 0x48-0x4C: Reserved */
	volatile uint32_t AHB1LPENR;   /* 0x50: AHB1 peripheral clock enable in low power mode */
	volatile uint32_t AHB2LPENR;   /* 0x54: AHB2 peripheral clock enable in low power mode */
	volatile uint32_t AHB3LPENR;   /* 0x58: AHB3 peripheral clock enable in low power mode */
	uint32_t RESERVED4;            /* 0x5C: Reserved */
	volatile uint32_t APB1LPENR;   /* 0x60: APB1 peripheral clock enable in low power mode */
	volatile uint32_t APB2LPENR;   /* 0x64: APB2 peripheral clock enable in low power mode */
	uint32_t RESERVED5[2];         /* 0x68-0x6C: Reserved */
	volatile uint32_t BDCR;        /* 0x70: Backup domain control register */
	volatile uint32_t CSR;         /* 0x74: Clock control & status register */
	uint32_t RESERVED6[2];         /* 0x78-0x7C: Reserved */
	volatile uint32_t SSCGR;       /* 0x80: Spread spectrum clock generation register */
	volatile uint32_t PLLI2SCFGR;  /* 0x84: PLLI2S configuration register */
	volatile uint32_t PLLSAICFGR;  /* 0x88: PLLSAI configuration register */
	volatile uint32_t DCKCFGR;     /* 0x8C: Dedicated clocks configuration register */
}RCC_RegDef_t;

/**
 * @brief   EXTI (External Interrupt/Event Controller) register map structure (offsets 0x00 to 0x14).
 */
typedef struct{
	volatile uint32_t IMR;    /* 0x00: Interrupt mask register */
	volatile uint32_t EMR;    /* 0x04: Event mask register */
	volatile uint32_t RTSR;   /* 0x08: Rising trigger selection register */
	volatile uint32_t FTSR;   /* 0x0C: Falling trigger selection register */
	volatile uint32_t SWIER;  /* 0x10: Software interrupt event register */
	volatile uint32_t PR;     /* 0x14: Pending register */
}EXTI_RegDef_t;

/**
 * @brief   SYSCFG (System Configuration Controller) register map structure (offsets 0x00 to 0x20).
 */
typedef struct{
	volatile uint32_t MEMRMP;     /* 0x00: Memory remap register */
	volatile uint32_t PMC;        /* 0x04: Peripheral mode configuration register */
	volatile uint32_t EXTICR[4];  /* 0x08-0x14: External interrupt configuration registers 1..4 */
	uint32_t RESERVED1[2];        /* 0x18-0x1C: Reserved */
	volatile uint32_t CMPCR;      /* 0x20: Compensation cell control register */
}SYSCFG_RegDef_t;

/**
 * @brief   SPI/I2S peripheral register map structure (offsets 0x00 to 0x20).
 */
typedef struct{
	volatile uint32_t CR[2];    /* 0x00-0x04: CR[0] -> SPI_CR1, CR[1] -> SPI_CR2 */
	volatile uint32_t SR;       /* 0x08: Status register */
	volatile uint32_t DR;       /* 0x0C: Data register */
	volatile uint32_t CRCPR;    /* 0x10: CRC polynomial register */
	volatile uint32_t RXCRCPR;  /* 0x14: RX CRC register */
	volatile uint32_t TXCRCPR;  /* 0x18: TX CRC register */
	volatile uint32_t I2SCFGR;  /* 0x1C: SPI_I2S configuration register */
	volatile uint32_t I2SPR;    /* 0x20: SPI_I2S prescaler register */
}SPI_RegDef_t;

/**
 * @brief   I2C peripheral register map structure (offsets 0x00 to 0x24).
 */
typedef struct{
	volatile uint32_t CR1;    /* 0x00: Control register 1 */
	volatile uint32_t CR2;    /* 0x04: Control register 2 */
	volatile uint32_t OAR1;   /* 0x08: Own address register 1 */
	volatile uint32_t OA2;    /* 0x0C: Own address register 2 */
	volatile uint32_t DR;     /* 0x10: Data register */
	volatile uint32_t SR1;    /* 0x14: Status register 1 */
	volatile uint32_t SR2;    /* 0x18: Status register 2 */
	volatile uint32_t CCR;    /* 0x1C: Clock control register */
	volatile uint32_t TRISE;  /* 0x20: TRISE register */
	volatile uint32_t FLTR;   /* 0x24: FLTR register (analog/digital noise filter) */
}I2C_RegDef_t;

/**
 * @brief   USART/UART peripheral register map structure (offsets 0x00 to 0x18).
 */
typedef struct{
	volatile uint32_t SR;    /* 0x00: Status register */
	volatile uint32_t DR;    /* 0x04: Data register */
	volatile uint32_t BRR;   /* 0x08: Baud rate register */
	volatile uint32_t CR1;   /* 0x0C: Control register 1 */
	volatile uint32_t CR2;   /* 0x10: Control register 2 */
	volatile uint32_t CR3;   /* 0x14: Control register 3 */
	volatile uint32_t GTPR;  /* 0x18: Guard time and prescaler register */
}USART_RegDef_t;


/* ============================================================================
 *             Peripheral Definitions (Typecasted Register Map Pointers)
 * ============================================================================
 */
#define GPIOA    ((GPIO_RegDef_t*)GPIOA_BASE_ADDR)
#define GPIOB    ((GPIO_RegDef_t*)GPIOB_BASE_ADDR)
#define GPIOC    ((GPIO_RegDef_t*)GPIOC_BASE_ADDR)
#define GPIOD    ((GPIO_RegDef_t*)GPIOD_BASE_ADDR)
#define GPIOE    ((GPIO_RegDef_t*)GPIOE_BASE_ADDR)
#define GPIOF    ((GPIO_RegDef_t*)GPIOF_BASE_ADDR)
#define GPIOG    ((GPIO_RegDef_t*)GPIOG_BASE_ADDR)
#define GPIOH    ((GPIO_RegDef_t*)GPIOH_BASE_ADDR)
#define GPIOI    ((GPIO_RegDef_t*)GPIOI_BASE_ADDR)

#define RCC      ((RCC_RegDef_t*)RCC_BASE_ADD)
#define EXTI     ((EXTI_RegDef_t*)EXTI_BASE_ADDR)
#define SYSCFG   ((SYSCFG_RegDef_t*)SYSCFG_BASE_ADDR)

#define SPI1     ((SPI_RegDef_t *)SPI1_BASE_ADDR)
#define SPI2     ((SPI_RegDef_t *)SPI2_BASE_ADDR)
#define SPI3     ((SPI_RegDef_t *)SPI3_BASE_ADDR)
#define SPI4     ((SPI_RegDef_t *)SPI4_BASE_ADDR)

#define I2C1     ((I2C_RegDef_t *)I2C1_BASE_ADDR)
#define I2C2     ((I2C_RegDef_t *)I2C2_BASE_ADDR)
#define I2C3     ((I2C_RegDef_t *)I2C3_BASE_ADDR)

#define USART1   ((USART_RegDef_t *)USART1_BASE_ADDR)
#define USART2   ((USART_RegDef_t *)USART2_BASE_ADDR)
#define USART3   ((USART_RegDef_t *)USART3_BASE_ADDR)
#define UART4    ((USART_RegDef_t *)UART4_BASE_ADDR)
#define UART5    ((USART_RegDef_t *)UART5_BASE_ADDR)
#define USART6   ((USART_RegDef_t *)USART6_BASE_ADDR)


/* ============================================================================
 *                      Peripheral Clock Enable Macros
 * ============================================================================
 */

/*
 * Clock enable macros for GPIOx peripherals (RCC_AHB1ENR)
 */
#define GPIOA_PCLK_EN()         (RCC->AHB1ENR |= (1U << 0))
#define GPIOB_PCLK_EN()         (RCC->AHB1ENR |= (1U << 1))
#define GPIOC_PCLK_EN()         (RCC->AHB1ENR |= (1U << 2))
#define GPIOD_PCLK_EN()         (RCC->AHB1ENR |= (1U << 3))
#define GPIOE_PCLK_EN()         (RCC->AHB1ENR |= (1U << 4))
#define GPIOF_PCLK_EN()         (RCC->AHB1ENR |= (1U << 5))
#define GPIOG_PCLK_EN()         (RCC->AHB1ENR |= (1U << 6))
#define GPIOH_PCLK_EN()         (RCC->AHB1ENR |= (1U << 7))
#define GPIOI_PCLK_EN()         (RCC->AHB1ENR |= (1U << 8))

/*
 * Clock enable macros for I2Cx peripherals (RCC_APB1ENR)
 */
#define I2C1_PCLK_EN()          (RCC->APB1ENR |= (1U << 21))
#define I2C2_PCLK_EN()          (RCC->APB1ENR |= (1U << 22))
#define I2C3_PCLK_EN()          (RCC->APB1ENR |= (1U << 23))

/*
 * Clock enable macros for SPIx peripherals (RCC_APB1ENR / RCC_APB2ENR)
 */
#define SPI1_PCLK_EN()          (RCC->APB2ENR |= (1U << 12))
#define SPI2_PCLK_EN()          (RCC->APB1ENR |= (1U << 14))
#define SPI3_PCLK_EN()          (RCC->APB1ENR |= (1U << 15))
#define SPI4_PCLK_EN()          (RCC->APB2ENR |= (1U << 13))

/*
 * Clock enable macros for USARTx and UARTx peripherals (RCC_APB1ENR / RCC_APB2ENR)
 */
#define USART1_PCLK_EN()        (RCC->APB2ENR |= (1U << 4))
#define USART2_PCLK_EN()        (RCC->APB1ENR |= (1U << 17))
#define USART3_PCLK_EN()        (RCC->APB1ENR |= (1U << 18))
#define UART4_PCLK_EN()         (RCC->APB1ENR |= (1U << 19))
#define UART5_PCLK_EN()         (RCC->APB1ENR |= (1U << 20))
#define USART6_PCLK_EN()        (RCC->APB2ENR |= (1U << 5))
#define UART7_PCLK_EN()         (RCC->APB1ENR |= (1U << 30))
#define UART8_PCLK_EN()         (RCC->APB1ENR |= (1U << 31))

/*
 * Clock enable macro for SYSCFG peripheral (RCC_APB2ENR)
 */
#define SYSCFG_PCLK_EN()        (RCC->APB2ENR |= (1U << 14))


/* ============================================================================
 *                      Peripheral Clock Disable Macros
 * ============================================================================
 */

/*
 * Clock disable macros for GPIOx peripherals (RCC_AHB1ENR)
 */
#define GPIOA_PCLK_DI()         (RCC->AHB1ENR &= ~(1U << 0))
#define GPIOB_PCLK_DI()         (RCC->AHB1ENR &= ~(1U << 1))
#define GPIOC_PCLK_DI()         (RCC->AHB1ENR &= ~(1U << 2))
#define GPIOD_PCLK_DI()         (RCC->AHB1ENR &= ~(1U << 3))
#define GPIOE_PCLK_DI()         (RCC->AHB1ENR &= ~(1U << 4))
#define GPIOF_PCLK_DI()         (RCC->AHB1ENR &= ~(1U << 5))
#define GPIOG_PCLK_DI()         (RCC->AHB1ENR &= ~(1U << 6))
#define GPIOH_PCLK_DI()         (RCC->AHB1ENR &= ~(1U << 7))
#define GPIOI_PCLK_DI()         (RCC->AHB1ENR &= ~(1U << 8))

/*
 * Clock disable macros for I2Cx peripherals (RCC_APB1ENR)
 */
#define I2C1_PCLK_DI()          (RCC->APB1ENR &= ~(1U << 21))
#define I2C2_PCLK_DI()          (RCC->APB1ENR &= ~(1U << 22))
#define I2C3_PCLK_DI()          (RCC->APB1ENR &= ~(1U << 23))

/*
 * Clock disable macros for SPIx peripherals (RCC_APB1ENR / RCC_APB2ENR)
 */
#define SPI1_PCLK_DI()          (RCC->APB2ENR &= ~(1U << 12))
#define SPI2_PCLK_DI()          (RCC->APB1ENR &= ~(1U << 14))
#define SPI3_PCLK_DI()          (RCC->APB1ENR &= ~(1U << 15))
#define SPI4_PCLK_DI()          (RCC->APB2ENR &= ~(1U << 13))

/*
 * Clock disable macros for USARTx and UARTx peripherals (RCC_APB1ENR / RCC_APB2ENR)
 */
#define USART1_PCLK_DI()        (RCC->APB2ENR &= ~(1U << 4))
#define USART2_PCLK_DI()        (RCC->APB1ENR &= ~(1U << 17))
#define USART3_PCLK_DI()        (RCC->APB1ENR &= ~(1U << 18))
#define UART4_PCLK_DI()         (RCC->APB1ENR &= ~(1U << 19))
#define UART5_PCLK_DI()         (RCC->APB1ENR &= ~(1U << 20))
#define USART6_PCLK_DI()        (RCC->APB2ENR &= ~(1U << 5))
#define UART7_PCLK_DI()         (RCC->APB1ENR &= ~(1U << 30))
#define UART8_PCLK_DI()         (RCC->APB1ENR &= ~(1U << 31))

/*
 * Clock disable macro for SYSCFG peripheral (RCC_APB2ENR)
 */
#define SYSCFG_PCLK_DI()        (RCC->APB2ENR &= ~(1U << 14))


/* ============================================================================
 *             SYSCFG Port Mapping, IRQ Numbers & Generic Macros
 * ============================================================================
 */

/*
 * Maps a GPIO port base pointer (GPIOA..GPIOI) to its 4-bit SYSCFG_EXTICR port code (0..8)
 */
#define GPIO_BASEADDR_TO_CODE(x)    (((x) == GPIOA) ? 0U :\
                                     ((x) == GPIOB) ? 1U :\
                                     ((x) == GPIOC) ? 2U :\
                                     ((x) == GPIOD) ? 3U :\
                                     ((x) == GPIOE) ? 4U :\
                                     ((x) == GPIOF) ? 5U :\
                                     ((x) == GPIOG) ? 6U :\
                                     ((x) == GPIOH) ? 7U :\
                                     ((x) == GPIOI) ? 8U : 0U)

/*
 * NVIC IRQ position numbers for STM32F407xx vector table
 */
#define IRQNO_EXTI0       6
#define IRQNO_EXTI1       7
#define IRQNO_EXTI2       8
#define IRQNO_EXTI3       9
#define IRQNO_EXTI4       10
#define IRQNO_EXTI9_5     23
#define IRQNO_EXTI15_10   40

#define IRQNO_SPI1        35
#define IRQNO_SPI2        43
#define IRQNO_SPI3        51

#define IRQNO_I2C1_EV     31
#define IRQNO_I2C1_ER     32
#define IRQNO_I2C2_EV     33
#define IRQNO_I2C2_ER     34
#define IRQNO_I2C3_EV     72
#define IRQNO_I2C3_ER     73

#define IRQNO_USART1      37
#define IRQNO_USART2      38
#define IRQNO_USART3      39
#define IRQNO_UART4       52
#define IRQNO_UART5       53
#define IRQNO_USART6      71


/*
 * Macros for various IRQ priority levels
 */
#define NVIC_IRQ_PRI0     0
#define NVIC_IRQ_PRI1     1
#define NVIC_IRQ_PRI2     2
#define NVIC_IRQ_PRI3     3
#define NVIC_IRQ_PRI4     4
#define NVIC_IRQ_PRI5     5
#define NVIC_IRQ_PRI6     6
#define NVIC_IRQ_PRI7     7
#define NVIC_IRQ_PRI8     8
#define NVIC_IRQ_PRI9     9
#define NVIC_IRQ_PRI10    10
#define NVIC_IRQ_PRI11    11
#define NVIC_IRQ_PRI12    12
#define NVIC_IRQ_PRI13    13
#define NVIC_IRQ_PRI14    14
#define NVIC_IRQ_PRI15    15


/*
 * Generic boolean/state macros
 */
#define ENABLE            1
#define DISABLE           0
#define SET               ENABLE
#define RESET             DISABLE


/* ============================================================================
 *             SPI Register Bit Positions & Driver State/Event Macros
 * ============================================================================
 */

/*
 * Bit position definitions of SPI_CR1 register
 */
#define SPI_CR1_CPHA      0   /* Clock phase */
#define SPI_CR1_CPOL      1   /* Clock polarity */
#define SPI_CR1_MSTR      2   /* Master selection */
#define SPI_CR1_BR        3   /* Baud rate control [5:3] */
#define SPI_CR1_SPE       6   /* SPI enable */
#define SPI_CR1_LSBFIRST  7   /* Frame format (LSB first) */
#define SPI_CR1_SSI       8   /* Internal slave select */
#define SPI_CR1_SSM       9   /* Software slave management */
#define SPI_CR1_RXONLY    10  /* Receive only */
#define SPI_CR1_DFF       11  /* Data frame format (8/16-bit) */
#define SPI_CR1_CRCNEXT   12  /* CRC transfer next */
#define SPI_CR1_CRCEN     13  /* Hardware CRC calculation enable */
#define SPI_CR1_BIDIOE    14  /* Output enable in bidirectional mode */
#define SPI_CR1_BIDIMODE  15  /* Bidirectional data mode enable */

/*
 * Bit position definitions of SPI_CR2 register
 */
#define SPI_CR2_RXDMAEN   0   /* Rx buffer DMA enable */
#define SPI_CR2_TXDMAEN   1   /* Tx buffer DMA enable */
#define SPI_CR2_SSOE      2   /* SS output enable */
/* Bit 3: Reserved */
#define SPI_CR2_FRF       4   /* Frame format (0: Motorola, 1: TI) */
#define SPI_CR2_ERRIE     5   /* Error interrupt enable */
#define SPI_CR2_RXNEIE    6   /* RX buffer not empty interrupt enable */
#define SPI_CR2_TXEIE     7   /* Tx buffer empty interrupt enable */
/* Bits 15:8: Reserved */

/*
 * Bit position definitions of SPI_SR register
 */
#define SPI_SR_RXNE       0   /* Receive buffer not empty */
#define SPI_SR_TXE        1   /* Transmit buffer empty */
#define SPI_SR_CHSIDE     2   /* Channel side (I2S mode) */
#define SPI_SR_UDR        3   /* Underrun flag (I2S mode) */
#define SPI_SR_CRCERR     4   /* CRC error flag */
#define SPI_SR_MODF       5   /* Mode fault */
#define SPI_SR_OVR        6   /* Overrun flag */
#define SPI_SR_BSY        7   /* Busy flag */
#define SPI_SR_FRE        8   /* Frame format error */
/* Bits 15:9: Reserved */

/*
 * Possible SPI Application states
 */
#define SPI_READY           0
#define SPI_BUSY_IN_RX      1
#define SPI_BUSY_IN_TX      2

/*
 * Possible SPI application events
 */
#define SPI_EVENT_TX_CMPLT  1
#define SPI_EVENT_RX_CMPLT  2
#define SPI_EVENT_OVR_ERR   3


/* ============================================================================
 *             I2C Register Bit Position Definitions
 * ============================================================================
 */

/*
 * Bit position definitions of I2C_CR1
 */
#define I2C_CR1_PE          0   /* Peripheral enable */
#define I2C_CR1_SMBUS       1   /* SMBus mode */
#define I2C_CR1_SMBTYPE     3   /* SMBus type */
#define I2C_CR1_ENARP       4   /* ARP enable */
#define I2C_CR1_ENPEC       5   /* PEC enable */
#define I2C_CR1_ENGC        6   /* General call enable */
#define I2C_CR1_NOSTRETCH   7   /* Clock stretching disable (Slave mode) */
#define I2C_CR1_START       8   /* Start generation */
#define I2C_CR1_STOP        9   /* Stop generation */
#define I2C_CR1_ACK         10  /* Acknowledge enable */
#define I2C_CR1_POS         11  /* Acknowledge/PEC Position (for data reception) */
#define I2C_CR1_PEC         12  /* Packet error checking */
#define I2C_CR1_ALERT       13  /* SMBus alert */
#define I2C_CR1_SWRST       15  /* Software reset */

/*
 * Bit position definitions of I2C_CR2
 */
#define I2C_CR2_FREQ        0   /* Peripheral clock frequency [5:0] */
#define I2C_CR2_ITERREN     8   /* Error interrupt enable */
#define I2C_CR2_ITEVFEN     9   /* Event interrupt enable */
#define I2C_CR2_ITBUFEN     10  /* Buffer interrupt enable */

/*
 * Bit position definitions for I2C_SR1
 */
#define I2C_SR1_SB          0   /* Start bit (Master mode) */
#define I2C_SR1_ADDR        1   /* Address sent (master) / matched (slave) */
#define I2C_SR1_BTF         2   /* Byte transfer finished */
#define I2C_SR1_ADD10       3   /* 10-bit header sent (Master mode) */
#define I2C_SR1_STOPF       4   /* Stop detection (Slave mode) */
#define I2C_SR1_RXNE        6   /* Data register not empty (receivers) */
#define I2C_SR1_TXE         7   /* Data register empty (transmitters) */
#define I2C_SR1_BERR        8   /* Bus error */
#define I2C_SR1_ARLO        9   /* Arbitration lost (master mode) */
#define I2C_SR1_AF          10  /* Acknowledge failure */
#define I2C_SR1_OVR         11  /* Overrun/Underrun */
#define I2C_SR1_TIMEOUT     14  /* Timeout or Tlow error */

/*
 * Bit position definitions of I2C_SR2
 */
#define I2C_SR2_MSL         0   /* Master/slave */
#define I2C_SR2_BUSY        1   /* Bus busy */
#define I2C_SR2_TRA         2   /* Transmitter/receiver */
#define I2C_SR2_GENCALL     4   /* General call address (Slave mode) */
#define I2C_SR2_DUALF       7   /* Dual flag (Slave mode) */

/*
 * Bit position definitions of I2C_CCR
 */
#define I2C_CCR_CCR         0   /* Clock control register in Fm/Sm mode [11:0] */
#define I2C_CCR_DUTY        14  /* Fm mode duty cycle */
#define I2C_CCR_FS          15  /* I2C master mode selection (0: Sm, 1: Fm) */


/* ============================================================================
 *             USART Register Bit Position Definitions
 * ============================================================================
 */

/*
 * Bit position definitions for USART_SR
 */
#define USART_SR_CTS        9   /* CTS flag */
#define USART_SR_LBD        8   /* LIN break detection flag */
#define USART_SR_TXE        7   /* Transmit data register empty */
#define USART_SR_TC         6   /* Transmission complete */
#define USART_SR_RXNE       5   /* Read data register not empty */
#define USART_SR_IDLE       4   /* IDLE line detected */
#define USART_SR_ORE        3   /* Overrun error */
#define USART_SR_NE         2   /* Noise detected flag */
#define USART_SR_FE         1   /* Framing error */
#define USART_SR_PE         0   /* Parity error */

/*
 * Bit position definitions for USART_DR
 */
#define USART_DR_DR         0   /* DR[8:0] */

/*
 * Bit position definitions for USART_BRR
 */
#define USART_BRR_DIV_MANTISSA    4
#define USART_BRR_DIV_FRACTION    0

/*
 * Bit position definitions for USART_CR1
 */
#define USART_CR1_OVER8     15  /* Oversampling mode */
#define USART_CR1_UE        13  /* USART enable */
#define USART_CR1_M         12  /* Word length */
#define USART_CR1_WAKE      11  /* Wakeup method */
#define USART_CR1_PCE       10  /* Parity control enable */
#define USART_CR1_PS        9   /* Parity selection */
#define USART_CR1_PEIE      8   /* PE interrupt enable */
#define USART_CR1_TXEIE     7   /* TXE interrupt enable */
#define USART_CR1_TCIE      6   /* Transmission complete interrupt enable */
#define USART_CR1_RXNEIE    5   /* RXNE interrupt enable */
#define USART_CR1_IDLEIE    4   /* IDLE interrupt enable */
#define USART_CR1_TE        3   /* Transmitter enable */
#define USART_CR1_RE        2   /* Receiver enable */
#define USART_CR1_RWU       1   /* Receiver wakeup */
#define USART_CR1_SBK       0   /* Send break */

/*
 * Bit position definitions for USART_CR2
 */
#define USART_CR2_LINEN     14  /* LIN mode enable */
#define USART_CR2_STOP      12  /* STOP[1:0] */
#define USART_CR2_CLKEN     11  /* Clock enable */
#define USART_CR2_CPOL      10  /* Clock polarity */
#define USART_CR2_CPHA      9   /* Clock phase */
#define USART_CR2_LBCL      8   /* Last bit clock pulse */
#define USART_CR2_LBDIE     6   /* LIN break detection interrupt enable */
#define USART_CR2_LBDL      5   /* LIN break detection length */
#define USART_CR2_ADD       0   /* ADD[3:0] */

/*
 * Bit position definitions for USART_CR3
 */
#define USART_CR3_ONEBIT    11  /* One sample bit method enable */
#define USART_CR3_CTSIE     10  /* CTS interrupt enable */
#define USART_CR3_CTSE      9   /* CTS enable */
#define USART_CR3_RTSE      8   /* RTS enable */
#define USART_CR3_DMAT      7   /* DMA enable transmitter */
#define USART_CR3_DMAR      6   /* DMA enable receiver */
#define USART_CR3_SCEN      5   /* Smartcard mode enable */
#define USART_CR3_NACK      4   /* Smartcard NACK enable */
#define USART_CR3_HDSEL     3   /* Half-duplex selection */
#define USART_CR3_IRLP      2   /* IrDA low-power mode */
#define USART_CR3_IREN      1   /* IrDA mode enable */
#define USART_CR3_EIE       0   /* Error interrupt enable */

/*
 * Bit position definitions for USART_GTPR
 */
#define USART_GTPR_GT       8   /* GT[7:0] */
#define USART_GTPR_PSC      0   /* PSC[7:0] */


/* ============================================================================
 *                      Peripheral Driver Header Inclusions
 * ============================================================================
 */
#include "stm32f407xx_gpio_driver.h"
#include "stm32f407xx_spi_driver.h"
#include "stm32f407xx_i2c_driver.h"
#include "stm32f407xx_usart_driver.h"
#include "stm32f407xx_rcc_driver.h"

#endif /* INC_STM32F407XX_H_ */
