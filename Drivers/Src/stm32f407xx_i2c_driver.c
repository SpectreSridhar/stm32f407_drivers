/*
 * @file    stm32f407xx_i2c_driver.c
 * @brief   I2C peripheral driver source file for STM32F407xx MCUs
 *          (targeted for the STM32F407G-DISC1 discovery board).
 *          Supports blocking (polling) and interrupt-driven Master/Slave
 *          communication as well as I2C error interrupt handling.
 *
 *  Created on: Nov 15, 2026
 *      Author: Sridharan. S
 */

#include "stm32f407xx_i2c_driver.h"

/* ============================================================================
 *                       Private Helper Function Prototypes
 * ============================================================================
 */

static void I2C_GenerateStartCondition(I2C_RegDef_t *pI2Cx);
static void I2C_ExecuteAddressPhaseWrite(I2C_RegDef_t *pI2Cx, uint8_t SlaveAddr);
static void I2C_ClearADDRFlag(I2C_Handle_t *pI2CHandle);
static void I2C_GenerateStopCondition(I2C_RegDef_t *pI2Cx);
static void I2C_ExecuteAddressPhaseRead(I2C_RegDef_t *pI2Cx, uint8_t SlaveAddr);
static void I2C_MasterHandleTXEInterrupt(I2C_Handle_t *pI2CHandle);
static void I2C_MasterHandleRXNEInterrupt(I2C_Handle_t *pI2CHandle);

/* ============================================================================
 *                       Private Helper Function Definitions
 * ============================================================================
 */

/**
 * @brief   Generates an I2C START condition on the bus by setting the START bit
 *          in Control Register 1 (I2C_CR1).
 *
 * @param   pI2Cx  Base address of the I2C peripheral (I2C1, I2C2, or I2C3).
 *
 * @return  None
 */
static void I2C_GenerateStartCondition(I2C_RegDef_t *pI2Cx)
{
	pI2Cx->CR1 |= (1U << I2C_CR1_START);
}

/**
 * @brief   Sends the 7-bit slave address followed by the Write bit (R/nW = 0)
 *          into the I2C Data Register (I2C_DR).
 *
 * @param   pI2Cx      Base address of the I2C peripheral.
 * @param   SlaveAddr  7-bit slave device address.
 *
 * @return  None
 */
static void I2C_ExecuteAddressPhaseWrite(I2C_RegDef_t *pI2Cx, uint8_t SlaveAddr)
{
	SlaveAddr = (uint8_t)(SlaveAddr << 1);
	SlaveAddr &= ~(1U); /* SlaveAddr + R/nW = 0 (Write) */
	pI2Cx->DR = SlaveAddr;
}

/**
 * @brief   Clears the ADDR status flag via the hardware-mandated sequence
 *          (reading SR1 followed by reading SR2). In Master single-byte RX
 *          mode, disables ACK prior to clearing ADDR so NACK is sent on time.
 *
 * @param   pI2CHandle  Pointer to the I2C handle structure.
 *
 * @return  None
 */
static void I2C_ClearADDRFlag(I2C_Handle_t *pI2CHandle)
{
	uint32_t dummyRead;

	/* Check for device mode */
	if(pI2CHandle->pI2Cx->SR2 & (1U << I2C_SR2_MSL))
	{
		/* Device is in Master mode */
		if((pI2CHandle->TxRxState == I2C_BUSY_IN_RX) && (pI2CHandle->RxSize == 1))
		{
			/* First disable ACK before clearing ADDR for single-byte reception */
			pI2CHandle->pI2Cx->CR1 &= ~(1U << I2C_CR1_ACK);
		}
	}

	/* Clear the ADDR flag (read SR1, followed by read SR2) */
	dummyRead = pI2CHandle->pI2Cx->SR1;
	dummyRead = pI2CHandle->pI2Cx->SR2;
	(void)dummyRead;
}

/**
 * @brief   Generates an I2C STOP condition on the bus by setting the STOP bit
 *          in Control Register 1 (I2C_CR1).
 *
 * @param   pI2Cx  Base address of the I2C peripheral.
 *
 * @return  None
 */
static void I2C_GenerateStopCondition(I2C_RegDef_t *pI2Cx)
{
	pI2Cx->CR1 |= (1U << I2C_CR1_STOP);
}

/**
 * @brief   Sends the 7-bit slave address followed by the Read bit (R/nW = 1)
 *          into the I2C Data Register (I2C_DR).
 *
 * @param   pI2Cx      Base address of the I2C peripheral.
 * @param   SlaveAddr  7-bit slave device address.
 *
 * @return  None
 */
