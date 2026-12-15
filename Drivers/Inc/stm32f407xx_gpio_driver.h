/*
 * @file    stm32f407xx_gpio_driver.h
 * @brief   GPIO peripheral driver header file for STM32F407xx MCUs
 *          (targeted for the STM32F407G-DISC1 discovery board).
 *          Contains pin configuration structures, handle definitions,
 *          configuration macros, and public GPIO API prototypes.
 *
 *  Created on: Sep 29, 2026
 *      Author: Sridharan. S
 */

#ifndef INC_STM32F407XX_GPIO_DRIVER_H_
#define INC_STM32F407XX_GPIO_DRIVER_H_

#include "stm32f407xx.h"

/* ============================================================================
 *                      GPIO Configuration & Handle Structures
 * ============================================================================
 */

/**
 * @brief   Configuration structure for a single GPIO pin.
 */
typedef struct{
	uint8_t GPIO_PinNumber;      /* possible values from @GPIO_PIN_NUMBERS */
	uint8_t GPIO_PinMode;        /* possible values from @GPIO_PIN_MODES */
	uint8_t GPIO_PinPuPdControl; /* possible values from @GPIO_PIN_PULLUP_PULLDOWN */
	uint8_t GPIO_PinOPType;      /* possible values from @GPIO_PIN_OUT_TYPE */
	uint8_t GPIO_PinSpeed;       /* possible values from @GPIO_PIN_SPEED */
	uint8_t GPIO_PinAltFunMode;  /* possible values from @GPIO_PIN_ALTFN when GPIO_PinMode == GPIO_MODE_ALTFN */
}GPIO_PinConfig_t;

/**
 * @brief   Handle structure binding a GPIO port base address with its pin configuration.
 */
typedef struct{
	GPIO_RegDef_t *pGPIOx;             /* holds the base address of gpio port to which the pin belongs */
	GPIO_PinConfig_t GPIO_PinConfig;   /* holds the pin config settings */
}GPIO_Handle_t;

/* ============================================================================
 *                      GPIO Pin Configuration Macros
 * ============================================================================
 */

/*
 * @GPIO_PIN_NUMBERS
 * Possible GPIO pin numbers (0 to 15 per port)
 */
#define GPIO_PIN_NO_0    0
#define GPIO_PIN_NO_1    1
#define GPIO_PIN_NO_2    2
#define GPIO_PIN_NO_3    3
#define GPIO_PIN_NO_4    4
#define GPIO_PIN_NO_5    5
#define GPIO_PIN_NO_6    6
#define GPIO_PIN_NO_7    7
#define GPIO_PIN_NO_8    8
#define GPIO_PIN_NO_9    9
#define GPIO_PIN_NO_10   10
#define GPIO_PIN_NO_11   11
#define GPIO_PIN_NO_12   12
#define GPIO_PIN_NO_13   13
#define GPIO_PIN_NO_14   14
#define GPIO_PIN_NO_15   15

/*
 * @GPIO_PIN_MODES
 * Possible GPIO pin operating and external interrupt (EXTI) trigger modes
 */
#define GPIO_MODE_IN         0  /* Input mode (reset state) */
#define GPIO_MODE_OUT        1  /* General-purpose output mode */
#define GPIO_MODE_ALTFN      2  /* Alternate function mode */
#define GPIO_MODE_ANALOG     3  /* Analog mode */
#define GPIO_MODE_IT_FT      4  /* External interrupt: Falling-edge trigger */
#define GPIO_MODE_IT_RT      5  /* External interrupt: Rising-edge trigger */
#define GPIO_MODE_IT_FRT     6  /* External interrupt: Rising & falling-edge trigger */

/*
 * @GPIO_PIN_OUT_TYPE
 * Possible GPIO pin output driver types
 */
#define GPIO_OTYPE_PP        0  /* Output push-pull (reset state) */
#define GPIO_OTYPE_OD        1  /* Output open-drain */

/*
 * @GPIO_PIN_SPEED
 * Possible GPIO pin output slew-rate / speed settings
 */
#define GPIO_SPEED_LOW          0  /* Low speed */
#define GPIO_SPEED_MEDIUM       1  /* Medium speed */
#define GPIO_SPEED_HIGH         2  /* Fast / High speed */
#define GPIO_SPEED_VERY_HIGH    3  /* Very high speed */

/*
 * @GPIO_PIN_PULLUP_PULLDOWN
 * Possible GPIO internal pull-up / pull-down resistor configurations
 */
#define GPIO_NO_PUPD     0  /* No pull-up, no pull-down */
#define GPIO_PU          1  /* Internal pull-up enabled */
#define GPIO_PD          2  /* Internal pull-down enabled */

/*
 * @GPIO_PIN_ALTFN
 * Possible GPIO alternate function selections (AF0 to AF15)
 */
#define GPIO_PIN_ALTFN_0     0
#define GPIO_PIN_ALTFN_1     1
#define GPIO_PIN_ALTFN_2     2
#define GPIO_PIN_ALTFN_3     3
#define GPIO_PIN_ALTFN_4     4
#define GPIO_PIN_ALTFN_5     5
#define GPIO_PIN_ALTFN_6     6
#define GPIO_PIN_ALTFN_7     7
#define GPIO_PIN_ALTFN_8     8
#define GPIO_PIN_ALTFN_9     9
#define GPIO_PIN_ALTFN_10    10
#define GPIO_PIN_ALTFN_11    11
#define GPIO_PIN_ALTFN_12    12
#define GPIO_PIN_ALTFN_13    13
#define GPIO_PIN_ALTFN_14    14
#define GPIO_PIN_ALTFN_15    15


/****************************************************************************************************************
 *                                               APIs supported by this driver
 *                     for more information about the APIs check function definitions
 ****************************************************************************************************************
 */

/*
 * Peripheral clock setup
 */
void GPIO_PeriClockControl(GPIO_RegDef_t *pGPIOx, uint8_t EnorDi);

/*
 * Init and De-init
 */
void GPIO_Init(GPIO_Handle_t *pGPIOHandle);
void GPIO_DeInit(GPIO_RegDef_t *pGPIOx);

/*
 * Data read and write
 */
uint8_t GPIO_ReadFromInputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber);
uint16_t GPIO_ReadFromInputPort(GPIO_RegDef_t *pGPIOx);
void GPIO_WriteToOutputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber, uint8_t value);
void GPIO_WriteToOutputPort(GPIO_RegDef_t *pGPIOx, uint16_t value);
void GPIO_ToggleOutputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber);

/*
 * IRQ configuration and ISR handling
 */
void GPIO_IRQConfig(uint8_t IRQNumber, uint8_t EnorDi);
void GPIO_IT_PriorityConfig(uint8_t IRQNumber, uint32_t IRQPriority);
void GPIO_IRQHandling(uint8_t PinNumber);

#endif /* INC_STM32F407XX_GPIO_DRIVER_H_ */
