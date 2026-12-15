/*
 * stm32f407xx.h
 *
 *  Created on: Sep 29, 2026
 *      Author: Sridharan. S
 */

#ifndef INC_STM32F407XX_H_
#define INC_STM32F407XX_H_

#include <stddef.h>
#include <stdint.h>

/*****************************************************************ARM M4 processor specific registers*********************************************
 *
 */

// Interrupt set enable reister for IRQ 0- 81
#define NVIC_ISER0_BASE_ADDR       ((volatile uint32_t*) 0xE000E100U)
#define NVIC_ISER1_BASE_ADDR       ((volatile uint32_t*) 0xE000E104U)
#define NVIC_ISER2_BASE_ADDR       ((volatile uint32_t*) 0xE000E108U)
#define NVIC_ISER3_BASE_ADDR       ((volatile uint32_t*) 0xE000E10cU)

// Interrupt clear enable reister for IRQ 0- 81
#define NVIC_ICER0_BASE_ADDR       ((volatile uint32_t*) 0XE000E180U)
#define NVIC_ICER1_BASE_ADDR       ((volatile uint32_t*) 0XE000E184U)
#define NVIC_ICER2_BASE_ADDR       ((volatile uint32_t*) 0XE000E188U)
#define NVIC_ICER3_BASE_ADDR       ((volatile uint32_t*) 0XE000E18cU)

//Interrupt priority set register
#define NVIC_PR_BASE_ADDR          ((volatile uint32_t*) 0xE000E400U)


#define NO_OF_PR_IMPLEMENTED       4

/*
 *  Base addresses of memory elements like Flash, SRAM, ROM
 */
#define FLASH_BASE_ADDR               0X08000000U
#define SRAM1_BASE_ADDR               0X20000000U
#define SRAM2_BASE_ADDR               0X2001C000U
#define SRAM                          SRAM1_BASE_ADDR
#define ROM_BASE_ADDR                 0x1FFF0000U


/*
 *  Base addresses of Peripheral bus addresses
 */
#define PERIPH_BASE_ADDR              0x40000000U
#define APB1PERIPH_BASE_ADDR          PERIPH_BASE_ADDR
#define APB2PERIPH_BASE_ADDR          0x40010000U
#define AHB1PERIPH_BASE_ADDR          0x40020000U
#define AHB2PERIPH_BASE_ADDR          0x50000000U


/*
 * Base aaddresses of all peripheral hanging on AHB1 bus
 */

#define GPIOA_BASE_ADDR              (AHB1PERIPH_BASE_ADDR + 0x0000)
#define GPIOB_BASE_ADDR              (AHB1PERIPH_BASE_ADDR + 0x0400)
#define GPIOC_BASE_ADDR              (AHB1PERIPH_BASE_ADDR + 0x0800)
#define GPIOD_BASE_ADDR              (AHB1PERIPH_BASE_ADDR + 0x0C00)
#define GPIOE_BASE_ADDR              (AHB1PERIPH_BASE_ADDR + 0x1000)
#define GPIOF_BASE_ADDR              (AHB1PERIPH_BASE_ADDR + 0x1400)
#define GPIOG_BASE_ADDR              (AHB1PERIPH_BASE_ADDR + 0x1800)
#define GPIOH_BASE_ADDR              (AHB1PERIPH_BASE_ADDR + 0x1C00)
#define GPIOI_BASE_ADDR              (AHB1PERIPH_BASE_ADDR + 0x2000)
#define GPIOJ_BASE_ADDR              (AHB1PERIPH_BASE_ADDR + 0x2400)
#define GPIOK_BASE_ADDR              (AHB1PERIPH_BASE_ADDR + 0x2800)
#define RCC_BASE_ADD                 (AHB1PERIPH_BASE_ADDR + 0x3800)


/*
 * Base aaddresses of all peripheral hanging on APB1 bus
 */

#define I2C1_BASE_ADDR              (APB1PERIPH_BASE_ADDR + 0x5400)
#define I2C2_BASE_ADDR              (APB1PERIPH_BASE_ADDR + 0x5800)
#define I2C3_BASE_ADDR              (APB1PERIPH_BASE_ADDR + 0x5C00)

