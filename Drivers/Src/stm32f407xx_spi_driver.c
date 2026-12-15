/*
 * stm32f407xx_spi_driver.c
 *
 *  Created on: Oct 10, 2026
 *      Author: Sridharan. S
 */

#include "stm32f407xx_spi_driver.h"

static void spi_txe_interrupt_handle(SPI_Handle_t *pSPIHandle);
static void spi_rxne_interrupt_handle(SPI_Handle_t *pSPIHandle);
static void spi_ovr_err_interrupt_handle(SPI_Handle_t *pSPIHandle);


/*======
 * SPI Peripheral clock setup
 */

/**
 * @brief  enables and disables clock for various spi
 *
 *
 * @param  pSPIx- pointer to base address of SPIx
 * @param  EnorDi enable or disable
 *
 * @return None
 */

void SPI_PeriClockControl(SPI_RegDef_t *pSPIx, uint8_t EnorDi){
	if(EnorDi== ENABLE){
		if(pSPIx==SPI1){
		SPI1_PCLK_EN();
		}
		else if(pSPIx== SPI2){
			SPI2_PCLK_EN();
		}
		else if(pSPIx==SPI3){
			SPI3_PCLK_EN();
		}
	}
	else{
		if(pSPIx==SPI1){
		SPI1_PCLK_DI();
		}
		else if(pSPIx== SPI2){
			SPI2_PCLK_DI();
		}
		else if(pSPIx==SPI3){
			SPI3_PCLK_DI();
		}
	}
}

/*
 * SPI Initialization setup
 */

/**
 * @brief  Initialzes the SPI
 *
 *
 * @param  *pSPIHandle- pointer to SPI handle

 *
 * @return None
 */

void SPI_Init(SPI_Handle_t *pSPIHandle){
	SPI_PeriClockControl(pSPIHandle->pSPIx, ENABLE);

	if(pSPIHandle->SPIConfig.SPI_DeviceMode==SPI_DEVICE_MODE_MASTER){
		pSPIHandle->pSPIx->CR[0]|=(1<<SPI_CR1_MSTR);
	}
	else if(pSPIHandle->SPIConfig.SPI_DeviceMode==SPI_DEVICE_MODE_SLAVE){
		pSPIHandle->pSPIx->CR[0] &= ~(1<<SPI_CR1_MSTR);
	}
	if(pSPIHandle->SPIConfig.SPI_BusConfig==SPI_BUS_CONFIG_FD){
		pSPIHandle->pSPIx->CR[0] &= ~(1<<SPI_CR1_BIDIMODE);
	}
	else if(pSPIHandle->SPIConfig.SPI_BusConfig==SPI_BUS_CONFIG_HD){
		pSPIHandle->pSPIx->CR[0] |= (1<<SPI_CR1_BIDIMODE);
	}
	else if(pSPIHandle->SPIConfig.SPI_BusConfig==SPI_BUS_CONFIG_SIM_RXONLY){
		//BIDI mode should be cleared
		pSPIHandle->pSPIx->CR[0] &= ~(1<<SPI_CR1_BIDIMODE);
		//Rx only mode bit set
		pSPIHandle->pSPIx->CR[0] |=  (1<<SPI_CR1_RXONLY);
	}
	if(pSPIHandle->SPIConfig.SPI_DFF==SPI_DFF_16BITS){
		pSPIHandle->pSPIx->CR[0] |= (1<<SPI_CR1_DFF);
	}
	pSPIHandle->pSPIx->CR[0] &= ~(1<<SPI_CR1_CPHA);
	pSPIHandle->pSPIx->CR[0] |= (pSPIHandle->SPIConfig.SPI_CPHA<<SPI_CR1_CPHA);
	pSPIHandle->pSPIx->CR[0] &= ~(1<<SPI_CR1_CPOL);
	pSPIHandle->pSPIx->CR[0] |= (pSPIHandle->SPIConfig.SPI_CPOL<<SPI_CR1_CPOL);
	pSPIHandle->pSPIx->CR[0] &= ~(7<<SPI_CR1_BR );
	pSPIHandle->pSPIx->CR[0] |= (pSPIHandle->SPIConfig.SPI_Speed<<SPI_CR1_BR );
}

void SPI_DeInit(SPI_RegDef_t *pSPIx){
	if(pSPIx==SPI1){
		RCC->APB2RSTR |= (1<<12);
		RCC->APB2RSTR &= ~(1<<12);
	}
	else if(pSPIx==SPI2){
		RCC->APB1RSTR |= (1<<14);
		RCC->APB1RSTR &= ~(1<<14);
	}
	else if(pSPIx==SPI3){
		RCC->APB1RSTR |= (1<<15);
		RCC->APB1RSTR &= ~(1<<15);
	}
}


