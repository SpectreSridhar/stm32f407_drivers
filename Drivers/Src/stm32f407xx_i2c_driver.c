
#include "stm32f407xx_i2c_driver.h"
#include "stm32f407xx.h"


static void I2C_GenerateStartCondition(I2C_RegDef_t *pI2Cx);
static void I2C_ExecuteAddressPhaseWrite(I2C_RegDef_t *pI2Cx, uint8_t SlaveAddr);
static void I2C_ClearADDRFlag(I2C_Handle_t *pI2CHandle);
static void I2C_GenerateStopCondition(I2C_RegDef_t *pI2Cx);
static void I2C_ExecuteAddressPhaseRead(I2C_RegDef_t *pI2Cx, uint8_t SlaveAddr);
static void I2C_MasterHandleTXEInterrupt(I2C_Handle_t *pI2CHandle);
static void I2C_MasterHandleRXNEInterrupt(I2C_Handle_t *pI2CHandle);


static void I2C_GenerateStartCondition(I2C_RegDef_t *pI2Cx){
	pI2Cx ->CR1 |= (1<<I2C_CR1_START);

}

static void I2C_ExecuteAddressPhaseWrite(I2C_RegDef_t *pI2Cx, uint8_t SlaveAddr){
	SlaveAddr = SlaveAddr <<1;
	SlaveAddr &= ~(1); //Slave address is now SlaveAddr + r/nw
	pI2Cx->DR = SlaveAddr;
}

static void I2C_ClearADDRFlag(I2C_Handle_t *pI2CHandle)
{
	//check for device mode
	if(pI2CHandle->pI2Cx->SR2 & (1 << I2C_SR2_MSL)){
		if(pI2CHandle->RxSize == 1){
			//first disable the ack
			pI2CHandle->pI2Cx->CR1 &= ~(1<<10);

			//clear the ADDR flag (read SR1, read SR2)
			uint32_t dummyRead = pI2CHandle->pI2Cx->SR1;
			dummyRead = pI2CHandle->pI2Cx->SR2;
			(void)dummyRead;

		}
		else{
			//clear the ADDR flag (read SR1, read SR2)
			uint32_t dummyRead = pI2CHandle->pI2Cx->SR1;
			dummyRead = pI2CHandle->pI2Cx->SR2;
			(void)dummyRead;
		}
	}
	else{
		//clear the ADDR flag (read SR1, read SR2)
		uint32_t dummyRead = pI2CHandle->pI2Cx->SR1;
		dummyRead = pI2CHandle->pI2Cx->SR2;
		(void)dummyRead;
	}


}





static void I2C_GenerateStopCondition(I2C_RegDef_t *pI2Cx)
{
	pI2Cx->CR1 |= ( 1 << I2C_CR1_STOP);
}


static void I2C_ExecuteAddressPhaseRead(I2C_RegDef_t *pI2Cx, uint8_t SlaveAddr){
	SlaveAddr = SlaveAddr <<1;
	SlaveAddr |= (1); //Slave address is now SlaveAddr + r/nw
	pI2Cx->DR = SlaveAddr;
}

/*======
 * I2C Peripheral clock setup
 */

/**
 * @brief  enables and disables clock for various I2C
 *
 *
 * @param  pI2Cx- pointer to base address of I2Cx
 * @param  EnorDi enable or disable
 *
 * @return None
 */

void I2C_PeriClockControl(I2C_RegDef_t *pI2Cx, uint8_t EnorDi){
	if(EnorDi== ENABLE){
			if(pI2Cx==I2C1){
			I2C1_PCLK_EN();
			}
			else if(pI2Cx== I2C2){
				I2C2_PCLK_EN();
			}
			else if(pI2Cx==I2C3){
				I2C3_PCLK_EN();
			}
		}
		else{
			if(pI2Cx==I2C1){
			I2C1_PCLK_DI();
			}
			else if(pI2Cx== I2C2){
				I2C2_PCLK_DI();
			}
			else if(pI2Cx==I2C3){
				I2C3_PCLK_DI();
			}
		}
}


