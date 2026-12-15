/*
 * stm32f407xx_i2c_driver.h
 *
 *  Created on: Nov 15, 2026
 *      Author: Sridharan. S
 */

#ifndef INC_STM32F407XX_I2C_DRIVER_H_
#define INC_STM32F407XX_I2C_DRIVER_H_

#include "stm32f407xx.h"

/*
 * Configuration structure for I2Cx peripheral
 */
typedef struct
{
    uint32_t I2C_SCLSpeed;
    uint8_t  I2C_DeviceAddress;
    uint8_t  I2C_ACKControl;
    uint16_t I2C_FMDutyCycle;
}I2C_Config_t;


/*
 * Handle structure for I2Cx peripheral
 */
typedef struct
{
	I2C_RegDef_t *pI2Cx;
    I2C_Config_t I2C_Config;
    uint8_t		*pTxBuffer;		/*!< To store the app. Tx buffer address > */
    uint8_t		*pRxBuffer;		/*!< To store the app. Rx buffer address > */
    uint32_t	TxLen;			/*!< To store Tx len > */
    uint32_t	RxLen;			/*!< To store Tx len > */
    uint8_t		TxRxState;		/*!< To store Communication state > */
    uint8_t		DevAddr;		/*!< To store slave/device address > */
    uint32_t	RxSize;			/*!< To store Rx size  > */
    uint8_t		Sr;				/*!< To store repeated start value  > */
}I2C_Handle_t;


/*
 * I2c Application states
 */
#define I2C_READY           0
#define I2C_BUSY_IN_RX      1
#define I2C_BUSY_IN_TX      2





/*
 * @I2C_SCLSpeed
 */
#define I2C_SCL_SPEED_SM      100000
#define I2C_SCL_SPEED_FM4K    400000
#define I2C_SCL_SPEED_FM2K    200000

/*
 * @I2C_AckControl
 */
#define I2C_ACK_ENABLE     1
#define I2C_ACK_DISABLE    0



/*
 * @I2C_FMDutyCycle
 */
#define I2C_FM_DUTY_2      0
#define I2C_FM_DUTY_16_9   1


#define I2C_DISABLE_SR    RESET
#define I2C_ENABLE_SR     SET


/*
 * I2C Application event macros
 */
#define I2C_EV_TX_CMPLT   0
#define I2C_EV_STOP       1
#define I2C_EV_RX_CMPLT   2
#define I2C_ERROR_BERR    3
#define I2C_ERROR_ARLO    4
#define I2C_ERROR_AF      5
#define I2C_ERROR_OVR     6
#define I2C_ERROR_TIMEOUT 7
#define I2C_EV_DATA_REQ   8
#define I2C_EV_DATA_RCV   9


/****************************************************************************************************************
 *                                               APIs supported by this driver
 *                     for more information about the APIs check function definitions
 ****************************************************************************************************************
 */




/*
 * Peripheral Clock setup
 */
void I2C_PeriClockControl(I2C_RegDef_t *pI2Cx, uint8_t EnorDi);

/*
 * Init and De- init
 */
void I2C_Init(I2C_Handle_t *pI2CHandle);
void I2C_DeInit(I2C_RegDef_t *pI2Cx);


/*
 * Data send and receive
 */

void I2C_MasterSendData(I2C_Handle_t *pI2CHandle, uint8_t *pTxBuffer, uint32_t Len, uint8_t SlaveAddr);
void I2C_MasterReceiveData(I2C_Handle_t *pI2CHandle, uint8_t *pRxBuffer, uint8_t Len, uint8_t SlaveAddr);

uint8_t I2C_MasterSendDataIT(I2C_Handle_t *pI2CHandle, uint8_t *pTxBuffer, uint32_t Len, uint8_t SlaveAddr,  uint8_t Sr);
uint8_t I2C_MasterReceiveDataIT(I2C_Handle_t *pI2CHandle, uint8_t *pRxBuffer, uint8_t Len, uint8_t SlaveAddr,  uint8_t Sr);


void I2C_SlaveSendData(I2C_RegDef_t *pI2Cx,uint8_t data);
uint8_t I2C_SlaveReceiveData(I2C_RegDef_t *pI2Cx);
/*
 * IRQ Configuration and ISR Handling
 */

void I2C_IRQConfig(uint8_t IRQNumber , uint8_t EnorDi);
void I2C_IT_PriorityConfig(uint8_t IRQNumber, uint8_t IRQPriority);

/*
 * Other I2C peripheral initializations
 */
void I2C_EnorDi(I2C_RegDef_t *pI2Cx, uint8_t EnorDi);

void I2C_ApplicationEventCallback(I2C_Handle_t *pI2CHandle, uint8_t Appev);

/*
 * I2c closing data sending and reception
 */
void I2C_CloseReceiveData(I2C_Handle_t *pI2CHandle);
void I2C_CloseSendData(I2C_Handle_t *pI2CHandle);

void I2C_EV_IRQHandling(I2C_Handle_t *pI2CHandle);
void I2C_ER_IRQHandling(I2C_Handle_t *pI2CHandle);













#endif /* INC_STM32F407XX_I2C_DRIVER_H_ */