#define SPI2_BASE_ADDR              (APB1PERIPH_BASE_ADDR + 0x3800)
#define SPI3_BASE_ADDR              (APB1PERIPH_BASE_ADDR + 0x3C00)

#define USART2_BASE_ADDR            (APB1PERIPH_BASE_ADDR + 0x4400)
#define USART3_BASE_ADDR            (APB1PERIPH_BASE_ADDR + 0x4800)
#define UART4_BASE_ADDR             (APB1PERIPH_BASE_ADDR + 0x4C00)
#define UART5_BASE_ADDR             (APB1PERIPH_BASE_ADDR + 0x5000)
#define UART7_BASE_ADDR             (APB1PERIPH_BASE_ADDR + 0x7800)
#define UART8_BASE_ADDR             (APB1PERIPH_BASE_ADDR + 0x7C00)

/*
 * Base aaddresses of all peripheral hanging on APB2 bus
 */

#define EXTI_BASE_ADDR              (APB2PERIPH_BASE_ADDR + 0x3C00)
#define SPI1_BASE_ADDR              (APB2PERIPH_BASE_ADDR + 0x3000)
#define SPI4_BASE_ADDR              (APB2PERIPH_BASE_ADDR + 0x3400)
#define SYSCFG_BASE_ADDR            (APB2PERIPH_BASE_ADDR + 0x3800)
#define USART1_BASE_ADDR            (APB2PERIPH_BASE_ADDR + 0x1000)
#define USART6_BASE_ADDR            (APB2PERIPH_BASE_ADDR + 0x1400)


/***********************************generic peripheral register definition structures*****************************/
/*
 * Note: Registers of a peripheral are specific to MCU
 * Please check your device RM
 */

typedef struct{
	volatile uint32_t MODER; /* the registers get updated for every ahb1 clock cycle, hence we use volatile*/
	volatile uint32_t OTYPER;
	volatile uint32_t OSPEEDR;
	volatile uint32_t PUPDR;
	volatile uint32_t IDR;
	volatile uint32_t ODR;
	volatile uint32_t BSRR;
	volatile uint32_t LCKR;
	volatile uint32_t AFR[2];    /* AFR[0]-> AFRL and AFR[1]-> AFRH */
}GPIO_RegDef_t;



/***********************************RCC register definition structures*****************************/
/*
 * Note: Registers of a peripheral are specific to MCU
 * Please check your device RM
 */
typedef struct{
	volatile uint32_t CR;
	volatile uint32_t PLLCFGR;
	volatile uint32_t CFGR;
	volatile uint32_t CIR;
	volatile uint32_t AHB1RSTR;
	volatile uint32_t AHB2RSTR;
	volatile uint32_t AHB3RSTR;
	uint32_t RESERVED0;
	volatile uint32_t APB1RSTR;
	volatile uint32_t APB2RSTR;
	uint32_t RESERVED1[2];
	volatile uint32_t AHB1ENR;
	volatile uint32_t AHB2ENR;
	volatile uint32_t AHB3ENR;
	uint32_t RESERVED2;
	volatile uint32_t APB1ENR;
	volatile uint32_t APB2ENR;
	uint32_t RESERVED3[2];
	volatile uint32_t AHB1LPENR;
	volatile uint32_t AHB2LPENR;
	volatile uint32_t AHB3LPENR;
	uint32_t RESERVED4;
	volatile uint32_t APB1LPENR;
	volatile uint32_t APB2LPENR;
	uint32_t RESERVED5[2];
	volatile uint32_t BDCR;
	volatile uint32_t CSR;
	uint32_t RESERVED6[2];
	volatile uint32_t SSCGR;
	volatile uint32_t PLLI2SCFGR;
	volatile uint32_t PLLSAICFGR;
	volatile uint32_t DCKCFGR;
}RCC_RegDef_t;



/***********************************EXTI register definition structures*****************************/
/*
 * Note: Registers of a peripheral are specific to MCU
 * Please check your device RM
 */

typedef struct{
	volatile uint32_t IMR;
	volatile uint32_t EMR;
	volatile uint32_t RTSR;
	volatile uint32_t FTSR;
	volatile uint32_t SWIER;
	volatile uint32_t PR;
}EXTI_RegDef_t;


/***********************************SYSCNF register definition structures*****************************/
/*
 * Note: Registers of a peripheral are specific to MCU
 * Please check your device RM
 */

