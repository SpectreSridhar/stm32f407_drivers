/*
 * @file    stm32f407xx_gpio_driver.c
 * @brief   GPIO peripheral driver source file for STM32F407xx MCUs
 *          (targeted for the STM32F407G-DISC1 discovery board).
 *
 *  Created on: Sep 29, 2026
 *      Author: Sridharan. S
 */

#include "stm32f407xx_gpio_driver.h"

/* ============================================================================
 *                          Peripheral Clock Setup
 * ============================================================================
 */

/**
 * @brief   Enables or disables the AHB1 peripheral clock for a given GPIO port.
 *
 * @param   pGPIOx  Base address of the GPIO peripheral (GPIOA through GPIOI).
 * @param   EnorDi  Clock control state: ENABLE (1) or DISABLE (0).
 *
 * @return  None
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
		else if(pGPIOx==GPIOH){
			GPIOH_PCLK_DI();
		}
		else if(pGPIOx==GPIOI){
			GPIOI_PCLK_DI();
		}
	}
}

/* ============================================================================
 *                   Initialization and De-Initialization
 * ============================================================================
 */

/**
 * @brief   Initializes a GPIO pin according to the parameters specified in
 *          the GPIO_Handle_t structure (mode/EXTI trigger, output type,
 *          speed, pull-up/pull-down, and alternate function).
 *
 * @param   pGPIOHandle  Pointer to the GPIO handle structure containing the
 *                       GPIO port base address and pin configuration settings.
 *
 * @return  None
 */