static void I2C_ExecuteAddressPhaseRead(I2C_RegDef_t *pI2Cx, uint8_t SlaveAddr)
{
	SlaveAddr = (uint8_t)(SlaveAddr << 1);
	SlaveAddr |= (1U); /* SlaveAddr + R/nW = 1 (Read) */
	pI2Cx->DR = SlaveAddr;
}

/* ============================================================================
 *                      I2C Peripheral Clock & Enable Control
 * ============================================================================
 */

/**
 * @brief   Enables or disables the APB1 peripheral clock for the given I2C port.
 *
 * @param   pI2Cx   Pointer to base address of I2Cx (I2C1, I2C2, or I2C3).
 * @param   EnorDi  Clock state: ENABLE (1) or DISABLE (0).
 *
 * @return  None
 */
void I2C_PeriClockControl(I2C_RegDef_t *pI2Cx, uint8_t EnorDi)
{
	if(EnorDi == ENABLE)
	{
		if(pI2Cx == I2C1)
		{
			I2C1_PCLK_EN();
		}
		else if(pI2Cx == I2C2)
		{
			I2C2_PCLK_EN();
		}
		else if(pI2Cx == I2C3)
		{
			I2C3_PCLK_EN();
		}
	}
	else
	{
		if(pI2Cx == I2C1)
		{
			I2C1_PCLK_DI();
		}
		else if(pI2Cx == I2C2)
		{
			I2C2_PCLK_DI();
		}
		else if(pI2Cx == I2C3)
		{
			I2C3_PCLK_DI();
		}
	}
}

/**
 * @brief   Enables or disables the I2C peripheral by setting or clearing the
 *          Peripheral Enable (PE) bit in I2C_CR1.
 *
 * @param   pI2Cx   Base address of the I2C peripheral.
 * @param   EnorDi  Peripheral state: ENABLE (1) or DISABLE (0).
 *
 * @return  None
 */
void I2C_EnorDi(I2C_RegDef_t *pI2Cx, uint8_t EnorDi)
{
	if(EnorDi == ENABLE)
	{
		pI2Cx->CR1 |= (1U << I2C_CR1_PE);
	}
	else
	{
		pI2Cx->CR1 &= ~(1U << I2C_CR1_PE);
	}
}

/* ============================================================================
 *                       I2C Initialization & De-Initialization
 * ============================================================================
 */

/**
 * @brief   Initializes the I2C peripheral with ACK control, APB1 input clock
 *          frequency (CR2->FREQ), own slave address (OAR1), clock control
 *          register (CCR) for Standard/Fast mode, and maximum rise time (TRISE).
 *
 * @param   pI2CHandle  Pointer to the I2C handle structure containing the
 *                      peripheral base address and configuration parameters.
 *
 * @return  None
 */
void I2C_Init(I2C_Handle_t *pI2CHandle)
{
	/* Enable peripheral clock */
	I2C_PeriClockControl(pI2CHandle->pI2Cx, ENABLE);

	uint32_t tempreg = 0;

	/* 1. Configure ACK Control bit (note: takes effect only when PE = 1) */
	if(pI2CHandle->I2C_Config.I2C_ACKControl == I2C_ACK_ENABLE)
	{
		pI2CHandle->pI2Cx->CR1 |= (1U << I2C_CR1_ACK);
	}
	else
	{
		pI2CHandle->pI2Cx->CR1 &= ~(1U << I2C_CR1_ACK);
	}

	/* 2. Configure FREQ field of CR2 (in MHz) */
	tempreg = RCC_GetPCLK1Value() / 1000000U;
	pI2CHandle->pI2Cx->CR2 = (tempreg & 0x3FU);

	/* 3. Program the device own 7-bit address in OAR1 */
	tempreg = 0;
	tempreg |= (uint32_t)pI2CHandle->I2C_Config.I2C_DeviceAddress << 1;
	tempreg |= (1U << 14); /* Bit 14 in OAR1 must always be kept at 1 by software */
	pI2CHandle->pI2Cx->OAR1 = tempreg;

	/* 4. CCR calculation */
	uint16_t ccr_value = 0;
	tempreg = 0;
	if(pI2CHandle->I2C_Config.I2C_SCLSpeed <= I2C_SCL_SPEED_SM)
	{
		/* Standard mode (Thigh = Tlow = CCR * Tpclk1) */
		ccr_value = (uint16_t)(RCC_GetPCLK1Value() / (2U * pI2CHandle->I2C_Config.I2C_SCLSpeed));
		tempreg |= (ccr_value & 0xFFFU);
	}
	else
	{
		/* Fast mode (Bit 15 = 1 selects Fm mode; Bit 14 selects Duty cycle) */
		tempreg |= (1U << I2C_CCR_FS);
		tempreg |= ((uint32_t)pI2CHandle->I2C_Config.I2C_FMDutyCycle << I2C_CCR_DUTY);
		if(pI2CHandle->I2C_Config.I2C_FMDutyCycle == I2C_FM_DUTY_2)
		{
			/* Duty = 0 (Tlow/Thigh = 2): Ttotal = 3 * CCR * Tpclk1 */
			ccr_value = (uint16_t)(RCC_GetPCLK1Value() / (3U * pI2CHandle->I2C_Config.I2C_SCLSpeed));
		}
		else
		{
			/* Duty = 1 (Tlow/Thigh = 16/9): Ttotal = 25 * CCR * Tpclk1 */
			ccr_value = (uint16_t)(RCC_GetPCLK1Value() / (25U * pI2CHandle->I2C_Config.I2C_SCLSpeed));
		}
		tempreg |= (ccr_value & 0xFFFU);
	}
	pI2CHandle->pI2Cx->CCR = tempreg;

	/* 5. TRISE Configuration */
	if(pI2CHandle->I2C_Config.I2C_SCLSpeed <= I2C_SCL_SPEED_SM)
	{
		/* Standard mode (max SCL rise time = 1000 ns) */
		tempreg = (RCC_GetPCLK1Value() / 1000000U) + 1U;
	}
	else
	{
		/* Fast mode (max SCL rise time = 300 ns) */
		tempreg = ((RCC_GetPCLK1Value() * 300U) / 1000000000U) + 1U;
	}

	pI2CHandle->pI2Cx->TRISE = (tempreg & 0x3FU);
}