void I2C_EnorDi(I2C_RegDef_t *pI2Cx, uint8_t EnorDi){
	if(EnorDi == ENABLE){
		pI2Cx->CR1 |= (1 << I2C_CR1_PE);
	}
	else{
		pI2Cx->CR1 &= ~(1<<0);
	}
}




/**********************************
 * I2C Init
 * *******************************
 */

void I2C_Init(I2C_Handle_t *pI2CHandle)
{

	uint32_t tempreg =0;
	//ACK Control bit
	tempreg |= (pI2CHandle-> I2C_Config.I2C_ACKControl << 10);

	//FREQ field of CR2
	tempreg = 0;
	tempreg = RCC_GetPCLK1Value()/100000U;
	pI2CHandle ->pI2Cx->CR2 = (tempreg & 0x3F);

	//program the device own address
	tempreg |= pI2CHandle -> I2C_Config.I2C_DeviceAddress << 1;
	tempreg |= (1<<14);
	pI2CHandle ->pI2Cx-> OAR1 = tempreg;

	//CCR calculation
	//CCR calculations
	uint16_t ccr_value = 0;
	tempreg = 0;
	if(pI2CHandle->I2C_Config.I2C_SCLSpeed <= I2C_SCL_SPEED_SM)
	{
		//mode is standard mode
		ccr_value = (RCC_GetPCLK1Value() / ( 2 * pI2CHandle->I2C_Config.I2C_SCLSpeed ) );
		tempreg |= (ccr_value & 0xFFF);
	}else
	{
		//mode is fast mode
		tempreg |= ( 1 << 15);
		tempreg |= (pI2CHandle->I2C_Config.I2C_FMDutyCycle << 14);
		if(pI2CHandle->I2C_Config.I2C_FMDutyCycle == I2C_FM_DUTY_2)
		{
			ccr_value = (RCC_GetPCLK1Value() / ( 3 * pI2CHandle->I2C_Config.I2C_SCLSpeed ) );
		}else
		{
			ccr_value = (RCC_GetPCLK1Value() / ( 25 * pI2CHandle->I2C_Config.I2C_SCLSpeed ) );
		}
		tempreg |= (ccr_value & 0xFFF);
	}
	pI2CHandle-> pI2Cx->CCR = tempreg;

	//TRISE Configuration
	if(pI2CHandle -> I2C_Config.I2C_SCLSpeed <= I2C_SCL_SPEED_SM){
		//mode is standard
		tempreg= (RCC_GetPCLK1Value()/100000U)+1;
	}
	else{
		tempreg = ((RCC_GetPCLK1Value()*300)/100000U)+1;
	}

	pI2CHandle-> pI2Cx->TRISE = (tempreg & 0x3F);

}



/**********************************
 * I2C DeInit
 * *******************************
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


/********************************************************************************************
 * I2C Master send data
 * ******************************************************************************************
 */


void I2C_MasterSendData(I2C_Handle_t *pI2CHandle, uint8_t *pTxBuffer, uint32_t Len, uint8_t SlaveAddr){

	//1. Generate Start Condition
	I2C_GenerateStartCondition(pI2CHandle->pI2Cx);

	//2. cofirm that start generation is completed by checking the SB flag in the SR1
	//Note: Until SB is cleared SCL will be stretched (pulled to LOW)
	while(!(pI2CHandle->pI2Cx->SR1 & 0x1));

	//3. Send the address of the slave with r/nw bit set to 0 (total 8 bits)
	I2C_ExecuteAddressPhaseWrite(pI2CHandle->pI2Cx, SlaveAddr);

	//4. Confirm that address phase is completed by checking the ADDR flag in the SR1
	while(!(pI2CHandle->pI2Cx->SR1& (1<<1)));

	//5. clear the ADDR flag according to its software sequence
	//   Note: Until ADDR is cleared SCL will be stretched (pulled to LOW)
	I2C_ClearADDRFlag(pI2CHandle);

	//6. send the data until len becomes 0
	while(Len > 0)
	{
		while(!(pI2CHandle->pI2Cx->SR1 & (1U << 7)));//Wait till TXE is set
		pI2CHandle->pI2Cx->DR = *pTxBuffer;
		pTxBuffer++;
		Len--;
	}

	//7. when Len becomes zero wait for TXE=1 and BTF=1 before generating the STOP condition
	//   Note: TXE=1 , BTF=1 , means that both SR and DR are empty and next transmission should begin
	//   when BTF=1 SCL will be stretched (pulled to LOW)

	while(!(pI2CHandle->pI2Cx->SR1 & (1U << 7)));  // TXE

	while(!(pI2CHandle->pI2Cx->SR1 & (1U << 2)));  // BTF

	//8. Generate STOP condition and master need not to wait for the completion of stop condition.
	//   Note: generating STOP, automatically clears the BTF
	I2C_GenerateStopCondition(pI2CHandle->pI2Cx);
}


