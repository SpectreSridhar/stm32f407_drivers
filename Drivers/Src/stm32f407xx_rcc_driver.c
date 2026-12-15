/*
 * @file    stm32f407xx_rcc_driver.c
 * @brief   Reset and Clock Control (RCC) peripheral driver source file for
 *          STM32F407xx MCUs (targeted for the STM32F407G-DISC1 discovery board).
 *          Provides runtime calculation of APB1 (PCLK1) and APB2 (PCLK2)
 *          peripheral bus clock frequencies from RCC_CFGR prescalers.
 *
 *  Created on: Dec 4, 2026
 *      Author: Sridharan. S
 */

#include "stm32f407xx_rcc_driver.h"

/* ============================================================================
 *                       Bus Prescaler Lookup Tables
 * ============================================================================
 */

/* AHB prescaler division factors mapped to RCC_CFGR->HPRE[3:0] values 0b1000..0b1111 */
static const uint16_t AHB_PreScaler[8]  = {2, 4, 8, 16, 64, 128, 256, 512};

/* APB1 (low-speed) prescaler division factors mapped to RCC_CFGR->PPRE1[2:0] values 0b100..0b111 */
static const uint8_t  APB1_PreScaler[4] = {2, 4, 8, 16};

/* APB2 (high-speed) prescaler division factors mapped to RCC_CFGR->PPRE2[2:0] values 0b100..0b111 */
static const uint8_t  APB2_PreScaler[4] = {2, 4, 8, 16};

/* ============================================================================
 *                       Private Helper: PLL Output Frequency
 * ============================================================================
 */

/**
 * @brief   Computes the main PLL output clock frequency (PLLCLK) in Hz
 *          from RCC_PLLCFGR (PLLSRC, PLLM, PLLN, PLLP).
 *
 * @return  uint32_t  Main PLL output clock frequency in Hz.
 */
static uint32_t RCC_GetPLLOutput(void)
{
	uint32_t pllsrc, pllm, plln, pllp, vco_in, vco_out;

	/* Bit 22 of RCC_PLLCFGR selects PLL input source (0: HSI 16 MHz, 1: HSE 8 MHz) */
	pllsrc = (RCC->PLLCFGR >> 22) & 0x1U;
	vco_in = (pllsrc == 0U) ? 16000000U : 8000000U;

	/* PLLM: bits [5:0], PLLN: bits [14:6], PLLP: bits [17:16] -> 2, 4, 6, 8 */
	pllm = RCC->PLLCFGR & 0x3FU;
	plln = (RCC->PLLCFGR >> 6) & 0x1FFU;
	pllp = (((RCC->PLLCFGR >> 16) & 0x3U) + 1U) * 2U;

	if(pllm == 0U || pllp == 0U)
	{
		return 16000000U;
	}

	vco_out = (vco_in / pllm) * plln;
	return (vco_out / pllp);
}

/* ============================================================================
 *                    APB1 & APB2 Peripheral Clock Calculation APIs
 * ============================================================================
 */

/**
 * @brief   Computes the current APB1 peripheral clock frequency (PCLK1) in Hz
 *          by reading the active system clock source (SWS), AHB prescaler
 *          (HPRE), and APB1 prescaler (PPRE1) from RCC_CFGR.
 *
 * @return  uint32_t  APB1 bus clock frequency (PCLK1) in Hz.
 */
uint32_t RCC_GetPCLK1Value(void)
{
	uint32_t pclk1, SystemClk;
	uint16_t ahbp;
	uint8_t clksrc, temp, temp2, apb1p;

	/* Read System Clock Switch Status bits (RCC_CFGR->SWS[3:2]) */
	clksrc = (RCC->CFGR >> 2) & 0x3U;

	if(clksrc == 0U)
	{
		/* HSI oscillator used as system clock (16 MHz internal RC) */
		SystemClk = 16000000U;
	}
	else if(clksrc == 1U)
	{
		/* HSE oscillator used as system clock (8 MHz crystal on STM32F407G-DISC1) */
		SystemClk = 8000000U;
	}
	else if(clksrc == 2U)
	{
		/* PLL used as system clock */
		SystemClk = RCC_GetPLLOutput();
	}
	else
	{
		SystemClk = 16000000U;
	}

	/* Extract AHB prescaler bits (RCC_CFGR->HPRE[7:4]); values < 8 mean SYSCLK not divided */
	temp = (RCC->CFGR >> 4) & 0xFU;
	if(temp < 8U)
	{
		ahbp = 1U;
	}
	else
	{
		ahbp = AHB_PreScaler[temp - 8U];
	}

	/* Extract APB1 low-speed prescaler bits (RCC_CFGR->PPRE1[12:10]); values < 4 mean AHB clock not divided */
	temp2 = (RCC->CFGR >> 10) & 0x7U;
	if(temp2 < 4U)
	{
		apb1p = 1U;
	}
	else
	{
		apb1p = APB1_PreScaler[temp2 - 4U];
	}

	/* PCLK1 = (SYSCLK / AHB_Prescaler) / APB1_Prescaler */
	pclk1 = (SystemClk / ahbp) / apb1p;
	return pclk1;
}

/**
 * @brief   Computes the current APB2 peripheral clock frequency (PCLK2) in Hz
 *          by reading the active system clock source (SWS), AHB prescaler
 *          (HPRE), and APB2 prescaler (PPRE2) from RCC_CFGR.
 *
 * @return  uint32_t  APB2 bus clock frequency (PCLK2) in Hz.
 */
uint32_t RCC_GetPCLK2Value(void)
{
	uint32_t pclk2, SystemClk;
	uint16_t ahbp;
	uint8_t clksrc, temp, apb2p;

	/* Read System Clock Switch Status bits (RCC_CFGR->SWS[3:2]) */
	clksrc = (RCC->CFGR >> 2) & 0x3U;

	if(clksrc == 0U)
	{
		/* HSI oscillator used as system clock (16 MHz internal RC) */
		SystemClk = 16000000U;
	}
	else if(clksrc == 1U)
	{
		/* HSE oscillator used as system clock (8 MHz crystal on STM32F407G-DISC1) */
		SystemClk = 8000000U;
	}
	else if(clksrc == 2U)
	{
		/* PLL used as system clock */
		SystemClk = RCC_GetPLLOutput();
	}
	else
	{
		SystemClk = 16000000U;
	}

	/* Extract AHB prescaler bits (RCC_CFGR->HPRE[7:4]); values < 8 mean SYSCLK not divided */
	temp = (RCC->CFGR >> 4) & 0xFU;
	if(temp < 8U)
	{
		ahbp = 1U;
	}
	else
	{
		ahbp = AHB_PreScaler[temp - 8U];
	}

	/* Extract APB2 high-speed prescaler bits (RCC_CFGR->PPRE2[15:13]); values < 4 mean AHB clock not divided */
	temp = (RCC->CFGR >> 13) & 0x7U;
	if(temp < 4U)
	{
		apb2p = 1U;
	}
	else
	{
		apb2p = APB2_PreScaler[temp - 4U];
	}

	/* PCLK2 = (SYSCLK / AHB_Prescaler) / APB2_Prescaler */
	pclk2 = (SystemClk / ahbp) / apb2p;
	return pclk2;
}
