/*
 * stm32f407xx_gpio_driver.c
 *
 *  Created on: Sep 29, 2026
 *      Author: Sridharan. S
 */

#include "stm32f407xx_gpio_driver.h"

/*
 * Peripheral clock setup
 */

/**
 * @brief  enables and disables clock for various gpio ports
 *
 *
 * @param  pGPIOx base address of the gpio port
 * @param  EnorDi enable or disable
 *
 * @return None
 */
void GPIO_PeriClockControl(GPIO_RegDef_t *pGPIOx, uint8_t EnorDi){
	if(EnorDi==ENABLE)
	{
		if(pGPIOx==GPIOA){
			GPIOA_PCLK_EN();
		}
		else if(pGPIOx==GPIOB){
			GPIOB_PCLK_EN();
		}
		else if(pGPIOx==GPIOC){
			GPIOC_PCLK_EN();
		}
		else if(pGPIOx==GPIOD){
			GPIOD_PCLK_EN();
		}
		else if(pGPIOx==GPIOE){
			GPIOE_PCLK_EN();
		}
		else if(pGPIOx==GPIOF){
			GPIOF_PCLK_EN();
		}
		else if(pGPIOx==GPIOG){
			GPIOG_PCLK_EN();
		}
		else if(pGPIOx==GPIOH){
			GPIOH_PCLK_EN();
		}
		else if(pGPIOx==GPIOI){
			GPIOI_PCLK_EN();
		}
	}
	else{
		if(pGPIOx==GPIOA){
			GPIOA_PCLK_DI();
		}
		else if(pGPIOx==GPIOB){
			GPIOB_PCLK_DI();
		}
		else if(pGPIOx==GPIOC){
			GPIOC_PCLK_DI();
		}
		else if(pGPIOx==GPIOD){
			GPIOD_PCLK_DI();
		}
		else if(pGPIOx==GPIOE){
			GPIOE_PCLK_DI();
		}
		else if(pGPIOx==GPIOF){
			GPIOF_PCLK_DI();
		}
		else if(pGPIOx==GPIOG){
			GPIOG_PCLK_DI();
		}
		else if(pGPIOx==GPIOI){
			GPIOI_PCLK_DI();
		}
	}

}

/*
 * init and deinit
 */

/**
 * @brief  initialises the gpio with pin number, speed, mode, aalt fn (if any)
 *
 *
 * @param  pGPIOHandle  Pointer to the GPIO handle structure containing
 *                      the GPIO port address and pin configuration.
 *
 * @return None
 */
