/*
 * @file    stm32f407xx_spi_driver.c
 * @brief   SPI peripheral driver source file for STM32F407xx MCUs
 *          (targeted for the STM32F407G-DISC1 discovery board).
 *          Supports blocking (polling) and interrupt-driven TX/RX transfers,
 *          NSS hardware/software management, and overrun error handling.
 *
 *  Created on: Oct 10, 2026
 *      Author: Sridharan. S
 */

#include "stm32f407xx_spi_driver.h"

/* ============================================================================
 *                       Private ISR Helper Prototypes
 * ============================================================================
 */

static void spi_txe_interrupt_handle(SPI_Handle_t *pSPIHandle);
static void spi_rxne_interrupt_handle(SPI_Handle_t *pSPIHandle);
static void spi_ovr_err_interrupt_handle(SPI_Handle_t *pSPIHandle);


/* ============================================================================
 *                          SPI Peripheral Clock Setup
 * ============================================================================
 */

/**
 * @brief   Enables or disables the APB1/APB2 peripheral clock for the given
 *          SPI instance (SPI1 on APB2; SPI2 and SPI3 on APB1).
 *
 * @param   pSPIx   Pointer to base address of SPIx (SPI1, SPI2, or SPI3).
 * @param   EnorDi  Clock state: ENABLE (1) or DISABLE (0).
 *
 * @return  None
 */
void SPI_PeriClockControl(SPI_RegDef_t *pSPIx, uint8_t EnorDi)
{
	if(EnorDi == ENABLE)
	{
		if(pSPIx == SPI1)
		{
			SPI1_PCLK_EN();
		}
		else if(pSPIx == SPI2)
		{
			SPI2_PCLK_EN();
		}
		else if(pSPIx == SPI3)
		{
			SPI3_PCLK_EN();
		}
	}
	else
	{
		if(pSPIx == SPI1)
		{
			SPI1_PCLK_DI();
		}
		else if(pSPIx == SPI2)
		{
			SPI2_PCLK_DI();
		}
		else if(pSPIx == SPI3)
		{
			SPI3_PCLK_DI();
		}
	}
}

/* ============================================================================
 *                   SPI Initialization and De-Initialization
 * ============================================================================
 */

/**
 * @brief   Initializes the SPI peripheral according to the configuration
 *          fields in SPI_Handle_t (device mode, bus configuration, data frame
 *          format, clock phase/polarity, SSM, and baud rate prescaler).
 *
 * @param   pSPIHandle  Pointer to SPI handle structure containing base address
 *                      and configuration settings.
 *
 * @return  None
 */