//Blocking call type (Polling type)
void SPI_SendData(SPI_RegDef_t *pSPIx, uint8_t *pTxBuffer, uint32_t Len){
	while(Len>0){

		//1. wait untile TXE bit is set
		while(!(pSPIx->SR & (1<<SPI_SR_TXE)));

		//2. check the DFF bit
		if(pSPIx->CR[0]&(1<<SPI_CR1_DFF)){
			//load 16 bit data
			pSPIx->DR = *((uint16_t*)pTxBuffer); //with the DR register, we can access the TxBuffer and RxBuffer shown in SPI block diagram
			Len--;
			Len--; //2 bytes of information sent
			(uint16_t* )pTxBuffer++; //to point to next data to be transmitted
		}
		else{
			//load 8 bit value
			pSPIx->DR = *(pTxBuffer);
			Len--;
			pTxBuffer++;
		}
	}
}


void SPI_ReceiveData(SPI_RegDef_t *pSPIx, uint8_t *pRxBuffer,uint32_t Len){
	while(Len>0){

		//1. wait untile RXNE bit is set
		while(!(pSPIx->SR & (1<<SPI_SR_RXNE)));

		//2. check the DFF bit
		if(pSPIx->CR[0]&(1<<SPI_CR1_DFF)){

			//load 16 bit data from DR to buffer
		    *((uint16_t*)pRxBuffer)= pSPIx->DR ; //with the DR register, we can access the TxBuffer and RxBuffer shown in SPI block diagram
			Len--;
			Len--; //2 bytes of information sent
			(uint16_t* )pRxBuffer++; //to point to next data to be transmitted
		}
		else{
			//load 8 bit value
			*(pRxBuffer)= pSPIx->DR;
			Len--;
			pRxBuffer++;
		}
	}
}



// SPI Enable
void SPI_EnorDi(SPI_RegDef_t *pSPIx, uint8_t EnorDi){
	if(EnorDi == ENABLE){
		pSPIx->CR[0] |= (1<<SPI_CR1_SPE);
	}
	else{
		pSPIx->CR[0] &= ~(1<<SPI_CR1_SPE);
	}
}


// SSI enable to prevent MODF fault.. when SSM is set, and when SSI is not set, the  NSS in pulled low,
//so automatically, the MSTR bit is reset, to prevent this, the SSI bit is set which pulls the NSS pin high

void SPI_SSIEnable(SPI_RegDef_t *pSPIx,uint8_t EnorDi){
	if(EnorDi == ENABLE){
		pSPIx->CR[0] |= (1<<SPI_CR1_SSI);
	}
	else{
		pSPIx->CR[0] &= ~(1<<SPI_CR1_SSI);
	}
}

void SPI_SSOEEnable(SPI_RegDef_t *pSPIx, uint8_t EnorDi){
	if(EnorDi == ENABLE){
		pSPIx->CR[1] |= (1<<SPI_CR1_SSI);
	}
	else{
		pSPIx->CR[1] &= ~(1<<SPI_CR1_SSI);
	}
}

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

void SPI_IT_PriorityConfig(uint8_t IRQNumber, uint8_t IRQPriority)
{
    uint8_t irqx = IRQNumber / 4;
    uint8_t position = IRQNumber % 4;
    uint8_t shift = (position * 8) + (8 - NO_OF_PR_IMPLEMENTED);
    *(NVIC_PR_BASE_ADDR + irqx) |= (IRQPriority << shift);
}



uint8_t SPI_SendDataIT(SPI_Handle_t *pSPIHandle, uint8_t *pTxBuffer, uint32_t Len){

	uint8_t state = pSPIHandle->TxState;

	if(state!=SPI_BUSY_IN_TX)
	{
	//1. Save the Tx buffer address and Len information in some global variables
	pSPIHandle->pTxBuffer = pTxBuffer;
	pSPIHandle->TxLen   = Len;
	//2. Mark the SPI state as busy in transmission so that no other code can take over SPI peripheral until transmission is over
	pSPIHandle->TxState = SPI_BUSY_IN_TX;

	//3. Enable the TXEIE control bit to get interrupt whenever TXE flag is set in SR
	pSPIHandle->pSPIx->CR[1] |= (1 << SPI_CR2_TXEIE);
	}

	return state;

}


uint8_t SPI_ReceiveDataIT(SPI_Handle_t *pSPIHandle, uint8_t *pRxBuffer,uint32_t Len){
	uint8_t state = pSPIHandle->RxState;

		if(state!=SPI_BUSY_IN_RX)
		{
		//1. Save the Tx buffer address and Len information in some global variables
		pSPIHandle->pTxBuffer = pRxBuffer;
		pSPIHandle->TxLen   = Len;
		//2. Mark the SPI state as busyin transmission so that no other code can take over SPI peripheral until transmission is over
		pSPIHandle->TxState = SPI_BUSY_IN_RX;

		//3. Enable the TXEIE control bit to get interrupt whenever TXE flag is set in SR
		pSPIHandle->pSPIx->CR[1] |= (1 << SPI_CR2_RXNEIE);
		}

		return state;
}

