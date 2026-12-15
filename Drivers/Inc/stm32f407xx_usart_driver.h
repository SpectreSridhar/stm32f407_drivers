/*
 * @file    stm32f407xx_usart_driver.h
 * @brief   USART/UART peripheral driver header file for STM32F407xx MCUs
 *          (targeted for the STM32F407G-DISC1 discovery board).
 *          Contains configuration structures, handle definitions, baud rate/
 *          frame/parity/flow-control macros, event codes, and public USART
 *          API prototypes.
 *
 *  Created on: Dec 2, 2026
 *      Author: Sridharan. S
 */

#ifndef INC_STM32F407XX_USART_DRIVER_H_
#define INC_STM32F407XX_USART_DRIVER_H_

#include "stm32f407xx.h"


/* ============================================================================
 *                      USART Configuration & Handle Structures
 * ============================================================================
 */

/**
 * @brief   Configuration structure for a USARTx/UARTx peripheral instance.
 */
typedef struct
{
	uint8_t USART_Mode;           /* Operating mode (TX only, RX only, or TX/RX); @USART_Mode */
	uint32_t USART_Baud;          /* Target communication baud rate in bps; @USART_Baud */
	uint8_t USART_NoOfStopBits;   /* Number of stop bits per frame; @USART_NoOfStopBits */
	uint8_t USART_WordLength;     /* Data frame word length (8 or 9 bits); @USART_WordLength */
	uint8_t USART_ParityControl;  /* Parity generation/checking mode; @USART_ParityControl */
	uint8_t USART_HWFlowControl;  /* Hardware flow control (CTS/RTS) selection; @USART_HWFlowControl */
}USART_Config_t;


/**
 * @brief   Handle structure binding a USARTx/UARTx peripheral base address
 *          with its configuration settings and interrupt transfer state.
 */
typedef struct
{
	USART_RegDef_t *pUSARTx;        /* Base address of the USART/UART peripheral (USART1-3, UART4-5, USART6) */
	USART_Config_t   USART_Config;  /* User-specified USART peripheral configuration */
	uint8_t *pTxBuffer;             /* Pointer to the application transmit data buffer */
	uint8_t *pRxBuffer;             /* Pointer to the application receive data buffer */
	uint32_t TxLen;                 /* Remaining number of frames/bytes to transmit */
	uint32_t RxLen;                 /* Remaining number of frames/bytes to receive */
	uint8_t TxBusyState;            /* Current transmitter state (USART_READY or USART_BUSY_IN_TX) */
	uint8_t RxBusyState;            /* Current receiver state (USART_READY or USART_BUSY_IN_RX) */
}USART_Handle_t;

/* Generic status flag return values */
#define FLAG_SET    1
#define FLAG_RESET  0


/* ============================================================================
 *                      USART Configuration Option Macros
 * ============================================================================
 */

/*
 * @USART_Mode
 * Possible options for USART_Mode
 */
#define USART_MODE_ONLY_TX   0  /* Transmitter enabled only (CR1->TE = 1) */
#define USART_MODE_ONLY_RX   1  /* Receiver enabled only (CR1->RE = 1) */
#define USART_MODE_TXRX      2  /* Both Transmitter and Receiver enabled */

/*
 * @USART_Baud
 * Possible options for USART_Baud (in bits per second)
 */
#define USART_STD_BAUD_1200     1200
#define USART_STD_BAUD_2400     2400
#define USART_STD_BAUD_9600     9600
#define USART_STD_BAUD_19200    19200
#define USART_STD_BAUD_38400    38400
#define USART_STD_BAUD_57600    57600
#define USART_STD_BAUD_115200   115200
#define USART_STD_BAUD_230400   230400
#define USART_STD_BAUD_460800   460800
#define USART_STD_BAUD_921600   921600
#define USART_STD_BAUD_2M       2000000
#define USART_STD_BAUD_3M       3000000


/*
 * @USART_ParityControl
 * Possible options for USART_ParityControl (CR1->PCE and CR1->PS)
 */
#define USART_PARITY_EN_ODD    2  /* Hardware parity enabled: Odd parity */
#define USART_PARITY_EN_EVEN   1  /* Hardware parity enabled: Even parity */
#define USART_PARITY_DISABLE   0  /* Hardware parity control disabled */

/*
 * @USART_WordLength
 * Possible options for USART_WordLength (CR1->M)
 */
#define USART_WORDLEN_8BITS    0  /* 1 Start bit, 8 Data bits, n Stop bits */
#define USART_WORDLEN_9BITS    1  /* 1 Start bit, 9 Data bits, n Stop bits */

/*
 * @USART_NoOfStopBits
 * Possible options for USART_NoOfStopBits (CR2->STOP[1:0])
 */
#define USART_STOPBITS_1       0  /* 1 Stop bit */
#define USART_STOPBITS_0_5     1  /* 0.5 Stop bit (not available for UART4 & UART5) */
#define USART_STOPBITS_2       2  /* 2 Stop bits */
#define USART_STOPBITS_1_5     3  /* 1.5 Stop bits (not available for UART4 & UART5) */

