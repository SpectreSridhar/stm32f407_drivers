/*
 * @file    stm32f407xx_rcc_driver.h
 * @brief   Reset and Clock Control (RCC) peripheral driver header file for
 *          STM32F407xx MCUs (targeted for the STM32F407G-DISC1 discovery board).
 *          Declares public API prototypes for querying APB1 and APB2 bus
 *          clock frequencies.
 *
 *  Created on: Dec 4, 2026
 *      Author: Sridharan. S
 */

#ifndef INC_STM32F407XX_RCC_DRIVER_H_
#define INC_STM32F407XX_RCC_DRIVER_H_

#include "stm32f407xx.h"

/* ============================================================================
 *                 APB1 & APB2 Bus Clock Frequency Query APIs
 * ============================================================================
 */

/**
 * @brief   Returns the current APB1 peripheral clock frequency (PCLK1) in Hz.
 *          Used by APB1 peripherals (e.g., I2C1-3, SPI2-3, USART2-3, UART4-5)
 *          for timing and baud rate calculations.
 *
 * @return  uint32_t  APB1 bus clock frequency (PCLK1) in Hz.
 */
uint32_t RCC_GetPCLK1Value(void);

/**
 * @brief   Returns the current APB2 peripheral clock frequency (PCLK2) in Hz.
 *          Used by APB2 peripherals (e.g., SPI1, USART1, USART6) for timing
 *          and baud rate calculations.
 *
 * @return  uint32_t  APB2 bus clock frequency (PCLK2) in Hz.
 */
uint32_t RCC_GetPCLK2Value(void);

#endif /* INC_STM32F407XX_RCC_DRIVER_H_ */