void GPIO_Init(GPIO_Handle_t *pGPIOHandle){

	/* Enable peripheral clock for the selected GPIO port automatically */
	GPIO_PeriClockControl(pGPIOHandle->pGPIOx, ENABLE);
	uint32_t temp = 0;

	/* 1. Configure Pin Mode (Non-interrupt vs. Interrupt modes) */
	if((pGPIOHandle->GPIO_PinConfig.GPIO_PinMode) <= GPIO_MODE_ANALOG){
		/* Standard GPIO modes: Input, Output, Alternate Function, or Analog (2 bits per pin) */
		temp = (pGPIOHandle->GPIO_PinConfig.GPIO_PinMode << (2 * pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber));
		pGPIOHandle->pGPIOx->MODER &= ~(0x3U << (2 * pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber));
		pGPIOHandle->pGPIOx->MODER |= temp;
	}
	else{
		/* External Interrupt (EXTI) Modes: ensure pin is configured as Input (00) */
		pGPIOHandle->pGPIOx->MODER &= ~(0x3U << (2 * pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber));

		/* 1a. Configure rising/falling edge trigger selection */
		if(pGPIOHandle->GPIO_PinConfig.GPIO_PinMode == GPIO_MODE_IT_FT){
			EXTI->FTSR |= (1U << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
			EXTI->RTSR &= ~(1U << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
		}
		else if(pGPIOHandle->GPIO_PinConfig.GPIO_PinMode == GPIO_MODE_IT_RT){
			EXTI->RTSR |= (1U << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
			EXTI->FTSR &= ~(1U << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
		}
		else if(pGPIOHandle->GPIO_PinConfig.GPIO_PinMode == GPIO_MODE_IT_FRT){
			EXTI->RTSR |= (1U << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
			EXTI->FTSR |= (1U << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
		}

		/* 1b. Configure the GPIO port selection in SYSCFG_EXTICR register */
		uint32_t portcode = GPIO_BASEADDR_TO_CODE(pGPIOHandle->pGPIOx);
		SYSCFG_PCLK_EN();
		uint32_t temp1 = pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber / 4; /* Selects EXTICR[0..3] */
		uint32_t temp2 = pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber % 4; /* Selects 4-bit field within EXTICR */

		SYSCFG->EXTICR[temp1] &= ~(0xFU << (temp2 * 4));
		SYSCFG->EXTICR[temp1] |= (portcode << (temp2 * 4));

		/* 1c. Enable the EXTI interrupt delivery using IMR */
		EXTI->IMR |= (1U << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
	}

	/* 2. Configure Output Type (Push-Pull or Open-Drain; 1 bit per pin) */
	temp = (pGPIOHandle->GPIO_PinConfig.GPIO_PinOPType << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
	pGPIOHandle->pGPIOx->OTYPER &= ~(0x1U << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
	pGPIOHandle->pGPIOx->OTYPER |= temp;

	/* 3. Configure Output Speed (Low, Medium, Fast, or High; 2 bits per pin) */
	temp = (pGPIOHandle->GPIO_PinConfig.GPIO_PinSpeed << (2 * pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber));
	pGPIOHandle->pGPIOx->OSPEEDR &= ~(0x3U << (2 * pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber));
	pGPIOHandle->pGPIOx->OSPEEDR |= temp;

	/* 4. Configure Internal Pull-Up / Pull-Down Resistors (2 bits per pin) */
	temp = (pGPIOHandle->GPIO_PinConfig.GPIO_PinPuPdControl << (2 * pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber));
	pGPIOHandle->pGPIOx->PUPDR &= ~(0x3U << (2 * pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber));
	pGPIOHandle->pGPIOx->PUPDR |= temp;

	/* 5. Configure Alternate Functionality (AF0 - AF15; 4 bits per pin) */
	if(pGPIOHandle->GPIO_PinConfig.GPIO_PinMode == GPIO_MODE_ALTFN){
		if(pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber <= 7){
			/* Pins 0..7 map to Alternate Function Low Register (AFRL / AFR[0]) */
			temp = (pGPIOHandle->GPIO_PinConfig.GPIO_PinAltFunMode << (4 * pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber));
			pGPIOHandle->pGPIOx->AFR[0] &= ~(0xFU << (4 * pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber));
			pGPIOHandle->pGPIOx->AFR[0] |= temp;
		}
		else{
			/* Pins 8..15 map to Alternate Function High Register (AFRH / AFR[1]) */
			temp = (pGPIOHandle->GPIO_PinConfig.GPIO_PinAltFunMode << (4 * (pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber - 8)));
			pGPIOHandle->pGPIOx->AFR[1] &= ~(0xFU << (4 * (pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber - 8)));
			pGPIOHandle->pGPIOx->AFR[1] |= temp;
		}
	}
}

/**
 * @brief   Resets all registers of the specified GPIO port to their default
 *          reset values by pulsing the corresponding bit in RCC_AHB1RSTR.
 *
 * @param   pGPIOx  Base address of the GPIO peripheral to reset (GPIOA - GPIOI).
 *
 * @return  None
 */
void GPIO_DeInit(GPIO_RegDef_t *pGPIOx){
	if(pGPIOx == GPIOA){
		RCC->AHB1RSTR |= (1U << 0);
		RCC->AHB1RSTR &= ~(1U << 0);
	}
	else if(pGPIOx == GPIOB){
		RCC->AHB1RSTR |= (1U << 1);
		RCC->AHB1RSTR &= ~(1U << 1);
	}
	else if(pGPIOx == GPIOC){
		RCC->AHB1RSTR |= (1U << 2);
		RCC->AHB1RSTR &= ~(1U << 2);
	}
	else if(pGPIOx == GPIOD){
		RCC->AHB1RSTR |= (1U << 3);
		RCC->AHB1RSTR &= ~(1U << 3);
	}
	else if(pGPIOx == GPIOE){
		RCC->AHB1RSTR |= (1U << 4);
		RCC->AHB1RSTR &= ~(1U << 4);
	}
	else if(pGPIOx == GPIOF){
		RCC->AHB1RSTR |= (1U << 5);
		RCC->AHB1RSTR &= ~(1U << 5);
	}
	else if(pGPIOx == GPIOG){
		RCC->AHB1RSTR |= (1U << 6);
		RCC->AHB1RSTR &= ~(1U << 6);
	}
	else if(pGPIOx == GPIOH){
		RCC->AHB1RSTR |= (1U << 7);
		RCC->AHB1RSTR &= ~(1U << 7);
	}
	else if(pGPIOx == GPIOI){
		RCC->AHB1RSTR |= (1U << 8);
		RCC->AHB1RSTR &= ~(1U << 8);
	}
}

/* ============================================================================
 *                          Data Read and Write APIs
 * ============================================================================
 */

/**
 * @brief   Reads the logic level from a specific GPIO input pin.
 *
 * @param   pGPIOx     Base address of the GPIO peripheral.
 * @param   PinNumber  Pin number to read (0 to 15).
 *
 * @return  uint8_t    Logic state of the pin: 0 (LOW) or 1 (HIGH).
 */
uint8_t GPIO_ReadFromInputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber)
{
	uint8_t read = (uint8_t)((pGPIOx->IDR >> PinNumber) & 0x1U);
	return read;
}

/**
 * @brief   Reads the entire 16-bit input data register of a GPIO port.
 *
 * @param   pGPIOx    Base address of the GPIO peripheral.
 *
 * @return  uint16_t  16-bit value representing the state of pins 0 through 15.
 */
uint16_t GPIO_ReadFromInputPort(GPIO_RegDef_t *pGPIOx)
{
	uint16_t read = (uint16_t)(pGPIOx->IDR & 0xFFFFU);
	return read;
}

/**
 * @brief   Writes a logic level (0 or 1) to a specific GPIO output pin.
 *
 * @param   pGPIOx     Base address of the GPIO peripheral.
 * @param   PinNumber  Pin number to write (0 to 15).
 * @param   value      Output state: GPIO_PIN_RESET (0) or GPIO_PIN_SET (1).
 *
 * @return  None
 */
void GPIO_WriteToOutputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber, uint8_t value){
	if(value == SET){
		pGPIOx->ODR |= (1U << PinNumber);
	}
	else{
		pGPIOx->ODR &= ~(1U << PinNumber);
	}
}

/**
 * @brief   Writes a 16-bit value directly to the lower 16 bits of a GPIO
 *          port's Output Data Register (ODR), preserving upper reserved bits.
 *
 * @param   pGPIOx  Base address of the GPIO peripheral.
 * @param   value   16-bit mask/value to write across pins 0 through 15.
 *
 * @return  None
 */
void GPIO_WriteToOutputPort(GPIO_RegDef_t *pGPIOx, uint16_t value){
	pGPIOx->ODR = (pGPIOx->ODR & 0xFFFF0000U) | value;
}

/**
 * @brief   Toggles the current output state of a specific GPIO pin.
 *
 * @param   pGPIOx     Base address of the GPIO peripheral.
 * @param   PinNumber  Pin number to toggle (0 to 15).
 *
 * @return  None
 */
void GPIO_ToggleOutputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber){
	pGPIOx->ODR ^= (1U << PinNumber);
}

/* ============================================================================
 *                   IRQ Configuration and ISR Handling
 * ============================================================================
 */

/**
 * @brief   Enables or disables a given IRQ number in the ARM Cortex-M4
 *          Nested Vectored Interrupt Controller (NVIC ISERx / ICERx).
 *
 * @param   IRQNumber  IRQ position number (0 to 95 supported here).
 * @param   EnorDi     Interrupt state: ENABLE (1) or DISABLE (0).
 *
 * @return  None
 */
void GPIO_IRQConfig(uint8_t IRQNumber, uint8_t EnorDi){
	if(EnorDi == ENABLE){
		if(IRQNumber < 32){
			/* Program ISER0 for IRQs 0 to 31 */
			*(NVIC_ISER0_BASE_ADDR) |= (1U << IRQNumber);
		}
		else if(IRQNumber >= 32 && IRQNumber < 64){
			/* Program ISER1 for IRQs 32 to 63 */
			*(NVIC_ISER1_BASE_ADDR) |= (1U << (IRQNumber % 32));
		}
		else if(IRQNumber >= 64 && IRQNumber < 96){
			/* Program ISER2 for IRQs 64 to 95 */
			*(NVIC_ISER2_BASE_ADDR) |= (1U << (IRQNumber % 64));
		}
	}
	else{
		if(IRQNumber < 32){
			/* Program ICER0 to disable IRQs 0 to 31 */
			*(NVIC_ICER0_BASE_ADDR) |= (1U << IRQNumber);
		}
		else if(IRQNumber >= 32 && IRQNumber < 64){
			/* Program ICER1 to disable IRQs 32 to 63 */
			*(NVIC_ICER1_BASE_ADDR) |= (1U << (IRQNumber % 32));
		}
		else if(IRQNumber >= 64 && IRQNumber < 96){
			/* Program ICER2 to disable IRQs 64 to 95 */
			*(NVIC_ICER2_BASE_ADDR) |= (1U << (IRQNumber % 64));
		}
	}
}

/**
 * @brief   Configures the interrupt priority for a given IRQ number in the
 *          NVIC Interrupt Priority Registers (IPR).
 *
 * @param   IRQNumber    IRQ position number.
 * @param   IRQPriority  Priority value (0 to 15 on STM32F4, using the upper
 *                       4 implemented bits of each 8-bit priority field).
 *
 * @return  None
 */
void GPIO_IT_PriorityConfig(uint8_t IRQNumber, uint32_t IRQPriority)
{
	/* Determine IPR register index (4 IRQ fields per 32-bit register) and byte offset */
	uint8_t irqx = IRQNumber / 4;
	uint8_t position = IRQNumber % 4;

	/* STM32F4 implements only the upper 4 bits (NO_OF_PR_IMPLEMENTED = 4) of each 8-bit field */
	uint8_t shift = (position * 8) + (8 - NO_OF_PR_IMPLEMENTED);

	uint32_t *pPriorityReg = NVIC_PR_BASE_ADDR + irqx;

	*pPriorityReg &= ~(0xFFU << (position * 8));
	*pPriorityReg |= ((uint32_t)IRQPriority << shift);
}

/**
 * @brief   Clears the EXTI Pending Register (PR) bit corresponding to the
 *          triggered GPIO pin inside the Interrupt Service Routine (ISR).
 *
 * @param   PinNumber  GPIO pin number (0 to 15) whose EXTI line fired.
 *
 * @return  None
 */
void GPIO_IRQHandling(uint8_t PinNumber){
	/* EXTI_PR bits are cleared by writing a '1' (rc_w1) to the pending bit */
	if((EXTI->PR) & (1U << PinNumber)){
		EXTI->PR = (1U << PinNumber);
	}
}