/*
 * @USART_HWFlowControl
 * Possible options for USART_HWFlowControl (CR3->CTSE and CR3->RTSE; not available on UART4/5)
 */
#define USART_HW_FLOW_CTRL_NONE     0  /* No hardware flow control */
#define USART_HW_FLOW_CTRL_CTS      1  /* Clear To Send (CTS) flow control enabled */
#define USART_HW_FLOW_CTRL_RTS      2  /* Request To Send (RTS) flow control enabled */
#define USART_HW_FLOW_CTRL_CTS_RTS  3  /* Both CTS and RTS hardware flow control enabled */

/* ============================================================================
 *                      Status Flag, State & Event Macros
 * ============================================================================
 */

/*
 * Status flag bit indices (matching USART_SR bit positions)
 */
#define USART_FLAG_PE    0  /* Parity error flag */
#define USART_FLAG_FE    1  /* Framing error flag */
#define USART_FLAG_NF    2  /* Noise detected flag */
#define USART_FLAG_ORE   3  /* Overrun error flag */
#define USART_FLAG_IDLE  4  /* IDLE line detected flag */
#define USART_FLAG_RXNE  5  /* Read data register not empty flag */
#define USART_FLAG_TC    6  /* Transmission complete flag */
#define USART_FLAG_TXE   7  /* Transmit data register empty flag */
#define USART_FLAG_LBD   8  /* LIN break detection flag */
#define USART_FLAG_CTS   9  /* CTS toggle/status flag */

/*
 * USART non-blocking application states (used by TxBusyState / RxBusyState)
 */
#define USART_READY       0  /* Peripheral channel is idle and ready */
#define USART_BUSY_IN_TX  1  /* Peripheral channel is busy transmitting via IT */
#define USART_BUSY_IN_RX  2  /* Peripheral channel is busy receiving via IT */


/*********************** USART Application Events ************************/

#define USART_EVENT_TX_CMPLT       0  /* Interrupt-driven transmission completed */
#define USART_EVENT_RX_CMPLT       1  /* Interrupt-driven reception completed */
#define USART_EVENT_CTS            2  /* CTS hardware flow-control transition detected */
#define USART_EVENT_IDLE           3  /* IDLE line detected on RX */
#define USART_EVENT_ORE            4  /* Overrun error detected during reception */

/*********************** USART Error Events *******************************/

#define USART_ERREVENT_FE          5  /* Framing error detected (multibuffer/EIE mode) */
#define USART_ERREVENT_NE          6  /* Noise error detected (multibuffer/EIE mode) */
#define USART_ERREVENT_ORE         7  /* Overrun error detected (multibuffer/EIE mode) */

/******************************************************************************************
 *                               APIs supported by this driver
 *         For more information about the APIs check function definitions
 ******************************************************************************************/
/*
 * Peripheral Clock setup
 */
void USART_PeriClockControl(USART_RegDef_t *pUSARTx, uint8_t EnorDi);

/*
 * Init and De-init
 */
void USART_Init(USART_Handle_t *pUSARTHandle);
void USART_DeInit(USART_RegDef_t *pUSARTx);

/*
 * Data Send and Receive (Blocking Polling and Non-Blocking Interrupt-Driven)
 */
void USART_SendData(USART_Handle_t *pUSARTHandle, uint8_t *pTxBuffer, uint32_t Len);
void USART_ReceiveData(USART_Handle_t *pUSARTHandle, uint8_t *pRxBuffer, uint32_t Len);
uint8_t USART_SendDataIT(USART_Handle_t *pUSARTHandle, uint8_t *pTxBuffer, uint32_t Len);
uint8_t USART_ReceiveDataIT(USART_Handle_t *pUSARTHandle, uint8_t *pRxBuffer, uint32_t Len);

/*
 * IRQ Configuration and ISR handling
 */
void USART_IRQInterruptConfig(uint8_t IRQNumber, uint8_t EnorDi);
void USART_IRQPriorityConfig(uint8_t IRQNumber, uint32_t IRQPriority);
void USART_IRQHandling(USART_Handle_t *pHandle);

/*
 * Other Peripheral Control APIs
 */
void USART_EnorDi(USART_RegDef_t *pUSARTx, uint8_t EnOrDi);
uint8_t USART_GetFlagStatus(USART_RegDef_t *pUSARTx, uint32_t FlagName);
void USART_ClearFlag(USART_RegDef_t *pUSARTx, uint16_t StatusFlagName);
void USART_SetBaudRate(USART_RegDef_t *pUSARTx, uint32_t BaudRate);

/*
 * Application callback
 */
void USART_ApplicationEventCallback(USART_Handle_t *pUSARTHandle, uint8_t AppEv);

#endif /* INC_STM32F407XX_USART_DRIVER_H_ */