typedef struct{
	volatile uint32_t MEMRMP;
	volatile uint32_t PMC;
	volatile uint32_t EXTICR[4];
	uint32_t RESERVED1[2];
	volatile uint32_t CMPCR;
}SYSCFG_RegDef_t;


/***********************************SPI register definition structures*****************************/
/*
 * Note: Registers of a peripheral are specific to MCU
 * Please check your device RM
 */

typedef struct{
	volatile uint32_t CR[2];
	volatile uint32_t SR;
	volatile uint32_t DR;
	volatile uint32_t CRCPR;
	volatile uint32_t RXCRCPR;
	volatile uint32_t TXCRCPR;
	volatile uint32_t I2SCFGR;
	volatile uint32_t I2SPR;
}SPI_RegDef_t;



/***********************************I2C register definition structures*****************************/
/*
 * Note: Registers of a peripheral are specific to MCU
 * Please check your device RM
 */

typedef struct{
	volatile uint32_t CR1;
	volatile uint32_t CR2;
	volatile uint32_t OAR1;
	volatile uint32_t OA2;
	volatile uint32_t DR;
	volatile uint32_t SR1;
	volatile uint32_t SR2;
	volatile uint32_t CCR;
	volatile uint32_t TRISE;
	volatile uint32_t FLTR;

}I2C_RegDef_t;

/***********************************USART register definition structures*****************************/
/*
 * Note: Registers of a peripheral are specific to MCU
 * Please check your device RM
 */

typedef struct{
	volatile uint32_t SR;
	volatile uint32_t DR;
	volatile uint32_t BRR;
	volatile uint32_t CR1;
	volatile uint32_t CR2;
	volatile uint32_t CR3;
	volatile uint32_t GTPR;

}USART_RegDef_t;






/*
 * peripheral definitions typecasted to xxxRegDef_t
 */

#define GPIOA ((GPIO_RegDef_t*)GPIOA_BASE_ADDR)
#define GPIOB ((GPIO_RegDef_t*)GPIOB_BASE_ADDR)
#define GPIOC ((GPIO_RegDef_t*)GPIOC_BASE_ADDR)
#define GPIOD ((GPIO_RegDef_t*)GPIOD_BASE_ADDR)
#define GPIOE ((GPIO_RegDef_t*)GPIOE_BASE_ADDR)
#define GPIOF ((GPIO_RegDef_t*)GPIOF_BASE_ADDR)
#define GPIOG ((GPIO_RegDef_t*)GPIOG_BASE_ADDR)
#define GPIOH ((GPIO_RegDef_t*)GPIOH_BASE_ADDR)
#define GPIOI ((GPIO_RegDef_t*)GPIOI_BASE_ADDR)

#define RCC     ((RCC_RegDef_t*)RCC_BASE_ADD)
#define EXTI    ((EXTI_RegDef_t*)EXTI_BASE_ADDR)
#define SYSCFG  ((SYSCFG_RegDef_t*)SYSCFG_BASE_ADDR)

#define SPI1    ((SPI_RegDef_t *)SPI1_BASE_ADDR)
#define SPI2    ((SPI_RegDef_t *)SPI2_BASE_ADDR)
#define SPI3    ((SPI_RegDef_t *)SPI3_BASE_ADDR)

#define I2C1    ((I2C_RegDef_t *)I2C1_BASE_ADDR)
#define I2C2    ((I2C_RegDef_t *)I2C2_BASE_ADDR)
#define I2C3    ((I2C_RegDef_t *)I2C3_BASE_ADDR)

#define USART1   ((USART_RegDef_t *)USART1_BASE_ADDR)
#define USART2   ((USART_RegDef_t *)USART2_BASE_ADDR)
#define USART3   ((USART_RegDef_t *)USART3_BASE_ADDR)
#define UART4    ((USART_RegDef_t *)UART4_BASE_ADDR)
#define UART5    ((USART_RegDef_t *)UART5_BASE_ADDR)
#define USART6   ((USART_RegDef_t *)USART6_BASE_ADDR)




/*
 * Clock enable macros for GPIOx peripherals
 */