void SPI_Init(SPI_Handle_t *pSPIHandle)
{
	/* Enable peripheral clock for the selected SPI instance automatically */
	SPI_PeriClockControl(pSPIHandle->pSPIx, ENABLE);

	/* 1. Configure Device Mode: Master or Slave (CR1->MSTR) */
	if(pSPIHandle->SPIConfig.SPI_DeviceMode == SPI_DEVICE_MODE_MASTER)
	{
		pSPIHandle->pSPIx->CR[0] |= (1U << SPI_CR1_MSTR);
	}
	else if(pSPIHandle->SPIConfig.SPI_DeviceMode == SPI_DEVICE_MODE_SLAVE)
	{
		pSPIHandle->pSPIx->CR[0] &= ~(1U << SPI_CR1_MSTR);
	}

	/* 2. Configure Bus Topology: Full-Duplex, Half-Duplex, or Simplex RX-Only */
	if(pSPIHandle->SPIConfig.SPI_BusConfig == SPI_BUS_CONFIG_FD)
	{
		pSPIHandle->pSPIx->CR[0] &= ~(1U << SPI_CR1_BIDIMODE);
		pSPIHandle->pSPIx->CR[0] &= ~(1U << SPI_CR1_RXONLY);
	}
	else if(pSPIHandle->SPIConfig.SPI_BusConfig == SPI_BUS_CONFIG_HD)
	{
		pSPIHandle->pSPIx->CR[0] |= (1U << SPI_CR1_BIDIMODE);
		pSPIHandle->pSPIx->CR[0] &= ~(1U << SPI_CR1_RXONLY);
	}
	else if(pSPIHandle->SPIConfig.SPI_BusConfig == SPI_BUS_CONFIG_SIM_RXONLY)
	{
		pSPIHandle->pSPIx->CR[0] &= ~(1U << SPI_CR1_BIDIMODE);
		pSPIHandle->pSPIx->CR[0] |= (1U << SPI_CR1_RXONLY);
	}

	/* 3. Configure Data Frame Format: 8-bit or 16-bit (CR1->DFF) */
	if(pSPIHandle->SPIConfig.SPI_DFF == SPI_DFF_16BITS)
	{
		pSPIHandle->pSPIx->CR[0] |= (1U << SPI_CR1_DFF);
	}
	else
	{
		pSPIHandle->pSPIx->CR[0] &= ~(1U << SPI_CR1_DFF);
	}

	/* 4. Configure Clock Phase (CPHA) and Clock Polarity (CPOL) */
	pSPIHandle->pSPIx->CR[0] &= ~(1U << SPI_CR1_CPHA);
	pSPIHandle->pSPIx->CR[0] |= ((uint32_t)pSPIHandle->SPIConfig.SPI_CPHA << SPI_CR1_CPHA);

	pSPIHandle->pSPIx->CR[0] &= ~(1U << SPI_CR1_CPOL);
	pSPIHandle->pSPIx->CR[0] |= ((uint32_t)pSPIHandle->SPIConfig.SPI_CPOL << SPI_CR1_CPOL);

	/* 5. Configure Software Slave Management (CR1->SSM) */
	if(pSPIHandle->SPIConfig.SPI_SSM == SPI_SSM_EN)
	{
		pSPIHandle->pSPIx->CR[0] |= (1U << SPI_CR1_SSM);
	}
	else
	{
		pSPIHandle->pSPIx->CR[0] &= ~(1U << SPI_CR1_SSM);
	}

	/* 6. Configure Serial Clock Baud Rate Prescaler (CR1->BR[2:0]) */
	pSPIHandle->pSPIx->CR[0] &= ~(0x7U << SPI_CR1_BR);
	pSPIHandle->pSPIx->CR[0] |= ((uint32_t)pSPIHandle->SPIConfig.SPI_Speed << SPI_CR1_BR);

	/* 7. Initialize driver state variables */
	pSPIHandle->TxState = SPI_READY;
	pSPIHandle->RxState = SPI_READY;
	pSPIHandle->pTxBuffer = NULL;
	pSPIHandle->pRxBuffer = NULL;
	pSPIHandle->TxLen = 0;
	pSPIHandle->RxLen = 0;
}

/**
 * @brief   Resets all registers of the specified SPI peripheral to their
 *          default reset values via RCC_APB2RSTR (SPI1) or RCC_APB1RSTR (SPI2/3).
 *
 * @param   pSPIx  Base address of the SPI peripheral (SPI1, SPI2, or SPI3).
 *
 * @return  None
 */
void SPI_DeInit(SPI_RegDef_t *pSPIx)
{
	if(pSPIx == SPI1)
	{
		RCC->APB2RSTR |= (1U << 12);
		RCC->APB2RSTR &= ~(1U << 12);
	}
	else if(pSPIx == SPI2)
	{
		RCC->APB1RSTR |= (1U << 14);
		RCC->APB1RSTR &= ~(1U << 14);
	}
	else if(pSPIx == SPI3)
	{
		RCC->APB1RSTR |= (1U << 15);
		RCC->APB1RSTR &= ~(1U << 15);
	}
}


/* ============================================================================
 *                      Blocking (Polling) Data Transfer APIs
 * ============================================================================
 */

/**
 * @brief   Transmits data over SPI using blocking (polling) execution.
 *          Supports both 8-bit and 16-bit data frame formats based on CR1->DFF.
 *
 * @param   pSPIx      Base address of the SPI peripheral.
 * @param   pTxBuffer  Pointer to the transmit data buffer.
 * @param   Len        Number of bytes to transmit.
 *
 * @return  None
 */
