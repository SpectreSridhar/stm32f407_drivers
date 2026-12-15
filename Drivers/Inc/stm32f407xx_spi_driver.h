/*
 * stm32f407xx_spi_driver.h
 *
 *  Created on: Oct 10, 2026
 *      Author: Sridharan. S
 */

#ifndef INC_STM32F407XX_SPI_DRIVER_H_
#define INC_STM32F407XX_SPI_DRIVER_H_

#include "stm32f407xx.h"


typedef struct{
	uint8_t SPI_DeviceMode;
	uint8_t SPI_BusConfig;
	uint8_t SPI_DFF;
	uint8_t SPI_CPHA;
	uint8_t SPI_CPOL;
	uint8_t SPI_SSM;
	uint8_t SPI_Speed;
}SPI_Config_t;

typedef struct{
	SPI_RegDef_t *pSPIx;
	SPI_Config_t SPIConfig;
	uint8_t      *pTxBuffer;  //To Store the app. Tx buffer address
	uint8_t      *pRxBuffer;  //To store the app. Rx buffer address
	uint32_t       TxLen;     //To store Tx Len
	uint32_t       RxLen;     //To store Rx Len
	uint8_t        TxState;   //To store Tx state
	uint8_t        RxState;   //To store Rx state
}SPI_Handle_t;

/*
 * @SPI_DeviceMode
 */
#define SPI_DEVICE_MODE_MASTER 1
#define SPI_DEVICE_MODE_SLAVE  0

/*
 * @SPI_BusConfig
 */
#define SPI_BUS_CONFIG_FD          0
#define SPI_BUS_CONFIG_HD          1
#define SPI_BUS_CONFIG_SIM_RXONLY  2


/*
 * @SPI_DFF
 */
#define SPI_DFF_8BITS    0
#define SPI_DFF_16BITS   1

/*
 * @SPI_CPHA
 */
#define SPI_CPHA_HIGH   1
#define SPI_CPHA_LOW    0


/*
 * @SPI_CPOL
 */
#define SPI_CPOL_HIGH   1
#define SPI_CPOL_LOW    0

/*
 * @SPI_SSM
 */
#define SPI_SSM_DI 0
#define SPI_SSM_EN 1

/*
 * @SPI_SPEED
 */
#define SPI_SPEED_DIV2    0
#define SPI_SPEED_DIV4    1
#define SPI_SPEED_DIV8    2
#define SPI_SPEED_DIV16   3
#define SPI_SPEED_DIV32   4
#define SPI_SPEED_DIV64   5
#define SPI_SPEED_DIV128  6
#define SPI_SPEED_DIV256  7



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
 * Init and De- init
 */
void SPI_Init(SPI_Handle_t *pSPIHandle);
void SPI_DeInit(SPI_RegDef_t *pSPIx);


/*
 * Data send and receive
 */

void SPI_SendData(SPI_RegDef_t *pSPIx, uint8_t *pTxBuffer, uint32_t Len);
void SPI_ReceiveData(SPI_RegDef_t *pSPIx, uint8_t *pRxBuffer,uint32_t Len);

uint8_t SPI_SendDataIT(SPI_Handle_t *pSPIHandle, uint8_t *pTxBuffer, uint32_t Len);
uint8_t SPI_ReceiveDataIT(SPI_Handle_t *pSPIHandle, uint8_t *pRxBuffer,uint32_t Len);

/*
 * IRQ Configuration and ISR Handling
 */

void SPI_IRQConfig(uint8_t IRQNumber , uint8_t EnorDi);
void SPI_IT_PriorityConfig(uint8_t IRQNumber, uint8_t IRQPriority);
void SPI_IRQHandling(SPI_Handle_t *pHandle);

/*
 * Other SPI peripheral initializations
 */
void SPI_EnorDi(SPI_RegDef_t *pSPIx, uint8_t EnorDi);
void SPI_SSIEnable(SPI_RegDef_t *pSPIx, uint8_t EnorDi);
void SPI_SSOEEnable(SPI_RegDef_t *pSPIx, uint8_t EnorDi);

void SPI_ClearOVRFlag(SPI_RegDef_t *pSPIx);
void SPI_CloseTransmission(SPI_Handle_t *pHandle);
void SPI_CloseReception(SPI_Handle_t *pHandle);

void SPI_ApplicationEventCallback(SPI_Handle_t *pSPIHandle, uint8_t Appev);

#endif /* INC_STM32F407XX_SPI_DRIVER_H_ */
