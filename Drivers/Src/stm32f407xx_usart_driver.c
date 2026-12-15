/*
 * @file    stm32f407xx_usart_driver.c
 * @brief   USART/UART peripheral driver source file for STM32F407xx MCUs
 *          (targeted for the STM32F407G-DISC1 discovery board).
 *          Supports USART1-3, UART4-5, and USART6 with blocking (polling) and
 *          interrupt-driven TX/RX transfers, baud rate generation, hardware
 *          flow control, and status/error interrupt handling.
 *
 *  Created on: Dec 2, 2026
 *      Author: Sridharan. S
 */

#include "stm32f407xx_usart_driver.h"
#include "stm32f407xx_rcc_driver.h"

/* ============================================================================
 *                      Peripheral Clock & Reset Control
 * ============================================================================
 */

/**
 * @brief   Enables or disables the APB1/APB2 peripheral clock for the given
 *          USART/UART instance (USART1 and USART6 on APB2; USART2, USART3,
 *          UART4, and UART5 on APB1).
 *
 * @param   pUSARTx  Base address of the USART/UART peripheral.
 * @param   EnorDi   Clock state: ENABLE (1) or DISABLE (0).
 *
 * @return  None
 */
void USART_PeriClockControl(USART_RegDef_t *pUSARTx, uint8_t EnorDi)
{
	if(EnorDi == ENABLE)
	{
		if(pUSARTx == USART1)
		{
			USART1_PCLK_EN();
		}
		else if(pUSARTx == USART2)
		{
			USART2_PCLK_EN();
		}
		else if(pUSARTx == USART3)
		{
			USART3_PCLK_EN();
		}
		else if(pUSARTx == UART4)
		{
			UART4_PCLK_EN();
		}
		else if(pUSARTx == UART5)
		{
			UART5_PCLK_EN();
		}
		else if(pUSARTx == USART6)
		{
			USART6_PCLK_EN();
		}
	}
	else
	{
		if(pUSARTx == USART1)
		{
			USART1_PCLK_DI();
		}
		else if(pUSARTx == USART2)
		{
			USART2_PCLK_DI();
		}
		else if(pUSARTx == USART3)
		{
			USART3_PCLK_DI();
		}
		else if(pUSARTx == UART4)
		{
			UART4_PCLK_DI();
		}
		else if(pUSARTx == UART5)
		{
			UART5_PCLK_DI();
		}
		else if(pUSARTx == USART6)
		{
			USART6_PCLK_DI();
		}
	}
}

/**
 * @brief   Resets all registers of the specified USART/UART peripheral to
 *          their default reset values by pulsing the corresponding bit in
 *          RCC_APB2RSTR (USART1/6) or RCC_APB1RSTR (USART2/3, UART4/5).
 *
 * @param   pUSARTx  Base address of the USART/UART peripheral.
 *
 * @return  None
 */
void USART_DeInit(USART_RegDef_t *pUSARTx)
{
	if(pUSARTx == USART1)
	{
		RCC->APB2RSTR |= (1U << 4);
		RCC->APB2RSTR &= ~(1U << 4);
	}
	else if(pUSARTx == USART2)
	{
		RCC->APB1RSTR |= (1U << 17);
		RCC->APB1RSTR &= ~(1U << 17);
	}
	else if(pUSARTx == USART3)
	{
		RCC->APB1RSTR |= (1U << 18);
		RCC->APB1RSTR &= ~(1U << 18);
	}
	else if(pUSARTx == UART4)
	{
		RCC->APB1RSTR |= (1U << 19);
		RCC->APB1RSTR &= ~(1U << 19);
	}
	else if(pUSARTx == UART5)
	{
		RCC->APB1RSTR |= (1U << 20);
		RCC->APB1RSTR &= ~(1U << 20);
	}
	else if(pUSARTx == USART6)
	{
		RCC->APB2RSTR |= (1U << 5);
		RCC->APB2RSTR &= ~(1U << 5);
	}
}