/********************************************************************************************
 * I2C Master Receive data
 * ******************************************************************************************
 */

void I2C_MasterReceiveData(I2C_Handle_t *pI2CHandle, uint8_t *pRxBuffer, uint8_t Len, uint8_t SlaveAddr)
{

	//1. Generate the START condition
	I2C_GenerateStartCondition(pI2CHandle->pI2Cx);

	//2. confirm that start generation is completed by checking the SB flag in the SR1
	//   Note: Until SB is cleared SCL will be stretched (pulled to LOW)
	while(!(pI2CHandle->pI2Cx->SR1 & 0x1));

	//3. Send the address of the slave with r/nw bit set to R(1) (total 8 bits )
	I2C_ExecuteAddressPhaseRead(pI2CHandle->pI2Cx, SlaveAddr);

	//4. wait until address phase is completed by checking the ADDR flag in the SR1
	while(!(pI2CHandle->pI2Cx->SR1& (1<<1)));

	//procedure to read only 1 byte from slave
	if(Len == 1)
	{
		//Disable Acking
		pI2CHandle->pI2Cx->CR1 &= ~(1<<10);

		//clear the ADDR flag
		I2C_ClearADDRFlag(pI2CHandle);

		//wait until RXNE becomes 1
		while(!(pI2CHandle->pI2Cx->SR1 & (1<<6)));


		//generate STOP condition (if repeated start is disabled)
		I2C_GenerateStopCondition(pI2CHandle->pI2Cx);

		//read data in to buffer
		*pRxBuffer = pI2CHandle->pI2Cx->DR;

	}


	//procedure to read data from slave when Len > 1
	if(Len > 1)
	{
		//clear the ADDR flag
		I2C_ClearADDRFlag(pI2CHandle);

		//read the data until Len becomes zero
		for ( uint32_t i = Len ; i > 0 ; i--)
		{
			//wait until RXNE becomes 1
			while(!(pI2CHandle->pI2Cx->SR1 & (1<<6)));

			if(i == 2) //if last 2 bytes are remaining
			{
				//clear the ack bit
				pI2CHandle->pI2Cx->CR1 &= ~(1<<10);

				//generate STOP condition (if repeated start is disabled)
				I2C_GenerateStopCondition(pI2CHandle->pI2Cx);

			}

			//read the data from data register in to buffer
			*pRxBuffer = pI2CHandle->pI2Cx->DR;

			//increment the buffer address
			pRxBuffer++;
		}

	}

	//re-enable ACKing (if AckControl is enabled in I2C_Config)
	if(pI2CHandle->I2C_Config.I2C_ACKControl == 1){
		pI2CHandle->pI2Cx->CR1 |= (1<<10);
	}
}


/*********************************************************************
 * @fn      		  - I2C_MasterSendDataIT
 *
 * @brief             -
 *
 * @param[in]         -
 * @param[in]         -
 * @param[in]         -
 *
 * @return            -
 *
 * @Note              -  Complete the below code . Also include the function prototype in header file

 */
