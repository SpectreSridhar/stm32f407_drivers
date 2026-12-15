/*
 * @file    stm32f407xx_i2c_driver.h
 * @brief   I2C peripheral driver header file for STM32F407xx MCUs
 *          (targeted for the STM32F407G-DISC1 discovery board).
 *          Contains configuration structures, handle definitions, bus speed/
 *          duty-cycle/state/event macros, and public I2C API prototypes.
 *
 *  Created on: Nov 15, 2026
 *      Author: Sridharan. S
 */

#ifndef INC_STM32F407XX_I2C_DRIVER_H_
#define INC_STM32F407XX_I2C_DRIVER_H_

#include "stm32f407xx.h"

/* ============================================================================
 *                      I2C Configuration & Handle Structures
 * ============================================================================
 */

/**
 * @brief   Configuration structure for an I2Cx peripheral instance.
 */
typedef struct
{
    uint32_t I2C_SCLSpeed;       /* Serial clock speed in Hz; possible values from @I2C_SCLSpeed */
    uint8_t  I2C_DeviceAddress;  /* 7-bit own slave address (used when operating in Slave mode) */
    uint8_t  I2C_ACKControl;     /* Acknowledge enable/disable control; possible values from @I2C_AckControl */
    uint16_t I2C_FMDutyCycle;    /* Fast-mode SCL duty cycle; possible values from @I2C_FMDutyCycle */
}I2C_Config_t;


/**
 * @brief   Handle structure binding an I2Cx peripheral base address with its
 *          configuration settings and non-blocking (interrupt) transfer state.
 */
typedef struct
{
    I2C_RegDef_t *pI2Cx;        /* Base address of the I2Cx peripheral (I2C1, I2C2, or I2C3) */
    I2C_Config_t I2C_Config;    /* User-specified I2C peripheral configuration */
    uint8_t      *pTxBuffer;    /* Application TX buffer address */
    uint8_t      *pRxBuffer;    /* Application RX buffer address */
    uint32_t     TxLen;         /* Remaining TX byte count */
    uint32_t     RxLen;         /* Remaining RX byte count */
    uint8_t      TxRxState;     /* Communication state (@I2C_Application_States) */
    uint8_t      DevAddr;       /* Target 7-bit slave/device address */
    uint32_t     RxSize;        /* Total RX transfer size */
    uint8_t      Sr;            /* Repeated start control (@I2C_Repeated_Start) */
}I2C_Handle_t;


/* ============================================================================
 *                      I2C Application & Configuration Macros
 * ============================================================================
 */

/*
 * @I2C_Application_States
 * I2C Application states (used by TxRxState in I2C_Handle_t)
 */
#define I2C_READY           0  /* Peripheral is idle and ready for a new transfer */
#define I2C_BUSY_IN_RX      1  /* Peripheral is currently executing an interrupt-driven RX transfer */
#define I2C_BUSY_IN_TX      2  /* Peripheral is currently executing an interrupt-driven TX transfer */


/*
 * @I2C_SCLSpeed
 * Supported I2C serial clock (SCL) frequencies in Hz
 */
#define I2C_SCL_SPEED_SM      100000  /* Standard Mode (Sm): up to 100 kHz */
#define I2C_SCL_SPEED_FM4K    400000  /* Fast Mode (Fm): 400 kHz */
#define I2C_SCL_SPEED_FM2K    200000  /* Fast Mode (Fm): 200 kHz */

/*
 * @I2C_AckControl
 * Hardware automatic ACK generation control (I2C_CR1->ACK)
 */
#define I2C_ACK_ENABLE     1  /* Enable ACK after a byte is received */
#define I2C_ACK_DISABLE    0  /* Disable ACK (send NACK after a byte is received) */


/*
 * @I2C_FMDutyCycle
 * Fast-mode SCL t_low / t_high duty cycle options (I2C_CCR->DUTY)
 */