#define GPIOA_PCLK_EN()     (RCC->AHB1ENR|=(1<<0))
#define GPIOB_PCLK_EN()     (RCC->AHB1ENR|=(1<<1))
#define GPIOC_PCLK_EN()     (RCC->AHB1ENR|=(1<<2))
#define GPIOD_PCLK_EN()     (RCC->AHB1ENR|=(1<<3))
#define GPIOE_PCLK_EN()     (RCC->AHB1ENR|=(1<<4))
#define GPIOF_PCLK_EN()     (RCC->AHB1ENR|=(1<<5))
#define GPIOG_PCLK_EN()     (RCC->AHB1ENR|=(1<<6))
#define GPIOH_PCLK_EN()     (RCC->AHB1ENR|=(1<<7))
#define GPIOI_PCLK_EN()     (RCC->AHB1ENR|=(1<<8))


/*
 * Clock eneble macros for I2Cx peripherals
 */
#define I2C1_PCLK_EN()        (RCC->APB1ENR|=(1<<21))
#define I2C2_PCLK_EN()        (RCC->APB1ENR|=(1<<22))
#define I2C3_PCLK_EN()        (RCC->APB1ENR|=(1<<23))


/*
 * Clock eneble macros for SPIx peripherals
 */

#define SPI1_PCLK_EN()        (RCC->APB2ENR|=(1<<12))
#define SPI2_PCLK_EN()        (RCC->APB1ENR|=(1<<14))
#define SPI3_PCLK_EN()        (RCC->APB1ENR|=(1<<15))
#define SPI4_PCLK_EN()        (RCC->APB2ENR|=(1<<13))


/*
 * Clock eneble macros for USARTx  and UARTx peripherals
 */


#define USART1_PCLK_EN()        (RCC->APB2ENR |= (1 << 4))
#define USART2_PCLK_EN()        (RCC->APB1ENR |= (1 << 17))
#define USART3_PCLK_EN()        (RCC->APB1ENR |= (1 << 18))
#define UART4_PCLK_EN()         (RCC->APB1ENR |= (1 << 19))
#define UART5_PCLK_EN()         (RCC->APB1ENR |= (1 << 20))
#define USART6_PCLK_EN()        (RCC->APB2ENR |= (1 << 5))
#define UART7_PCLK_EN()         (RCC->APB1ENR |= (1 << 30))
#define UART8_PCLK_EN()         (RCC->APB1ENR |= (1 << 31))


/*
 * Clock Enable Macros for SYSCFG peripheral
 */

#define SYSCFG_PCLK_EN()        (RCC->APB2ENR |= (1 << 14))

/*
 * Clock Disable Macros for GPIOx peripherals
 */

#define GPIOA_PCLK_DI()     (RCC->AHB1ENR &= ~(1 << 0))
#define GPIOB_PCLK_DI()     (RCC->AHB1ENR &= ~(1 << 1))
#define GPIOC_PCLK_DI()     (RCC->AHB1ENR &= ~(1 << 2))
#define GPIOD_PCLK_DI()     (RCC->AHB1ENR &= ~(1 << 3))
#define GPIOE_PCLK_DI()     (RCC->AHB1ENR &= ~(1 << 4))
#define GPIOF_PCLK_DI()     (RCC->AHB1ENR &= ~(1 << 5))
#define GPIOG_PCLK_DI()     (RCC->AHB1ENR &= ~(1 << 6))
#define GPIOH_PCLK_DI()     (RCC->AHB1ENR &= ~(1 << 7))
#define GPIOI_PCLK_DI()     (RCC->AHB1ENR &= ~(1 << 8))


/*
 * Clock Disable Macros for I2Cx peripherals
 */

#define I2C1_PCLK_DI()      (RCC->APB1ENR &= ~(1 << 21))
#define I2C2_PCLK_DI()      (RCC->APB1ENR &= ~(1 << 22))
#define I2C3_PCLK_DI()      (RCC->APB1ENR &= ~(1 << 23))



/*
 * Clock Disable Macros for SPIx peripherals
 */

#define SPI1_PCLK_DI()      (RCC->APB2ENR &= ~(1 << 12))
#define SPI2_PCLK_DI()      (RCC->APB1ENR &= ~(1 << 14))
#define SPI3_PCLK_DI()      (RCC->APB1ENR &= ~(1 << 15))

/*
 * Clock Disable Macros for USARTx peripherals
 */