uint8_t I2C_MasterSendDataIT(I2C_Handle_t *pI2CHandle, uint8_t *pTxBuffer, uint32_t Len, uint8_t SlaveAddr, uint8_t Sr)
{

	uint8_t busystate = pI2CHandle->TxRxState ;

	if( (busystate != I2C_BUSY_IN_TX) && (busystate != I2C_BUSY_IN_RX))
	{
		pI2CHandle->pTxBuffer = pTxBuffer;
		pI2CHandle->TxLen = Len;
		pI2CHandle->TxRxState = I2C_BUSY_IN_TX;
		pI2CHandle->DevAddr = SlaveAddr;
		pI2CHandle->Sr = Sr;

		//Implement code to Generate START Condition
		I2C_GenerateStartCondition(pI2CHandle->pI2Cx);

		//Implement the code to enable ITBUFEN Control Bit
		pI2CHandle->pI2Cx->CR2 |= ( 1 << I2C_CR2_ITBUFEN);

		//Implement the code to enable ITEVFEN Control Bit
		pI2CHandle->pI2Cx->CR2 |= ( 1 << I2C_CR2_ITEVFEN);

		//Implement the code to enable ITERREN Control Bit
		pI2CHandle->pI2Cx->CR2 |= ( 1 << I2C_CR2_ITERREN);


	}

	return busystate;

}

/*********************************************************************
 * @fn      		  - I2C_MasterReceiveDataIT
 *
 * @brief             -
 *
 * @param[in]         -
 * @param[in]         -
 * @param[in]         -
 *
 * @return            -
 *
 * @Note              - Complete the below code . Also include the fn prototype in header file

 */
uint8_t I2C_MasterReceiveDataIT(I2C_Handle_t *pI2CHandle, uint8_t *pRxBuffer, uint8_t Len, uint8_t SlaveAddr, uint8_t Sr)
{

	uint8_t busystate = pI2CHandle->TxRxState;

	if( (busystate != I2C_BUSY_IN_TX) && (busystate != I2C_BUSY_IN_RX))
	{
		pI2CHandle->pRxBuffer = pRxBuffer;
		pI2CHandle->RxLen = Len;
		pI2CHandle->TxRxState = I2C_BUSY_IN_RX;
		pI2CHandle->RxSize = Len; //Rxsize is used in the ISR code to manage the data reception
		pI2CHandle->DevAddr = SlaveAddr;
		pI2CHandle->Sr = Sr;

		//Implement code to Generate START Condition
		I2C_GenerateStartCondition(pI2CHandle->pI2Cx);

		//Implement the code to enable ITBUFEN Control Bit
		pI2CHandle->pI2Cx->CR2 |= ( 1 << I2C_CR2_ITBUFEN);

		//Implement the code to enable ITEVFEN Control Bit
		pI2CHandle->pI2Cx->CR2 |= ( 1 << I2C_CR2_ITEVFEN);

		//Implement the code to enable ITERREN Control Bit
		pI2CHandle->pI2Cx->CR2 |= ( 1 << I2C_CR2_ITERREN);
	}

	return busystate;
}


/*********************************************************************
 * @fn      		  - I2C_IRQConfig
 *
 * @brief             -
 *
 * @param[in]         -
 * @param[in]         -
 * @param[in]         -
 *
 * @return            -
 *
 * @Note              - Complete the below code . Also include the fn prototype in header file

 */

void I2C_IRQConfig( uint8_t IRQNumber , uint8_t EnorDi){
	if(EnorDi == ENABLE){
				if(IRQNumber < 32){
					*(NVIC_ISER0_BASE_ADDR) |= (1<<IRQNumber);
				}
				else if(IRQNumber >=32 && IRQNumber < 64){
					*(NVIC_ISER1_BASE_ADDR) |= (1<< (IRQNumber%32));
				}
				else if(IRQNumber >=64 && IRQNumber < 96){
					*(NVIC_ISER2_BASE_ADDR) |= (1<< (IRQNumber%64));
				}
			}
			else{
				if(IRQNumber < 32){
					*(NVIC_ICER0_BASE_ADDR) |= (1<<IRQNumber);
				}
				else if(IRQNumber >=32 && IRQNumber < 64){
					*(NVIC_ICER1_BASE_ADDR) |= (1<< (IRQNumber%32));
				}
				else if(IRQNumber >=64 && IRQNumber < 96){
					*(NVIC_ICER2_BASE_ADDR) |= (1<< (IRQNumber%64));
				}
			}
}