/**
 * @brief   Resets all registers of the specified I2C peripheral to their
 *          default reset values by pulsing the corresponding bit in RCC_APB1RSTR.
 *
 * @param   pI2Cx  Base address of the I2C peripheral (I2C1, I2C2, or I2C3).
 *
 * @return  None
 */
void I2C_DeInit(I2C_RegDef_t *pI2Cx)
{
	if(pI2Cx == I2C1)
	{
		RCC->APB1RSTR |= (1U << 21);
		RCC->APB1RSTR &= ~(1U << 21);
	}
	else if(pI2Cx == I2C2)
	{
		RCC->APB1RSTR |= (1U << 22);
		RCC->APB1RSTR &= ~(1U << 22);
	}
	else if(pI2Cx == I2C3)
	{
		RCC->APB1RSTR |= (1U << 23);
		RCC->APB1RSTR &= ~(1U << 23);
	}
}

/* ============================================================================
 *                         Blocking (Polling) Master APIs
 * ============================================================================
 */

/**
 * @brief   Transmits data in Master mode using blocking (polling) execution.
 *
 * @param   pI2CHandle  Pointer to the I2C handle structure.
 * @param   pTxBuffer   Pointer to the transmit data buffer.
 * @param   Len         Number of bytes to transmit.
 * @param   SlaveAddr   7-bit target slave address.
 *
 * @return  None
 */
void I2C_MasterSendData(I2C_Handle_t *pI2CHandle, uint8_t *pTxBuffer, uint32_t Len, uint8_t SlaveAddr)
{
	/* 1. Generate Start Condition */
	I2C_GenerateStartCondition(pI2CHandle->pI2Cx);

	/* 2. Confirm that start generation is completed by checking the SB flag in SR1 */
	while(!(pI2CHandle->pI2Cx->SR1 & (1U << I2C_SR1_SB)));

	/* 3. Send the address of the slave with R/nW bit set to 0 (Write) */
	I2C_ExecuteAddressPhaseWrite(pI2CHandle->pI2Cx, SlaveAddr);

	/* 4. Confirm that address phase is completed by checking the ADDR flag in SR1 */
	while(!(pI2CHandle->pI2Cx->SR1 & (1U << I2C_SR1_ADDR)));

	/* 5. Clear the ADDR flag according to its software sequence */
	I2C_ClearADDRFlag(pI2CHandle);

	/* 6. Send the data until Len becomes 0 */
	while(Len > 0)
	{
		while(!(pI2CHandle->pI2Cx->SR1 & (1U << I2C_SR1_TXE))); /* Wait till TXE is set */
		pI2CHandle->pI2Cx->DR = *pTxBuffer;
		pTxBuffer++;
		Len--;
	}

	/* 7. Wait for TXE=1 and BTF=1 before generating the STOP condition */
	while(!(pI2CHandle->pI2Cx->SR1 & (1U << I2C_SR1_TXE)));
	while(!(pI2CHandle->pI2Cx->SR1 & (1U << I2C_SR1_BTF)));

	/* 8. Generate STOP condition (automatically clears BTF) */
	I2C_GenerateStopCondition(pI2CHandle->pI2Cx);
}