#define USART1_PCLK_DI()    (RCC->APB2ENR &= ~(1 << 4))
#define USART2_PCLK_DI()    (RCC->APB1ENR &= ~(1 << 17))
#define USART3_PCLK_DI()    (RCC->APB1ENR &= ~(1 << 18))
#define UART4_PCLK_DI()    (RCC->APB1ENR &= ~(1 << 19))
#define UART5_PCLK_DI()    (RCC->APB1ENR &= ~(1 << 20))
#define USART6_PCLK_DI()    (RCC->APB2ENR &= ~(1 << 5))
#define UART7_PCLK_DI()     (RCC->APB1ENR &= ~(1 << 30))
#define UART8_PCLK_DI()     (RCC->APB1ENR &= ~(1 << 31))

/*
 * Clock Disable Macro for SYSCFG peripheral
 */

#define SYSCFG_PCLK_DI()    (RCC->APB2ENR &= ~(1 << 14))


/*
 * GPIO port to code
 */
#define GPIO_BASEADDR_TO_CODE(x)    ((x==GPIOA)? 0:\
		                             (x==GPIOB)? 1:\
		                             (x==GPIOC)? 2:\
		                             (x==GPIOD)? 3:\
		                             (x==GPIOE)? 4:\
		                             (x==GPIOF)? 5:\
		                             (x==GPIOG)? 6:\
		                             (x==GPIOH)? 7:\
		                             (x==GPIOI)? 8:0)

/*
 * IRQ macros definitions
 */

#define IRQNO_EXTI0       6
#define IRQNO_EXTI1       7
#define IRQNO_EXTI2       8
#define IRQNO_EXTI3       9
#define IRQNO_EXTI4       10
#define IRQNO_EXTI5_9     23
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



/*
 * some generic macros
 */

#define ENABLE 1
#define DISABLE 0
#define SET ENABLE
#define RESET DISABLE





/*
 * Bit position definitions of SPI peripheral
 */
//CR1 register

#define SPI_CR1_CPHA      0
#define SPI_CR1_CPOL      1
#define SPI_CR1_MSTR      2
#define SPI_CR1_BR        3
#define SPI_CR1_SPE       6
#define SPI_CR1_LSBFIRST  7
#define SPI_CR1_SSI       8
#define SPI_CR1_SSM       9
#define SPI_CR1_RXONLY    10
#define SPI_CR1_DFF       11
#define SPI_CR1_CRCNEXT   12
#define SPI_CR1_CRCEN     13
#define SPI_CR1_BIDIOE    14
#define SPI_CR1_BIDIMODE  15


/*
 * Bit position definitions of SPI_CR2 register
 */

#define SPI_CR2_RXDMAEN    0
#define SPI_CR2_TXDMAEN    1
#define SPI_CR2_SSOE       2
// Bit 3: Reserved
#define SPI_CR2_FRF        4
#define SPI_CR2_ERRIE      5
#define SPI_CR2_RXNEIE     6
#define SPI_CR2_TXEIE      7
// Bits 15:8: Reserved



/*
 * Bit position definitions of SPI_SR register
 */

#define SPI_SR_RXNE        0
#define SPI_SR_TXE         1
#define SPI_SR_CHSIDE      2
#define SPI_SR_UDR         3
#define SPI_SR_CRCERR      4
#define SPI_SR_MODF        5
#define SPI_SR_OVR         6
#define SPI_SR_BSY         7
#define SPI_SR_FRE         8
// Bits 15:9: Reserved



/*
 *  Possible Spi Application states
 */
#define SPI_READY           0
#define SPI_BUSY_IN_RX      1
#define SPI_BUSY_IN_TX      2


/*
 * Possible SPI application events
 */
#define SPI_EVENT_TX_CMPLT    1
#define SPI_EVENT_RX_CMPLT    2
#define SPI_EVENT_OVR_ERR     3

/*
 * Bit position definitions of I2C CR1
 */
#define I2C_CR1_PE           0
#define I2C_CR1_SMBUS        1
#define I2C_CR2_SMBTYPE      3
#define I2C_CR1_ENARP            4
#define I2C_CR1_ENPEC            5
#define I2C_CR1_ENGC             6
#define I2C_CR1_NOSTRETCH        7
#define I2C_CR1_START            8
#define I2C_CR1_STOP             9
#define I2C_CR1_ACK              10
#define I2C_CR1_POS              11
#define I2C_CR1_PEC              12
#define I2C_CR1_ALERT            13
#define I2C_CR1_SWRST            15