void I2C_CloseReceiveData(I2C_Handle_t *pI2CHandle)
{
		//Implement the code to disable ITBUFEN Control Bit
		pI2CHandle->pI2Cx->CR2 &= ~( 1 << I2C_CR2_ITBUFEN);

		//Implement the code to disable ITEVFEN Control Bit
		pI2CHandle->pI2Cx->CR2 &= ~( 1 << I2C_CR2_ITEVFEN);

		pI2CHandle->TxRxState = I2C_READY;
		pI2CHandle->pRxBuffer = NULL;
		pI2CHandle->RxLen = 0;
		pI2CHandle->RxSize = 0;

		if(pI2CHandle->I2C_Config.I2C_ACKControl == I2C_ACK_ENABLE)
		{
			pI2CHandle->pI2Cx->CR1 |= (1<<10);
		}

}



void I2C_CloseSendData(I2C_Handle_t *pI2CHandle)
{
	//Implement the code to disable ITBUFEN Control Bit
	pI2CHandle->pI2Cx->CR2 &= ~( 1 << I2C_CR2_ITBUFEN);

	//Implement the code to disable ITEVFEN Control Bit
	pI2CHandle->pI2Cx->CR2 &= ~( 1 << I2C_CR2_ITEVFEN);


	pI2CHandle->TxRxState = I2C_READY;
	pI2CHandle->pTxBuffer = NULL;
	pI2CHandle->RxLen = 0;

}

static void I2C_MasterHandleTXEInterrupt(I2C_Handle_t *pI2CHandle){
		if(pI2CHandle->TxLen > 0)
		{
			//1. load the data in to DR
			pI2CHandle->pI2Cx->DR = *(pI2CHandle->pTxBuffer);

			//2. decrement the TxLen
			pI2CHandle->TxLen--;

			//3. Increment the buffer address
		 	pI2CHandle->pTxBuffer++;

		}
}