/* ============================================================================
 *                      NVIC Interrupt Configuration APIs
 * ============================================================================
 */

/**
 * @brief   Enables or disables a given IRQ number in the ARM Cortex-M4
 *          Nested Vectored Interrupt Controller (NVIC ISERx / ICERx).
 *
 * @param   IRQNumber  IRQ position number (0 to 95 supported).
 * @param   EnorDi     Interrupt state: ENABLE (1) or DISABLE (0).
 *
 * @return  None
 */
void USART_IRQInterruptConfig(uint8_t IRQNumber, uint8_t EnorDi)
{
	if(EnorDi == ENABLE)
	{
		if(IRQNumber < 32)
		{
			*(NVIC_ISER0_BASE_ADDR) |= (1U << IRQNumber);
		}
		else if(IRQNumber >= 32 && IRQNumber < 64)
		{
			*(NVIC_ISER1_BASE_ADDR) |= (1U << (IRQNumber % 32));
		}
		else if(IRQNumber >= 64 && IRQNumber < 96)
		{
			*(NVIC_ISER2_BASE_ADDR) |= (1U << (IRQNumber % 32));
		}
	}
	else
	{
		if(IRQNumber < 32)
		{
			*(NVIC_ICER0_BASE_ADDR) |= (1U << IRQNumber);
		}
		else if(IRQNumber >= 32 && IRQNumber < 64)
		{
			*(NVIC_ICER1_BASE_ADDR) |= (1U << (IRQNumber % 32));
		}
		else if(IRQNumber >= 64 && IRQNumber < 96)
		{
			*(NVIC_ICER2_BASE_ADDR) |= (1U << (IRQNumber % 32));
		}
	}
}

/**
 * @brief   Configures the interrupt priority for a given IRQ number in the
 *          NVIC Interrupt Priority Registers (IPR).
 *
 * @param   IRQNumber    IRQ position number.
 * @param   IRQPriority  Priority value (0 to 15 on STM32F4, shifted into the
 *                       upper 4 implemented bits of each 8-bit priority field).
 *
 * @return  None
 */
void USART_IRQPriorityConfig(uint8_t IRQNumber, uint32_t IRQPriority)
{
	uint8_t irqx = IRQNumber / 4;
	uint8_t position = IRQNumber % 4;
	uint8_t shift = (position * 8) + (8 - NO_OF_PR_IMPLEMENTED);

	*(NVIC_PR_BASE_ADDR + irqx) &= ~(0xFFU << (position * 8));
	*(NVIC_PR_BASE_ADDR + irqx) |= (IRQPriority << shift);
}

/* ============================================================================
 *                 Peripheral Enable & Status Flag Management
 * ============================================================================
 */

/**
 * @brief   Enables or disables the USART peripheral by setting or clearing
 *          the USART Enable (UE) bit in Control Register 1 (USART_CR1).
 *
 * @param   pUSARTx  Base address of the USART/UART peripheral.
 * @param   EnOrDi   Peripheral state: ENABLE (1) or DISABLE (0).
 *
 * @return  None
 */
void USART_EnorDi(USART_RegDef_t *pUSARTx, uint8_t EnOrDi)
{
	if(EnOrDi == ENABLE)
	{
		pUSARTx->CR1 |= (1U << USART_CR1_UE);
	}
	else
	{
		pUSARTx->CR1 &= ~(1U << USART_CR1_UE);
	}
}

/**
 * @brief   Checks whether a specific status flag bit is set in USART_SR.
 *
 * @param   pUSARTx   Base address of the USART/UART peripheral.
 * @param   FlagName  Bit position of the status flag to check (e.g. USART_FLAG_TXE).
 *
 * @return  uint8_t   FLAG_SET (1) if the flag is set, otherwise FLAG_RESET (0).
 */
uint8_t USART_GetFlagStatus(USART_RegDef_t *pUSARTx, uint32_t FlagName)
{
	if(pUSARTx->SR & (1U << FlagName))
	{
		return FLAG_SET;
	}

	return FLAG_RESET;
}