void SPI_IRQHandling(SPI_Handle_t *pHandle){

	uint8_t temp1, temp2;
	// check for TXE
	temp1= pHandle->pSPIx->SR & (1<< SPI_SR_TXE);
	temp2= pHandle->pSPIx->CR[1] & (1<<SPI_CR2_TXEIE);

	if(temp1 && temp2){
		spi_txe_interrupt_handle(pHandle);
	}

	// checking for RXNE
	temp1= pHandle->pSPIx->SR & (1 << SPI_SR_RXNE);
	temp2= pHandle->pSPIx->CR[1] & (1<<SPI_CR2_RXNEIE);
	if(temp1 && temp2){
			spi_rxne_interrupt_handle(pHandle);
		}

	temp1= pHandle->pSPIx->SR & (1 << SPI_SR_OVR);
	temp2= pHandle->pSPIx->CR[1] & (1<<SPI_CR2_ERRIE);

	if(temp1 && temp2){
		spi_ovr_err_interrupt_handle(pHandle);
	}
}


void spi_txe_interrupt_handle(SPI_Handle_t *pSPIHandle){
	//2. check the DFF bit
			if(pSPIHandle->pSPIx->CR[0]&(1<<SPI_CR1_DFF)){
				//load 16 bit data
				pSPIHandle->pSPIx->DR = *((uint16_t*)pSPIHandle->pTxBuffer); //with the DR register, we can access the TxBuffer and RxBuffer shown in SPI block diagram
				pSPIHandle->TxLen--;
				pSPIHandle->TxLen--; //2 bytes of information sent
				(uint16_t* )pSPIHandle->pTxBuffer++; //to point to next data to be transmitted
			}
			else{
				//load 8 bit value
				pSPIHandle->pSPIx->DR = *(pSPIHandle->pTxBuffer);
				pSPIHandle->TxLen--;
				pSPIHandle->pTxBuffer++;
			}
			if(!pSPIHandle->TxLen)
			{
				//if TxLen is zero, close the SPI transmission and inform the application
				SPI_ApplicationEventCallback(pSPIHandle, SPI_EVENT_TX_CMPLT);

			}
}

static void spi_rxne_interrupt_handle(SPI_Handle_t *pSPIHandle){
	//2. check the DFF bit
			if(pSPIHandle->pSPIx->CR[0]&(1<<SPI_CR1_DFF)){

				//load 16 bit data from DR to buffer
				*((uint16_t*)pSPIHandle->pRxBuffer)= pSPIHandle->pSPIx->DR ; //with the DR register, we can access the TxBuffer and RxBuffer shown in SPI block diagram
				pSPIHandle->RxLen--;
				pSPIHandle->RxLen--; //2 bytes of information sent
				(uint16_t* )pSPIHandle->pRxBuffer++; //to point to next data to be transmitted
			}
			else{
				//load 8 bit value
				*(pSPIHandle->pRxBuffer)= pSPIHandle->pSPIx->DR ;
				pSPIHandle->RxLen--;
				pSPIHandle->pRxBuffer++;
			}
}

static void spi_ovr_err_interrupt_handle(SPI_Handle_t *pSPIHandle){
	//1. Clear the OVR flag
	uint8_t temp;
	if(pSPIHandle->TxState != SPI_BUSY_IN_TX){
		temp= pSPIHandle->pSPIx->DR;
		temp= pSPIHandle->pSPIx->SR;
	}
	(void) temp;
	//2. Inform the application
	SPI_ApplicationEventCallback(pSPIHandle, SPI_EVENT_OVR_ERR);

}

void SPI_CloseTransmission(SPI_Handle_t *pSPIHandle){

	pSPIHandle->pSPIx->CR[1] &= ~(1<< SPI_CR2_TXEIE);
	pSPIHandle->pTxBuffer = NULL;
	pSPIHandle->TxLen = 0;
	pSPIHandle->TxState = SPI_READY;

}

void SPI_CloseReception(SPI_Handle_t *pSPIHandle){

	pSPIHandle->pSPIx->CR[1] &= ~(1<< SPI_CR2_RXNEIE);
	pSPIHandle->pRxBuffer = NULL;
	pSPIHandle->RxLen = 0;
	pSPIHandle->RxState = SPI_READY;
}

void SPI_ClearOVRFlag(SPI_RegDef_t *pSPIx){
	uint8_t temp;
	temp= pSPIx->DR;
	temp= pSPIx->SR;
	(void) temp;
}

__attribute__((weak)) void SPI_ApplicationEventCallback(SPI_Handle_t *pSPIHandle, uint8_t Appev){

}




