static void I2C_MasterHandleRXNEInterrupt(I2C_Handle_t *pI2CHandle)
{
	//We have to do the data reception
	if(pI2CHandle->RxSize == 1)
	{
		*pI2CHandle->pRxBuffer = pI2CHandle -> pI2Cx-> DR;
		pI2CHandle->RxLen--;
	}

	if(pI2CHandle -> RxSize > 1)
	{
	     if(pI2CHandle->RxLen == 2)
		{
	    	 //clear the ack bit
			 pI2CHandle->pI2Cx->CR1 &= ~(1<<10);

		}
	     	 //read DR
			*pI2CHandle -> pRxBuffer = pI2CHandle -> pI2Cx->DR;
			pI2CHandle->pRxBuffer++;
			pI2CHandle->RxLen--;
	}
		if(pI2CHandle->RxLen == 0)
		{
					//close the data reception

		//1. generate the stop condition
		if(pI2CHandle -> Sr == I2C_DISABLE_SR){
			I2C_GenerateStartCondition(pI2CHandle->pI2Cx);
		}

		//2. Close the I2C rx
		I2C_CloseReceiveData(pI2CHandle);

		//3. Notify the application
		I2C_ApplicationEventCallback(pI2CHandle, I2C_EV_RX_CMPLT);
}



void I2C_SlaveSendData(I2C_RegDef_t *pI2Cx,uint8_t data)
{
	pI2Cx->DR = data;
}

uint8_t I2C_SlaveReceiveData(I2C_RegDef_t *pI2Cx)
{
	return (uint8_t) pI2Cx->DR;
}


void I2C_EV_IRQHandling(I2C_Handle_t *pI2CHandle)
{
	//Interrupt handling for both master and slave mode of a device

	uint32_t temp1, temp2, temp3;

	temp1 = pI2CHandle->pI2Cx->CR2 & ( 1 << I2C_CR2_ITEVFEN) ;
	temp2 = pI2CHandle->pI2Cx->CR2 & ( 1 << I2C_CR2_ITBUFEN) ;

	temp3 = pI2CHandle->pI2Cx->SR1 & ( 1 << I2C_SR1_SB);
	//1. Handle For interrupt generated by SB event
	// Note : SB flag is only applicable in Master mode
	if(temp1 && temp3){
		//SB flag is set
		//will be set only in master mode and not in slave mode
		//In this block, we will execute the address phase
		if(pI2CHandle->TxRxState == I2C_BUSY_IN_TX){
			I2C_ExecuteAddressPhaseWrite(pI2CHandle->pI2Cx, pI2CHandle->DevAddr);
		}
		else if(pI2CHandle->TxRxState == I2C_BUSY_IN_RX){
			I2C_ExecuteAddressPhaseRead(pI2CHandle->pI2Cx, pI2CHandle->DevAddr);
		}

	}

	temp3 = pI2CHandle->pI2Cx->SR1 & ( 1 << I2C_SR1_ADDR);
	//2. Handle For interrupt generated by ADDR event
	//Note : When master mode : Address is sent
	//       When Slave mode  : Address matched with own address
	if(temp1 && temp3)
	{
		//ADDR flag is set
		I2C_ClearADDRFlag(pI2CHandle);
	}

	temp3 = pI2CHandle->pI2Cx->SR1 & ( 1 << I2C_SR1_BTF);
	//3. Handle For interrupt generated by BTF(Byte Transfer Finished) event
	if(temp1 && temp3)
	{
		//BTF flag is set
		if(pI2CHandle->TxRxState == I2C_BUSY_IN_TX)
		{
			//make sure that TXE is also set .
			if(pI2CHandle->pI2Cx->SR1 & ( 1 << I2C_SR1_TXE) )
			{
				//BTF, TXE = 1
				if(pI2CHandle->TxLen == 0 )
				{
					//1. generate the STOP condition
					if(pI2CHandle->Sr == I2C_DISABLE_SR)
						I2C_GenerateStopCondition(pI2CHandle->pI2Cx);

					//2. reset all the member elements of the handle structure.
					I2C_CloseSendData(pI2CHandle);

					//3. notify the application about transmission complete
					I2C_ApplicationEventCallback(pI2CHandle,I2C_EV_TX_CMPLT);

				}
			}
		}else if(pI2CHandle->TxRxState == I2C_BUSY_IN_RX){
			;
		}

	}

	temp3 = pI2CHandle->pI2Cx->SR1 & ( 1 << I2C_SR1_STOPF);
	//4. Handle For interrupt generated by STOPF event
	// Note : Stop detection flag is applicable only slave mode . For master this flag will never be set
	if(temp1 && temp3)
	{
		//STOF flag is set
		//Clear the STOPF ( i.e 1) read SR1 2) Write to CR1 )

		pI2CHandle->pI2Cx->CR1 |= 0x0000;

		//Notify the application that STOP is detected
		I2C_ApplicationEventCallback(pI2CHandle,I2C_EV_STOP);

	}

	temp3 = pI2CHandle->pI2Cx->SR1 & ( 1 << I2C_SR1_TXE);
	//5. Handle For interrupt generated by TXE event
	if(temp1 && temp2 && temp3)
	{
		//Check for device mode
		if(pI2CHandle->pI2Cx->SR2 & ( 1 << I2C_SR2_MSL))
		{
			//TXE flag is set
			//We have to do the data transmission
			if(pI2CHandle->TxRxState == I2C_BUSY_IN_TX)
			{
				I2C_MasterHandleTXEInterrupt(pI2CHandle);
			}
		}
		else{
			//slave mode

			//make sure the device is in transmitter mode
			if(pI2CHandle->pI2Cx->SR2 & (1 << I2C_SR2_TRA))
			{
				I2C_ApplicationEventCallback(pI2CHandle, I2C_EV_DATA_REQ);
			}

		}

	}

	temp3 = pI2CHandle->pI2Cx->SR1 & ( 1 << I2C_SR1_RXNE);


	//6. Handle For interrupt generated by RXNE event
	if(temp1 && temp2 && temp3)
	{
		//Check device mode (master or not)
		if(pI2CHandle->pI2Cx->SR2 & (1<<I2C_SR2_MSL))
		{
		//dEVICE IS MASTER

		//RXNE flag is set
		if(pI2CHandle->TxRxState == I2C_BUSY_IN_RX)
		{
			I2C_MasterHandleRXNEInterrupt(pI2CHandle);
		}

		}
		else{
			//slave mode
			//make sure the device is in receiver mode
			if(!(pI2CHandle->pI2Cx->SR2 & (1 << I2C_SR2_TRA))){
				I2C_ApplicationEventCallback(pI2CHandle, I2C_EV_DATA_RCV);
			}
		}


	}

	}

}