#define I2C_FM_DUTY_2      0  /* Fast mode t_low / t_high = 2 */
#define I2C_FM_DUTY_16_9   1  /* Fast mode t_low / t_high = 16/9 */

/*
 * @I2C_Repeated_Start
 * Repeated START (Sr) control options for Master interrupt transfers
 */
#define I2C_DISABLE_SR    RESET  /* Generate STOP condition at the end of the transfer */
#define I2C_ENABLE_SR     SET    /* Omit STOP condition to retain bus ownership for Repeated START */


/*
 * I2C Application event and error callback codes
 */
#define I2C_EV_TX_CMPLT   0  /* Master/Slave transmission completed */
#define I2C_EV_STOP       1  /* STOP condition detected on the bus (Slave mode) */
#define I2C_EV_RX_CMPLT   2  /* Master/Slave reception completed */
#define I2C_ERROR_BERR    3  /* Bus error detected (misplaced START or STOP) */
#define I2C_ERROR_ARLO    4  /* Arbitration lost error detected */
#define I2C_ERROR_AF      5  /* Acknowledge failure (NACK received) */
#define I2C_ERROR_OVR     6  /* Overrun/underrun error detected */
#define I2C_ERROR_TIMEOUT 7  /* SCL low timeout / SMBus timeout error */
#define I2C_EV_DATA_REQ   8  /* Slave transmitter data request (master is reading from slave) */
#define I2C_EV_DATA_RCV   9  /* Slave receiver data available (master wrote data to slave) */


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
 * Init and De-init
 */
void I2C_Init(I2C_Handle_t *pI2CHandle);
void I2C_DeInit(I2C_RegDef_t *pI2Cx);

/*
 * Data send and receive (Blocking Master, Non-Blocking Master IT, and Slave)
 */
void I2C_MasterSendData(I2C_Handle_t *pI2CHandle, uint8_t *pTxBuffer, uint32_t Len, uint8_t SlaveAddr);
void I2C_MasterReceiveData(I2C_Handle_t *pI2CHandle, uint8_t *pRxBuffer, uint32_t Len, uint8_t SlaveAddr);

uint8_t I2C_MasterSendDataIT(I2C_Handle_t *pI2CHandle, uint8_t *pTxBuffer, uint32_t Len, uint8_t SlaveAddr, uint8_t Sr);
uint8_t I2C_MasterReceiveDataIT(I2C_Handle_t *pI2CHandle, uint8_t *pRxBuffer, uint32_t Len, uint8_t SlaveAddr, uint8_t Sr);

void I2C_SlaveSendData(I2C_RegDef_t *pI2Cx, uint8_t data);
uint8_t I2C_SlaveReceiveData(I2C_RegDef_t *pI2Cx);

/*
 * IRQ Configuration and Priority Setup
 */
void I2C_IRQConfig(uint8_t IRQNumber, uint8_t EnorDi);
void I2C_IT_PriorityConfig(uint8_t IRQNumber, uint32_t IRQPriority);

/*
 * Peripheral Enable Control, ACK Management, and Application Callback
 */
void I2C_EnorDi(I2C_RegDef_t *pI2Cx, uint8_t EnorDi);
void I2C_ManageAcking(I2C_RegDef_t *pI2Cx, uint8_t EnorDi);
void I2C_ApplicationEventCallback(I2C_Handle_t *pI2CHandle, uint8_t Appev);

/*
 * Closing active IT transfers and Event/Error ISR Handlers
 */
void I2C_CloseReceiveData(I2C_Handle_t *pI2CHandle);
void I2C_CloseSendData(I2C_Handle_t *pI2CHandle);

void I2C_EV_IRQHandling(I2C_Handle_t *pI2CHandle);
void I2C_ER_IRQHandling(I2C_Handle_t *pI2CHandle);

#endif /* INC_STM32F407XX_I2C_DRIVER_H_ */