/**
 * @brief   Receives data in Master mode using blocking (polling) execution,
 *          handling both single-byte and multi-byte NACK/STOP sequencing.
 *
 * @param   pI2CHandle  Pointer to the I2C handle structure.
 * @param   pRxBuffer   Pointer to the receive data buffer.
 * @param   Len         Number of bytes to receive.
 * @param   SlaveAddr   7-bit target slave address.
 *
 * @return  None
 */
void I2C_MasterReceiveData(I2C_Handle_t *pI2CHandle, uint8_t *pRxBuffer, uint32_t Len, uint8_t SlaveAddr)
{
	/* 1. Generate the START condition */
	I2C_GenerateStartCondition(pI2CHandle->pI2Cx);

	/* 2. Confirm that start generation is completed by checking the SB flag in SR1 */
	while(!(pI2CHandle->pI2Cx->SR1 & (1U << I2C_SR1_SB)));

	/* 3. Send the address of the slave with R/nW bit set to 1 (Read) */
	I2C_ExecuteAddressPhaseRead(pI2CHandle->pI2Cx, SlaveAddr);

	/* 4. Wait until address phase is completed by checking the ADDR flag in SR1 */
	while(!(pI2CHandle->pI2Cx->SR1 & (1U << I2C_SR1_ADDR)));

	/* Procedure to read only 1 byte from slave */
	if(Len == 1)
	{
		/* Disable Acking */
		pI2CHandle->pI2Cx->CR1 &= ~(1U << I2C_CR1_ACK);

		/* Clear the ADDR flag */
		I2C_ClearADDRFlag(pI2CHandle);

		/* Wait until RXNE becomes 1 */
		while(!(pI2CHandle->pI2Cx->SR1 & (1U << I2C_SR1_RXNE)));

		/* Generate STOP condition */
		I2C_GenerateStopCondition(pI2CHandle->pI2Cx);

		/* Read data into buffer */
		*pRxBuffer = (uint8_t)pI2CHandle->pI2Cx->DR;
	}

	/* Procedure to read data from slave when Len > 1 */
	if(Len > 1)
	{
		/* Clear the ADDR flag */
		I2C_ClearADDRFlag(pI2CHandle);

		/* Read the data until Len becomes zero */
		for(uint32_t i = Len; i > 0; i--)
		{
			/* Wait until RXNE becomes 1 */
			while(!(pI2CHandle->pI2Cx->SR1 & (1U << I2C_SR1_RXNE)));

			if(i == 2) /* If last 2 bytes are remaining */
			{
				/* Clear the ACK bit */
				pI2CHandle->pI2Cx->CR1 &= ~(1U << I2C_CR1_ACK);

				/* Generate STOP condition */
				I2C_GenerateStopCondition(pI2CHandle->pI2Cx);
			}

			/* Read the data from data register into buffer */
			*pRxBuffer = (uint8_t)pI2CHandle->pI2Cx->DR;

			/* Increment the buffer address */
			pRxBuffer++;
		}
	}

	/* Re-enable ACKing (if AckControl is enabled in I2C_Config) */
	if(pI2CHandle->I2C_Config.I2C_ACKControl == I2C_ACK_ENABLE)
	{
		pI2CHandle->pI2Cx->CR1 |= (1U << I2C_CR1_ACK);
	}
}

/* ============================================================================
 *                      Non-Blocking (Interrupt-Driven) Master APIs
 * ============================================================================
 */

/**
 * @brief   Initiates a non-blocking (interrupt-driven) I2C Master transmit
 *          operation by storing transfer state in the handle, generating START,
 *          and enabling buffer, event, and error interrupts.
 *
 * @param   pI2CHandle  Pointer to the I2C handle structure.
 * @param   pTxBuffer   Pointer to the transmit data buffer.
 * @param   Len         Number of bytes to transmit.
 * @param   SlaveAddr   7-bit target slave address.
 * @param   Sr          Repeated START control flag (I2C_ENABLE_SR / I2C_DISABLE_SR).
 *
 * @return  uint8_t     Previous I2C bus/application state (I2C_READY,
 *                      I2C_BUSY_IN_TX, or I2C_BUSY_IN_RX).
 */