void SPI_SendData(SPI_RegDef_t *pSPIx, uint8_t *pTxBuffer, uint32_t Len)
{
	while(Len > 0)
	{
		/* 1. Wait until TXE is set */
		while(!(pSPIx->SR & (1U << SPI_SR_TXE)));

		/* 2. Check DFF bit */
		if(pSPIx->CR[0] & (1U << SPI_CR1_DFF))
		{
			/* 16-bit data frame */
			if(Len >= 2)
			{
				*((volatile uint16_t *)&pSPIx->DR) = *((uint16_t *)pTxBuffer);
				Len -= 2;
				pTxBuffer += 2;
			}
			else
			{
				/* Odd byte remaining in 16-bit mode: abort to avoid out-of-bounds read */
				break;
			}
		}
		else
		{
			/* 8-bit data frame */
			*((volatile uint8_t *)&pSPIx->DR) = *pTxBuffer;
			Len--;
			pTxBuffer++;
		}
	}
}

/**
 * @brief   Receives data over SPI using blocking (polling) execution.
 *          Supports both 8-bit and 16-bit data frame formats based on CR1->DFF.
 *
 * @param   pSPIx      Base address of the SPI peripheral.
 * @param   pRxBuffer  Pointer to the receive data buffer.
 * @param   Len        Number of bytes to receive.
 *
 * @return  None
 */
void SPI_ReceiveData(SPI_RegDef_t *pSPIx, uint8_t *pRxBuffer, uint32_t Len)
{
	while(Len > 0)
	{
		/* 1. Wait until RXNE bit is set */
		while(!(pSPIx->SR & (1U << SPI_SR_RXNE)));

		/* 2. Check DFF bit */
		if(pSPIx->CR[0] & (1U << SPI_CR1_DFF))
		{
			if(Len >= 2)
			{
				*((uint16_t *)pRxBuffer) = (uint16_t)pSPIx->DR;
				Len -= 2;
				pRxBuffer += 2;
			}
			else
			{
				break;
			}
		}
		else
		{
			*pRxBuffer = (uint8_t)pSPIx->DR;
			Len--;
			pRxBuffer++;
		}
	}
}


/* ============================================================================
 *                      SPI Peripheral & NSS Control APIs
 * ============================================================================
 */

/**
 * @brief   Enables or disables the SPI peripheral (CR1->SPE).
 *
 * @param   pSPIx   Base address of the SPI peripheral.
 * @param   EnorDi  Peripheral state: ENABLE (1) or DISABLE (0).
 *
 * @return  None
 */
void SPI_EnorDi(SPI_RegDef_t *pSPIx, uint8_t EnorDi)
{
	if(EnorDi == ENABLE)
	{
		pSPIx->CR[0] |= (1U << SPI_CR1_SPE);
	}
	else
	{
		pSPIx->CR[0] &= ~(1U << SPI_CR1_SPE);
	}
}

/**
 * @brief   Sets or clears the Internal Slave Select (SSI) bit in CR1.
 *          Used when Software Slave Management (SSM) is enabled to prevent
 *          Master Mode Fault (MODF).
 *
 * @param   pSPIx   Base address of the SPI peripheral.
 * @param   EnorDi  SSI state: ENABLE (1) or DISABLE (0).
 *
 * @return  None
 */
void SPI_SSIEnable(SPI_RegDef_t *pSPIx, uint8_t EnorDi)
{
	if(EnorDi == ENABLE)
	{
		pSPIx->CR[0] |= (1U << SPI_CR1_SSI);
	}
	else
	{
		pSPIx->CR[0] &= ~(1U << SPI_CR1_SSI);
	}
}

/**
 * @brief   Enables or disables Slave Select Output Enable (SSOE) in CR2.
 *          When enabled in Master mode (with SSM = 0), hardware drives the
 *          NSS pin LOW automatically whenever SPE = 1.
 *
 * @param   pSPIx   Base address of the SPI peripheral.
 * @param   EnorDi  SSOE state: ENABLE (1) or DISABLE (0).
 *
 * @return  None
 */
void SPI_SSOEEnable(SPI_RegDef_t *pSPIx, uint8_t EnorDi)
{
	if(EnorDi == ENABLE)
	{
		pSPIx->CR[1] |= (1U << SPI_CR2_SSOE);
	}
	else
	{
		pSPIx->CR[1] &= ~(1U << SPI_CR2_SSOE);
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
void SPI_IRQConfig(uint8_t IRQNumber, uint8_t EnorDi)
{
	if(EnorDi == ENABLE)
	{
		if(IRQNumber < 32)
		{
			*(NVIC_ISER0_BASE_ADDR) |= (1U << IRQNumber);
		}
		else if(IRQNumber >= 32 && IRQNumber < 64)
		{
			*(