void GPIO_Init(GPIO_Handle_t *pGPIOHandle){

	GPIO_PeriClockControl(pGPIOHandle->pGPIOx, ENABLE);
	uint32_t temp=0;
	// defining the pin mode
	if((pGPIOHandle->GPIO_PinConfig.GPIO_PinMode)<=GPIO_MODE_ANALOG){
		temp=(pGPIOHandle->GPIO_PinConfig.GPIO_PinMode<<(2*pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber));
		pGPIOHandle->pGPIOx->MODER &= ~(0x3 << (2*pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber));
		pGPIOHandle->pGPIOx->MODER |= temp;
	}
	else{
		/*implement later*/
		// 1. Enable rising edge trigger or falling edge trigger
		if(pGPIOHandle->GPIO_PinConfig.GPIO_PinMode== GPIO_MODE_IT_FT){
			EXTI->FTSR |= (1<< pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
			EXTI->RTSR &= ~(1<< pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
		}
		else if(pGPIOHandle->GPIO_PinConfig.GPIO_PinMode== GPIO_MODE_IT_RT){
			EXTI->RTSR |= (1<< pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
			EXTI->FTSR &= ~(1<< pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
		}
		else if(pGPIOHandle->GPIO_PinConfig.GPIO_PinMode== GPIO_MODE_IT_RT){
			EXTI->RTSR |= (1<< pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
			EXTI->FTSR |= (1<< pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
		}

		//2. Configure the GPIO port selection in SYSCFG_EXTICR register
		uint32_t portcode = GPIO_BASEADDR_TO_CODE(pGPIOHandle->pGPIOx);
		SYSCFG_PCLK_EN();
		uint32_t temp1= pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber/4;
		uint32_t temp2= pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber%4;

		SYSCFG->EXTICR[temp1] |= (portcode << (temp2*4));


		//3. Enable the EXTI interrupt delivery using IMR
		EXTI-> IMR |= (1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
	}
	// implementing output type
	temp=0;
	temp=(pGPIOHandle->GPIO_PinConfig.GPIO_PinOPType<<(pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber));
	pGPIOHandle->pGPIOx->OTYPER|=temp;

	// implementing output speed
	temp=0;
	temp=(pGPIOHandle->GPIO_PinConfig.GPIO_PinSpeed<<(2*pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber));
	pGPIOHandle->pGPIOx->OSPEEDR &= ~(0x3 << (2*pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber));
	pGPIOHandle->pGPIOx->OSPEEDR|=temp;

	// implement output pull up or pull down
	temp=0;
	temp=(pGPIOHandle->GPIO_PinConfig.GPIO_PinPuPdControl<<(2*pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber));
	pGPIOHandle->pGPIOx->PUPDR &= ~(0x3 << (2*pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber));
	pGPIOHandle->pGPIOx->PUPDR|=temp;

	// implement alternate functionality
	if(pGPIOHandle->GPIO_PinConfig.GPIO_PinMode == GPIO_MODE_ALTFN){
	temp=0;
	if(pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber>=0 && pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber<=7){
	temp=(pGPIOHandle->GPIO_PinConfig.GPIO_PinAltFunMode<<(4*pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber));
	pGPIOHandle->pGPIOx->AFR[0] &= ~(0xF << (4*pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber));
	pGPIOHandle->pGPIOx->AFR[0]|=temp;
	}
	else{
		temp=(pGPIOHandle->GPIO_PinConfig.GPIO_PinAltFunMode<<(4*(pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber-8)));
		pGPIOHandle->pGPIOx->AFR[1] &= ~(0xF << (4*(pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber -8)));
		pGPIOHandle->pGPIOx->AFR[1]|=temp;
	}
	}
}

void GPIO_DeInit(GPIO_RegDef_t *pGPIOx){
	if(pGPIOx== GPIOA){
		RCC->AHB1RSTR |= (1<<0);
		RCC->AHB1RSTR &= ~(1 << 0);
	}
	else if(pGPIOx== GPIOB){
		RCC->AHB1RSTR |= (1<<1);
		RCC->AHB1RSTR &= ~(1 << 1);
	}
	else if(pGPIOx== GPIOC){
		RCC->AHB1RSTR |= (1<<2);
		RCC->AHB1RSTR &= ~(1 << 2);
	}
	else if(pGPIOx== GPIOD){
		RCC->AHB1RSTR |= (1<<3);
		RCC->AHB1RSTR &= ~(1 << 3);
	}
	else if(pGPIOx== GPIOE){
		RCC->AHB1RSTR |= (1<<4);
		RCC->AHB1RSTR &= ~(1 << 4);
	}
	else if(pGPIOx== GPIOF){
		RCC->AHB1RSTR |= (1<<5);
		RCC->AHB1RSTR &= ~(1 << 5);
	}
	else if(pGPIOx== GPIOG){
		RCC->AHB1RSTR |= (1<<6);
		RCC->AHB1RSTR &= ~(1 << 6);
	}
	else if(pGPIOx== GPIOH){
		RCC->AHB1RSTR |= (1<<7);
		RCC->AHB1RSTR &= ~(1 << 7);
	}
	else if(pGPIOx== GPIOI){
		RCC->AHB1RSTR |= (1<<8);
		RCC->AHB1RSTR &= ~(1 << 8);
	}
}

/*
 * data read and write
 */
uint8_t GPIO_ReadFromInputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber)
{
	uint8_t read=((pGPIOx->IDR & (1<<PinNumber)>>PinNumber));
	return read;
}
uint16_t GPIO_ReadFromInputPort(GPIO_RegDef_t *pGPIOx)
{

	uint16_t read= pGPIOx->IDR & 0xFFFF;
	return read;
}

void GPIO_WriteToOutputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber, uint8_t value){
	pGPIOx->ODR &= ~(1<<PinNumber);
	pGPIOx->ODR|=(value<<PinNumber);
}
void GPIO_WriteToOutputPort(GPIO_RegDef_t *pGPIOx, uint16_t value){
	pGPIOx->ODR|=value;

}
void GPIO_ToggleOutputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber){
	pGPIOx->ODR ^= (1<<PinNumber);
}

/*
 * irq configuration and isr handling
 */
void GPIO_IRQConfig(uint8_t IRQNumber, uint8_t EnorDi){
	if(EnorDi==ENABLE){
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

void GPIO_IT_PriorityConfig(uint8_t IRQNumber, uint8_t IRQPriority){
		uint8_t irqx = IRQNumber /4;
		uint8_t position= IRQNumber %4;
		uint8_t shift = (position * 8) + (8- NO_OF_PR_IMPLEMENTED);
		*(NVIC_PR_BASE_ADDR + irqx) |= (IRQPriority<<shift);
}


void GPIO_IRQHandling(uint8_t PinNumber){
	if((EXTI->PR) & (1<<PinNumber)){
		EXTI->PR = (1<<PinNumber);
	}
}