uint8_t I2C_MasterSendDataIT(I2C_Handle_t *pI2CHandle, uint8_t *pTxBuffer, uint32_t Len, uint8_t SlaveAddr, uint8_t Sr)
{
	uint8_t busystate = pI2CHandle->TxRxState;

	if((busystate != I2C_BUSY_IN_TX) && (busystate != I2C_BUSY_IN_RX))
	{
		pI2CHandle->pTxBuffer = pTxBuffer;
		pI2CHandle->TxLen = Len;
		pI2CHandle->TxRxState = I2C_BUSY_IN_TX;
		pI2CHandle->DevAddr = SlaveAddr;
		pI2CHandle->Sr = Sr;

		/* Generate START Condition */
		I2C_GenerateStartCondition(pI2CHandle->pI2Cx);

		/* Enable ITBUFEN, ITEVFEN, and ITERREN Control Bits */
		pI2CHandle->pI2Cx->CR2 |= (1U << I2C_CR2_ITBUFEN);
		pI2CHandle->pI2Cx->CR2 |= (1U << I2C_CR2_ITEVFEN);
		pI2CHandle->pI2Cx->CR2 |= (1U << I2C_CR2_ITERREN);
	}

	return busystate;
}

/**
 * @brief   Initiates a non-blocking (interrupt-driven) I2C Master receive
 *          operation by storing transfer state in the handle, generating START,
 *          and enabling buffer, event, and error interrupts.
 *
 * @param   pI2CHandle  Pointer to the I2C handle structure.
 * @param   pRxBuffer   Pointer to the receive data buffer.
 * @param   Len         Number of bytes to receive.
 * @param   SlaveAddr   7-bit target slave address.
 * @param   Sr          Repeated START control flag (I2C_ENABLE_SR / I2C_DISABLE_SR).
 *
 * @return  uint8_t     Previous I2C bus/application state (I2C_READY,
 *                      I2C_BUSY_IN_TX, or I2C_BUSY_IN_RX).
 */
uint8_t I2C_MasterReceiveDataIT(I2C_Handle_t *pI2CHandle, uint8_t *pRxBuffer, uint32_t Len, uint8_t SlaveAddr, uint8_t Sr)
{
	uint8_t busystate = pI2CHandle->TxRxState;

	if((busystate != I2C_BUSY_IN_TX) && (busystate != I2C_BUSY_IN_RX))
	{
		pI2CHandle->pRxBuffer = pRxBuffer;
		pI2CHandle->RxLen = Len;
		pI2CHandle->TxRxState = I2C_BUSY_IN_RX;
		pI2CHandle->RxSize = Len; /* RxSize is used in the ISR code to manage data reception */
		pI2CHandle->DevAddr = SlaveAddr;
		pI2CHandle->Sr = Sr;

		/* Generate START Condition */
		I2C_GenerateStartCondition(pI2CHandle->pI2Cx);

		/* Enable ITBUFEN, ITEVFEN, and ITERREN Control Bits */
		pI2CHandle->pI2Cx->CR2 |= (1U << I2C_CR2_ITBUFEN);
		pI2CHandle->pI2Cx->CR2 |= (1U << I2C_CR2_ITEVFEN);
		pI2CHandle->pI2Cx->CR2 |= (1U << I2C_CR2_ITERREN);
	}

	return busystate;
}

/* ============================================================================
 *                      NVIC Configuration & Stream Closure APIs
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
void I2C_IRQConfig(uint8_t IRQNumber, uint8_t EnorDi)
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
			*(NVIC_ISER2_BASE_ADDR) |= (1U << (IRQNumber % 64));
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
			*(NVIC_ICER2_BASE_ADDR) |= (1U << (IRQNumber % 64));
		}
	}
}

/**
 * @brief   Configures the interrupt priority for a given I2C IRQ number in the
 *          NVIC Interrupt Priority Registers (IPR).
 *
 * @param   IRQNumber    IRQ position number.
 * @param   IRQPriority  Priority value (0 to 15 on STM32F4).
 *
 * @return  None
 */
void I2C_IT_PriorityConfig(uint8_t IRQNumber, uint32_t IRQPriority)
{
	uint8_t irqx = IRQNumber / 4;
	uint8_t position = IRQNumber % 4;
	uint8_t shift = (position * 8) + (8 - NO_OF_PR_IMPLEMENTED);

	uint32_t *pPriorityReg = NVIC_PR_BASE_ADDR + irqx;
	*pPriorityReg &= ~(0xFFU << (position * 8));
	*pPriorityReg |= (IRQPriority << shift);
}

/**
 * @brief   Closes an active interrupt-driven I2C reception by disabling
 *          ITBUFEN and ITEVFEN, resetting handle RX state fields, and
 *          re-enabling ACK if configured.
 *
 * @param   pI2CHandle  Pointer to the I2C handle structure.
 *
 * @return  None
 */