/*
 * Bit position definitions of I2C CR2
 */
#define I2C_CR2_FREQ             0
#define I2C_CR2_ITERREN          8
#define I2C_CR2_ITEVFEN          9
#define I2C_CR2_ITBUFEN          10


/*
 * bit position definitions for I2C Sr1
 */
#define I2C_SR1_SB              0
#define I2C_SR1_ADDR            1
#define I2C_SR1_BTF             2
#define I2C_SR1_ADD10           3
#define I2C_SR1_STOPF           4
#define I2C_SR1_RXNE            6
#define I2C_SR1_TXE             7
#define I2C_SR1_BERR            8
#define I2C_SR1_ARLO            9
#define I2C_SR1_AF              10
#define I2C_SR1_OVR             11
#define I2C_SR1_TIMEOUT         14

/*
 * Bit position definitions I2C_SR2
 */
#define I2C_SR2_MSL       0
#define I2C_SR2_BUSY      1
#define I2C_SR2_TRA       2
#define I2C_SR2_GENCALL  4
#define I2C_SR2_DUALF     7

/*
 * Bit position definitions I2C_CCR
 */
#define I2C_CCR_CCR       0
#define I2C_CCR_DUTY      14
#define I2C_CCR_FS        15


/*
 * Bit position defitions for USART_SR
 */

#define USART_SR_CTS       9
#define USART_SR_LBD       8
#define USART_SR_TXE       7
#define USART_SR_TC        6
#define USART_SR_RXNE      5
#define USART_SR_IDLE      4
#define USART_SR_ORE       3
#define USART_SR_NE        2
#define USART_SR_FE        1
#define USART_SR_PE        0



/*
 * Bit position defitions for USART_DR
 */
#define USART_DR_DR        0       // DR[8:0]



/*
 * Bit position defitions for USART_BRR
 */
#define USART_BRR_DIV_MANTISSA    4
#define USART_BRR_DIV_FRACTION    0

/*
 * Bit position defitions for USART_CR1
 */
#define USART_CR1_OVER8    15
#define USART_CR1_UE       13
#define USART_CR1_M        12
#define USART_CR1_WAKE     11
#define USART_CR1_PCE      10
#define USART_CR1_PS       9
#define USART_CR1_PEIE     8
#define USART_CR1_TXEIE    7
#define USART_CR1_TCIE     6
#define USART_CR1_RXNEIE   5
#define USART_CR1_IDLEIE   4
#define USART_CR1_TE       3
#define USART_CR1_RE       2
#define USART_CR1_RWU      1
#define USART_CR1_SBK      0


/*
 * Bit position defitions for USART_CR2
 */
#define USART_CR2_LINEN    14
#define USART_CR2_STOP     12      // STOP[1:0]
#define USART_CR2_CLKEN    11
#define USART_CR2_CPOL     10
#define USART_CR2_CPHA     9
#define USART_CR2_LBCL     8
#define USART_CR2_LBDIE    6
#define USART_CR2_LBDL     5
#define USART_CR2_ADD      0       // ADD[3:0]

/*
 * Bit position defitions for USART_CR3
 */
#define USART_CR3_ONEBIT   11
#define USART_CR3_CTSIE    10
#define USART_CR3_CTSE     9
#define USART_CR3_RTSE     8
#define USART_CR3_DMAT     7
#define USART_CR3_DMAR     6
#define USART_CR3_SCEN     5
#define USART_CR3_NACK     4
#define USART_CR3_HDSEL    3
#define USART_CR3_IRLP     2
#define USART_CR3_IREN     1
#define USART_CR3_EIE      0

/*
 * Bit position defitions for USART_GTPR
 */
#define USART_GTPR_GT      8       // GT[7:0]
#define USART_GTPR_PSC     0       // PSC[7:0]






#include "stm32f407xx_gpio_driver.h"
#include "stm32f407xx_spi_driver.h"
#include "stm32f407xx_i2c_driver.h"
#include "stm32f407xx_usart_driver.h"
#include "stm32f407xx_rcc_driver.h"
#endif /* INC_STM32F407XX_H_ */
