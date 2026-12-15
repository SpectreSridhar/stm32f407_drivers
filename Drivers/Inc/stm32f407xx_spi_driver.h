/*
 * @file    stm32f407xx_spi_driver.h
 * @brief   SPI peripheral driver header file for STM32F407xx MCUs
 *          (targeted for the STM32F407G-DISC1 discovery board).
 *          Contains configuration structures, handle definitions, bus/frame/clock
 *          macros, and public SPI API prototypes.
 *
 *  Created on: Oct 10, 2026
 *      Author: Sridharan. S
 */

#ifndef INC_STM32F407XX_SPI_DRIVER_H_
#define INC_STM32F407XX_SPI_DRIVER_H_

#include "stm32f407xx.h"

/* ============================================================================
 *                      SPI Configuration & Handle Structures
 * ============================================================================
 */

/**
 * @brief   Configuration structure for an SPIx peripheral instance.
 */
typedef struct{
	uint8_t SPI_DeviceMode;  /* Master or Slave mode; possible values from @SPI_DeviceMode */
	uint8_t SPI_BusConfig;   /* Full-duplex, half-duplex, or simplex RX-only; @SPI_BusConfig */
	uint8_t SPI_DFF;         /* 8-bit or 16-bit data frame format; @SPI_DFF */
	uint8_t SPI_CPHA;        /* Clock phase (1st or 2nd edge capture); @SPI_CPHA */
	uint8_t SPI_CPOL;        /* Clock polarity (idle LOW or idle HIGH); @SPI_CPOL */
	uint8_t SPI_SSM;         /* Software slave management enable/disable; @SPI_SSM */
	uint8_t SPI_Speed;       /* Serial clock baud rate prescaler; @SPI_SPEED */
}SPI_Config_t;

/**
 * @brief   Handle structure binding an SPIx peripheral base address with its
 *          configuration settings and non-blocking (interrupt) transfer state.
 */
typedef struct{
	SPI_RegDef_t *pSPIx;      /* Base address of the SPIx peripheral (SPI1, SPI2, or SPI3) */
	SPI_Config_t SPIConfig;   /* User-specified SPI peripheral configuration */
	uint8_t      *pTxBuffer;  /* Application TX buffer address */
	uint8_t      *pRxBuffer;  /* Application RX buffer address */
	uint32_t       TxLen;     /* Remaining TX byte count */
	uint32_t       RxLen;     /* Remaining RX byte count */
	uint8_t        TxState;   /* TX communication state (SPI_READY / SPI_BUSY_IN_TX) */
	uint8_t        RxState;   /* RX communication state (SPI_READY / SPI_BUSY_IN_RX) */
}SPI_Handle_t;

/* ============================================================================
 *                      SPI Configuration Macros
 * ============================================================================
 */

/*
 * @SPI_DeviceMode
 * SPI operating role (SPI_CR1->MSTR)
 */
#define SPI_DEVICE_MODE_MASTER 1  /* Master configuration */
#define SPI_DEVICE_MODE_SLAVE  0  /* Slave configuration (reset default) */

/*
 * @SPI_BusConfig
 * SPI bus communication topology (SPI_CR1->BIDIMODE and RXONLY)
 */
#define SPI_BUS_CONFIG_FD          0  /* Full-duplex (2-line unidirectional) */
#define SPI_BUS_CONFIG_HD          1  /* Half-duplex (1-line bidirectional) */
#define SPI_BUS_CONFIG_SIM_RXONLY  2  /* Simplex receive-only (2-line unidirectional with RXONLY=1) */

/*
 * @SPI_DFF
 * Data Frame Format size (SPI_CR1->DFF)
 */
#define SPI_DFF_8BITS    0  /* 8-bit data frame format (reset default) */
#define SPI_DFF_16BITS   1  /* 16-bit data frame format */

/*
 * @SPI_CPHA
 * Clock Phase selection (SPI_CR1->CPHA)
 */