/**
 * @brief   Clears the specified status flag in USART_SR according to the
 *          hardware clearing procedure (SR-then-DR read sequence for PE, FE,
 *          NE, ORE, IDLE; direct rc_w0 bit clear for TC, LBD, CTS).
 *
 * @param   pUSARTx         Base address of the USART/UART peripheral.
 * @param   StatusFlagName  Bit position of the status flag to clear (e.g. USART_FLAG_TC).
 *
 * @return  None
 */
void USART_ClearFlag(USART_RegDef_t *pUSARTx, uint16_t StatusFlagName)
{
	volatile uint32_t dummy;

	if((StatusFlagName == USART_FLAG_PE) || (StatusFlagName == USART_FLAG_FE) ||
	   (StatusFlagName == USART_FLAG_NF) || (StatusFlagName == USART_FLAG_ORE) ||
	   (StatusFlagName == USART_FLAG_IDLE))
	{
		dummy = pUSARTx->SR;
		dummy = pUSARTx->DR;
		(void)dummy;
	}
	else
	{
		pUSARTx->SR &= ~(1U << StatusFlagName);
	}
}

/* ============================================================================
 *                      Baud Rate & Peripheral Initialization
 * ============================================================================
 */

/**
 * @brief   Computes and programs the 12-bit mantissa and 4-bit (or 3-bit for
 *          OVER8=1) fractional divider into the USART_BRR register for the
 *          requested baud rate based on the peripheral's APB bus clock.
 *
 * @param   pUSARTx   Base address of the USART/UART peripheral.
 * @param   BaudRate  Target baud rate in bits per second (e.g., 9600, 115200).
 *
 * @return  None
 */
void USART_SetBaudRate(USART_RegDef_t *pUSARTx, uint32_t BaudRate)
{
	uint32_t PCLKx;
	uint32_t usartdiv;
	uint32_t M_part, F_part;
	uint32_t tempreg = 0;

	/* 1. Get APB bus clock */
	if(pUSARTx == USART1 || pUSARTx == USART6)
	{
		/* USART1 and USART6 are on APB2 */
		PCLKx = RCC_GetPCLK2Value();
	}
	else
	{
		/* USART2, USART3, UART4, UART5 are on APB1 */
		PCLKx = RCC_GetPCLK1Value();
	}

	/* 2. Check OVER8 configuration bit */
	if(pUSARTx->CR1 & (1U << USART_CR1_OVER8))
	{
		/* OVER8 = 1, oversampling by 8 */
		usartdiv = ((25U * PCLKx) / (2U * BaudRate));
	}
	else
	{
		/* OVER8 = 0, oversampling by 16 */
		usartdiv = ((25U * PCLKx) / (4U * BaudRate));
	}

	/* 3. Calculate Mantissa */
	M_part = usartdiv / 100U;
	tempreg |= (M_part << USART_BRR_DIV_MANTISSA);

	/* 4. Extract and round Fraction */
	F_part = (usartdiv - (M_part * 100U));

	if(pUSARTx->CR1 & (1U << USART_CR1_OVER8))
	{
		/* OVER8 = 1, oversampling by 8 (3 fractional bits) */
		F_part = (((F_part * 8U) + 50U) / 100U) & 0x07U;
	}
	else
	{
		/* OVER8 = 0, oversampling by 16 (4 fractional bits) */
		F_part = (((F_part * 16U) + 50U) / 100U) & 0x0FU;
	}

	tempreg |= F_part;

	/* 5. Program BRR register */
	pUSARTx->BRR = tempreg;
}

/**
 * @brief   Initializes the USART/UART peripheral with TX/RX mode, word length,
 *          parity control, stop bits, hardware flow control (CTS/RTS), and
 *          baud rate configuration from USART_Handle_t.
 *
 * @param   pUSARTHandle  Pointer to the USART handle structure containing
 *                        base address and configuration parameters.
 *
 * @return  None
 */