/*********************************************************************
 * @fn      		  - I2C_ER_IRQHandling
 *
 * @brief             -
 *
 * @param[in]         -
 * @param[in]         -
 * @param[in]         -
 *
 * @return            -
 *
 * @Note              - Complete the code also define these macros in the driver
						header file
						#define I2C_ERROR_BERR  3
						#define I2C_ERROR_ARLO  4
						#define I2C_ERROR_AF    5
						#define I2C_ERROR_OVR   6
						#define I2C_ERROR_TIMEOUT 7

 */


void I2C_ER_IRQHandling(I2C_Handle_t *pI2CHandle)
{
    uint32_t temp1, temp2;

    // Check ITERREN control bit in CR2
    temp2 = pI2CHandle->pI2Cx->CR2 & (1 << I2C_CR2_ITERREN);

    if (temp2)
    {
        // Check Bus Error
        temp1 = pI2CHandle->pI2Cx->SR1 & (1 << I2C_SR1_BERR);

        if (temp1)
        {
            pI2CHandle->pI2Cx->SR1 &= ~(1 << I2C_SR1_BERR);
            I2C_ApplicationEventCallback(pI2CHandle, I2C_ERROR_BERR);
        }

        // Check Arbitration Lost Error
        temp1 = pI2CHandle->pI2Cx->SR1 & (1 << I2C_SR1_ARLO);

        if (temp1)
        {
            pI2CHandle->pI2Cx->SR1 &= ~(1 << I2C_SR1_ARLO);
            I2C_ApplicationEventCallback(pI2CHandle, I2C_ERROR_ARLO);
        }

        // Check ACK Failure Error
        temp1 = pI2CHandle->pI2Cx->SR1 & (1 << I2C_SR1_AF);

        if (temp1)
        {
            pI2CHandle->pI2Cx->SR1 &= ~(1 << I2C_SR1_AF);
            I2C_ApplicationEventCallback(pI2CHandle, I2C_ERROR_AF);
        }

        // Check Overrun/Underrun Error
        temp1 = pI2CHandle->pI2Cx->SR1 & (1 << I2C_SR1_OVR);

        if (temp1)
        {
            pI2CHandle->pI2Cx->SR1 &= ~(1 << I2C_SR1_OVR);
            I2C_ApplicationEventCallback(pI2CHandle, I2C_ERROR_OVR);
        }

        // Check Timeout Error
        temp1 = pI2CHandle->pI2Cx->SR1 & (1 << I2C_SR1_TIMEOUT);

        if (temp1)
        {
            pI2CHandle->pI2Cx->SR1 &= ~(1 << I2C_SR1_TIMEOUT);
            I2C_ApplicationEventCallback(pI2CHandle, I2C_ERROR_TIMEOUT);
        }
    }
}



