#define SPI_CPHA_HIGH   1  /* Second clock transition is the first data capture edge */
#define SPI_CPHA_LOW    0  /* First clock transition is the first data capture edge */

/*
 * @SPI_CPOL
 * Clock Polarity selection (SPI_CR1->CPOL)
 */
#define SPI_CPOL_HIGH   1  /* SCK stays HIGH when idle */
#define SPI_CPOL_LOW    0  /* SCK stays LOW when idle */

/*
 * @SPI_SSM
 * Software Slave Management (SPI_CR1->SSM)
 */
#define SPI_SSM_DI 0  /* Hardware slave management (NSS pin driven externally or via SSOE) */
#define SPI_SSM_EN 1  /* Software slave management (NSS level controlled internally via SSI bit) */

/*
 * @SPI_SPEED
 * Baud rate prescaler division factors relative to f_PCLK (SPI_CR1->BR[2:0])
 */
#define SPI_SPEED_DIV2    0  /* f_PCLK / 2 */
#define SPI_SPEED_DIV4    1  /* f_PCLK / 4 */
#define SPI_SPEED_DIV8    2  /* f_PCLK / 8 */
#define SPI_SPEED_DIV16   3  /* f_PCLK / 16 */
#define SPI_SPEED_DIV32   4  /* f_PCLK / 32 */
#define SPI_SPEED_DIV64   5  /* f_PCLK / 64 */
#define SPI_SPEED_DIV128  6  /* f_PCLK / 128 */
#define SPI_SPEED_DIV256  7  /* f_PCLK / 256 */


/****************************************************************************************************************
 *                                               APIs supported by this driver
 *                     for more information about the APIs check function definitions
 ****************************************************************************************************************
 */

/*
 * Peripheral Clock setup
 */
void SPI_PeriClockControl(SPI_RegDef_t *pSPIx, uint8_t EnorDi);

/*
 * Init and De-init
 */
void SPI_Init(SPI_Handle_t *pSPIHandle);
void SPI_DeInit(SPI_RegDef_t *pSPIx);

/*
 * Data send and receive (Blocking Polling and Non-Blocking Interrupt-Driven)
 */
void SPI_SendData(SPI_RegDef_t *pSPIx, uint8_t *pTxBuffer, uint32_t Len);
void SPI_ReceiveData(SPI_RegDef_t *pSPIx, uint8_t *pRxBuffer, uint32_t Len);

uint8_t SPI_SendDataIT(SPI_Handle_t *pSPIHandle, uint8_t *pTxBuffer, uint32_t Len);
uint8_t SPI_ReceiveDataIT(SPI_Handle_t *pSPIHandle, uint8_t *pRxBuffer, uint32_t Len);

/*
 * IRQ Configuration and ISR Handling
 */
void SPI_IRQConfig(uint8_t IRQNumber, uint8_t EnorDi);
void SPI_IT_PriorityConfig(uint8_t IRQNumber, uint32_t IRQPriority);
void SPI_IRQHandling(SPI_Handle_t *pHandle);

/*
 * Other SPI peripheral control, error clearing, stream closure, and callback APIs
 */
void SPI_EnorDi(SPI_RegDef_t *pSPIx, uint8_t EnorDi);
void SPI_SSIEnable(SPI_RegDef_t *pSPIx, uint8_t EnorDi);
void SPI_SSOEEnable(SPI_RegDef_t *pSPIx, uint8_t EnorDi);

void SPI_ClearOVRFlag(SPI_RegDef_t *pSPIx);
void SPI_CloseTransmission(SPI_Handle_t *pHandle);
void SPI_CloseReception(SPI_Handle_t *pHandle);

void SPI_ApplicationEventCallback(SPI_Handle_t *pSPIHandle, uint8_t Appev);

#endif /* INC_STM32F407XX_SPI_DRIVER_H_ */