void USART_Init(USART_Handle_t *pUSARTHandle)
{
	uint32_t tempreg = 0;

	/* Enable peripheral clock */
	USART_PeriClockControl(pUSARTHandle->pUSARTx, ENABLE);

	/******************************** Configuration of CR1 ******************************************/

	/* Configure USART Tx and Rx engines according to USART_Mode */
	if(pUSARTHandle->USART_Config.USART_Mode == USART_MODE_ONLY_RX)
	{
		tempreg |= (1U << USART_CR1_RE);
	}
	else if(pUSARTHandle->USART_Config.USART_Mode == USART_MODE_ONLY_TX)
	{
		tempreg |= (1U << USART_CR1_TE);
	}
	else if(pUSARTHandle->USART_Config.USART_Mode == USART_MODE_TXRX)
	{
		tempreg |= ((1U << USART_CR1_RE) | (1U << USART_CR1_TE));
	}

	/* Configure Word length */
	tempreg |= ((uint32_t)pUSARTHandle->USART_Config.USART_WordLength << USART_CR1_M);

	/* Configure Parity control */
	if(pUSARTHandle->USART_Config.USART_ParityControl == USART_PARITY_EN_EVEN)
	{
		tempreg |= (1U << USART_CR1_PCE);
	}
	else if(pUSARTHandle->USART_Config.USART_ParityControl == USART_PARITY_EN_ODD)
	{
		tempreg |= (1U << USART_CR1_PCE);
		tempreg |= (1U << USART_CR1_PS);
	}

	pUSARTHandle->pUSARTx->CR1 = tempreg;

	/******************************** Configuration of CR2 ******************************************/

	tempreg = 0;
	tempreg |= ((uint32_t)pUSARTHandle->USART_Config.USART_NoOfStopBits << USART_CR2_STOP);
	pUSARTHandle->pUSARTx->CR2 = tempreg;

	/******************************** Configuration of CR3 ******************************************/

	tempreg = 0;
	if(pUSARTHandle->USART_Config.USART_HWFlowControl == USART_HW_FLOW_CTRL_CTS)
	{
		tempreg |= (1U << USART_CR3_CTSE);
	}
	else if(pUSARTHandle->USART_Config.USART_HWFlowControl == USART_HW_FLOW_CTRL_RTS)
	{
		tempreg |= (1U << USART_CR3_RTSE);
	}
	else if(pUSARTHandle->USART_Config.USART_HWFlowControl == USART_HW_FLOW_CTRL_CTS_RTS)
	{
		tempreg |= ((1U << USART_CR3_CTSE) | (1U << USART_CR3_RTSE));
	}
	pUSARTHandle->pUSARTx->CR3 = tempreg;

	/******************************** Configuration of BRR ******************************************/

	USART_SetBaudRate(pUSARTHandle->pUSARTx, pUSARTHandle->USART_Config.USART_Baud);

	/* Initialize handle transfer state fields */
	pUSARTHandle->TxBusyState = USART_READY;
	pUSARTHandle->RxBusyState = USART_READY;
	pUSARTHandle->pTxBuffer = NULL;
	pUSARTHandle->pRxBuffer = NULL;
	pUSARTHandle->TxLen = 0;
	pUSARTHandle->RxLen = 0;
}

/* ============================================================================
 *                      Blocking (Polling) Data Transfer APIs
 * ============================================================================
 */

/**
 * @brief   Transmits data frames over USART using blocking (polling) execution.
 *          Handles 8-bit and 9-bit word lengths with or without parity, and
 *          waits for Transmission Complete (TC) before returning.
 *
 * @param   pUSARTHandle  Pointer to the USART handle structure.
 * @param   pTxBuffer     Pointer to the transmit data buffer.
 * @param   Len           Number of frames/bytes to transmit.
 *
 * @return  None
 */
void USART_SendData(USART_Handle_t *pUSARTHandle, uint8_t *pTxBuffer, uint32_t Len)
{
	uint16_t data9;

	for(uint32_t i = 0; i < Len; i++)
	{
		/* Wait until TXE