void I2C_CloseReceiveData(I2C_Handle_t *pI2CHandle)
{
	/* Disable ITBUFEN and ITEVFEN Control Bits */
	pI2CHandle->pI2Cx->CR2 &= ~(1U << I2C_CR2_ITBUFEN);
	pI2CHandle->pI2Cx->CR2 &= ~(1U << I2C_CR2_ITEVFEN);

	pI2CHandle->TxRxState = I2C_READY;
	pI2CHandle->pRxBuffer = NULL;
	pI2CHandle->RxLen = 0;
	pI2CHandle->RxSize = 0;

	if(pI2CHandle->I2C_Config.I2C_ACKControl == I2C_ACK_ENABLE)
	{
		pI2CHandle->pI2Cx->CR1 |= (1U << I2C_CR1_ACK);
	}
}

/**
 * @brief   Closes an active interrupt-driven I2C transmission by disabling
 *          ITBUFEN and ITEVFEN and resetting handle TX state fields.
 *
 * @param   pI2CHandle  Pointer to the I2C handle structure.
 *
 * @return  None
 */
void I2C_CloseSendData(I2C_Handle_t *pI2CHandle)
{
	/* Disable ITBUFEN and ITEVFEN Control Bits */
	pI2CHandle->pI2Cx->CR2 &= ~(1U << I2C_CR2_ITBUFEN);
	pI2CHandle->pI2Cx->CR2 &= ~(1U << I2C_CR2_ITEVFEN);

	pI2CHandle->TxRxState = I2C_READY;
	pI2CHandle->pTxBuffer = NULL;
	pI2CHandle->TxLen = 0;
}

/* ============================================================================
 *                      Private ISR Data Transfer Helpers
 * ============================================================================
 */

/**
 * @brief   Handles the TXE interrupt in Master transmitter mode by writing
 *          the next byte from pTxBuffer into DR and updating length/pointer.
 *
 * @param   pI2CHandle  Pointer to the I2C handle structure.
 *
 * @return  None
 */
static void I2C_MasterHandleTXEInterrupt(I2C_Handle_t *pI2CHandle)
{
	if(pI2CHandle->TxLen > 0)
	{
		/* 1. Load the data into DR */
		pI2CHandle->pI2Cx->DR = *(pI2CHandle->pTxBuffer);

		/* 2. Decrement TxLen */
		pI2CHandle->TxLen--;

		/* 3. Increment the buffer address */
		pI2CHandle->pTxBuffer++;
	}
}

/**
 * @brief   Handles the RXNE interrupt in Master receiver mode by reading DR,
 *          managing NACK/STOP sequencing for the final byte(s), closing RX,
 *          and invoking the application completion callback when RxLen reaches 0.
 *
 * @param   pI2CHandle  Pointer to the I2C handle structure.
 *
 * @return  None
 */
static void I2C_MasterHandleRXNEInterrupt(I2C_Handle_t *pI2CHandle)
{
	if(pI2CHandle->RxSize == 1)
	{
		*pI2CHandle->pRxBuffer = (uint8_t)pI2CHandle->pI2Cx->DR;
		pI2CHandle->RxLen--;
	}

	if(pI2CHandle->RxSize > 1)
	{
		if(pI2CHandle->RxLen == 2)
		{
			/* Clear the ACK bit before reading the second-to-last byte */
			pI2CHandle->pI2Cx->CR1 &= ~(1U << I2C_CR1_ACK);
		}

		/* Read DR */
		*pI2CHandle->pRxBuffer = (uint8_t)pI2CHandle->pI2Cx->DR;
		pI2CHandle->pRxBuffer++;
		pI2CHandle->RxLen--;
	}

	if(pI2CHandle->RxLen == 0)
	{
		/* 1. Generate the STOP condition if Repeated Start is disabled */
		if(pI2CHandle->Sr == I2C_DISABLE_SR)
		{
			I2C_GenerateStopCondition(pI2CHandle->pI2Cx);
		}

		/* 2. Close the I2C RX stream */
		I2C_CloseReceiveData(pI2CHandle);

		/* 3. Notify the application */
		I2C_ApplicationEventCallback(pI2CHandle, I2C_EV_RX_CMPLT);
	}
}

/* ============================================================================
 *                          Slave Data Read / Write APIs
 * ============================================================================
 */

/**
 * @brief   Writes a single byte into I2C_DR in Slave transmitter mode.
 *
 * @param   pI2Cx  Base address of the I2C peripheral.
 * @param   data   Byte to transmit to the master.
 *
 * @return  None
 */
void I2C_SlaveSendData(I2C_RegDef_t *pI2Cx, uint8_t data)
{
	pI2Cx->DR = data;
}

/**
 * @brief   Reads a single received byte from I2C_DR in Slave receiver mode.
 *
 * @param   pI2Cx    Base address of the I2C peripheral.
 *
 * @return  uint8_t  Received byte from the master.
 */
uint8_t I2C_SlaveReceiveData(I2C_RegDef_t *pI2Cx)
{
	return (uint8_t)pI2Cx->DR;
}

/* ============================================================================
 *                      I2C Event and Error Interrupt Handlers
 * ============================================================================
 */

/**
 * @brief   Central I2C Event Interrupt Service Routine handler covering SB,
 *          ADDR, BTF, STOPF, TXE, and RXNE events for both Master and Slave modes.
 *
 * @param   pI2CHandle  Pointer to the I2C handle structure.
 *
 * @return  None
 */
void I2C_EV_IRQHandling(I2C_Handle_t *pI2CHandle)
{
	uint32_t temp1, temp2, temp3;

	temp1 = pI2CHandle->pI2Cx->CR2 & (1U << I2C_CR2_ITEVFEN);
	temp2 = pI2CHandle->pI2Cx->CR2 & (1U << I2C_CR2_ITBUFEN);

	/* 1. Handle interrupt generated by SB event (Master mode only) */
	temp3 = pI2CHandle->pI2Cx->SR1 & (1U << I2C_SR1_SB);
	if(temp1 && temp3)
	{
		if(pI2CHandle->TxRxState == I2C_BUSY_IN_TX)
		{
			I2C_ExecuteAddressPhaseWrite(pI2CHandle->pI2Cx, pI2CHandle->DevAddr);
		}
		else if(pI2CHandle->TxRxState == I2C_BUSY_IN_RX)
		{
			I2C_ExecuteAddressPhaseRead(pI2CHandle->pI2Cx, pI2CHandle->DevAddr);
		}
	}

	/* 2. Handle interrupt generated by ADDR event (Master: address sent; Slave: address matched) */
	temp3 = pI2CHandle->pI2Cx->SR1 & (1U << I2C_SR1_ADDR);
	if(temp1 && temp3)
	{
		I2C_ClearADDRFlag(pI2CHandle);
	}

	/* 3. Handle interrupt generated by BTF (Byte Transfer Finished) event */
	temp3 = pI2CHandle->pI2Cx->SR1 & (1U << I2C_SR1_BTF);
	if(temp1 && temp3)
	{
		if(pI2CHandle->TxRxState == I2C_BUSY_IN_TX)
		{
			if(pI2CHandle->pI2Cx->SR1 & (1U << I2C_SR1_TXE))
			{
				if(pI2CHandle->TxLen == 0)
				{
					/* 1. Generate the STOP condition */
					if(pI2CHandle->Sr == I2C_DISABLE_SR)
					{
						I2C_GenerateStopCondition(pI2CHandle->pI2Cx);
					}

					/* 2. Reset all member elements of the handle structure */
					I2C_CloseSendData(pI2CHandle);

					/* 3. Notify the application about transmission completion */
					I2C_ApplicationEventCallback(pI2CHandle, I2C_EV_TX_CMPLT);
				}
			}
		}
		else if(pI2CHandle->TxRxState == I2C_BUSY_IN_RX)
		{
			;
		}
	}

	/* 4. Handle interrupt generated by STOPF event (Slave mode only) */
	temp3 = pI2CHandle->pI2Cx->SR1 & (1U << I2C_SR1_STOPF);
	if(temp1 && temp3)
	{
		/* Clear STOPF: 1) read SR1, 2) write to CR1 */
		volatile uint32_t temp = pI2CHandle->pI2Cx->SR1;
		(void)temp;
		pI2CHandle->pI2Cx->CR1 |= 0x0000U;

		/* Notify the application that STOP is detected */
		I2C_ApplicationEventCallback(pI2CHandle, I2C_EV_STOP);
	}

	/* 5. Handle interrupt generated by TXE event */
	temp3 = pI2CHandle->pI2Cx->SR1 & (1U << I2C_SR1_TXE);
	if(temp1 && temp2 && temp3)
	{
		if(pI2CHandle->pI2Cx->SR2 & (1U << I2C_SR2_MSL))
		{
			/* Master mode */
			if(pI2CHandle->TxRxState == I2C_BUSY_IN_TX)
			{
				I2C_MasterHandleTXEInterrupt(pI2CHandle);
			}
		}
		else
		{
			/* Slave mode: ensure device is in transmitter mode */
			if(pI2CHandle->pI2Cx->SR2 & (1U << I2C_SR2_TRA))
			{
				I2C_ApplicationEventCallback(pI2CHandle, I2C_EV_DATA_REQ);
			}
		}
	}

	/* 6. Handle interrupt generated by RXNE event */
	temp3 = pI2CHandle->pI2Cx->SR1 & (1U << I2C_SR1_RXNE);
	if(temp1 && temp2 && temp3)
	{
		if(pI2CHandle->pI2Cx->SR2 & (1U << I2C_SR2_MSL))
		{
			/* Master mode */
			if(pI2CHandle->TxRxState == I2C_BUSY_IN_RX)
			{
				I2C_MasterHandleRXNEInterrupt(pI2CHandle);
			}
		}
		else
		{
			/* Slave mode: ensure device is in receiver mode */
			if(!(pI2CHandle->pI2Cx->SR2 & (1U << I2C_SR2_TRA)))
			{
				I2C_ApplicationEventCallback(pI2CHandle, I2C_EV_DATA_RCV);
			}
		}
	}
}

/**
 * @brief   Central I2C Error Interrupt Service Routine handler covering Bus Error
 *          (BERR), Arbitration Lost (ARLO), ACK Failure (AF), Overrun/Underrun
 *          (OVR), and Timeout (TIMEOUT) flags in SR1.
 *
 * @param   pI2CHandle  Pointer to the I2C handle structure.
 *
 * @return  None
 */
void I2C_ER_IRQHandling(I2C_Handle_t *pI2CHandle)
{
	uint32_t temp1, temp2;

	/* Check ITERREN control bit in CR2 */
	temp2 = pI2CHandle->pI2Cx->CR2 & (1U << I2C_CR2_ITERREN);

	if(temp2)
	{
		/* Check Bus Error */
		temp1 = pI2CHandle->pI2Cx->SR1 & (1U << I2C_SR1_BERR);
		if(temp1)
		{
			pI2CHandle->pI2Cx->SR1 &= ~(1U << I2C_SR1_BERR);
			I2C_ApplicationEventCallback(pI2CHandle, I2C_ERROR_BERR);
		}

		/* Check Arbitration Lost Error */
		temp1 = pI2CHandle->pI2Cx->SR1 & (1U << I2C_SR1_ARLO);
		if(temp1)
		{
			pI2CHandle->pI2Cx->SR1 &= ~(1U << I2C_SR1_ARLO);
			I2C_ApplicationEventCallback(pI2CHandle, I2C_ERROR_ARLO);
		}

		/* Check ACK Failure Error */
		temp1 = pI2CHandle->pI2Cx->SR1 & (1U << I2C_SR1_AF);
		if(temp1)
		{
			pI2CHandle->pI2Cx->SR1 &= ~(1U << I2C_SR1_AF);

			if(pI2CHandle->TxRxState == I2C_BUSY_IN_TX)
			{
				I2C_CloseSendData(pI2CHandle);
				I2C_GenerateStopCondition(pI2CHandle->pI2Cx);
			}

			I2C_ApplicationEventCallback(pI2CHandle, I2C_ERROR_AF);
		}

		/* Check Overrun/Underrun Error */
		temp1 = pI2CHandle->pI2Cx->SR1 & (1U << I2C_SR1_OVR);
		if(temp1)
		{
			pI2CHandle->pI2Cx->SR1 &= ~(1U << I2C_SR1_OVR);
			I2C_ApplicationEventCallback(pI2CHandle, I2C_ERROR_OVR);
		}

		/* Check Timeout Error */
		temp1 = pI2CHandle->pI2Cx->SR1 & (1U << I2C_SR1_TIMEOUT);
		if(temp1)
		{
			pI2CHandle->pI2Cx->SR1 &= ~(1U << I2C_SR1_TIMEOUT);
			I2C_ApplicationEventCallback(pI2CHandle, I2C_ERROR_TIMEOUT);
		}
	}
}

/**
 * @brief   Enables or disables I2C acknowledgment by setting or clearing
 *          the ACK bit in Control Register 1 (I2C_CR1).
 *
 * @param   pI2Cx   Base address of the I2C peripheral.
 * @param   EnorDi  ACK state: I2C_ACK_ENABLE or I2C_ACK_DISABLE.
 *
 * @return  None
 */
void I2C_ManageAcking(I2C_RegDef_t *pI2Cx, uint8_t EnorDi)
{
	if(EnorDi == I2C_ACK_ENABLE)
	{
		pI2Cx->CR1 |= (1U << I2C_CR1_ACK);
	}
	else
	{
		pI2Cx->CR1 &= ~(1U << I2C_CR1_ACK);
	}
}

/**
 * @brief   Weak default callback invoked by I2C event/error ISRs.
 *          Override in user application code to handle I2C events.
 */
__attribute__((weak)) void I2C_ApplicationEventCallback(I2C_Handle_t *pI2CHandle, uint8_t Appev)
{
	(void)pI2CHandle;
	(void)Appev;
}
