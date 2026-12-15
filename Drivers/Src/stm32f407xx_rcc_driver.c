/*
 * stm3f407xx_rcc_driver.c
 *
 *  Created on: Dec 4, 2026
 *      Author: Sridharan. S
 */
#include "stm32f407xx_rcc_driver.h"
uint16_t AHB_PreScaler[9] = {2, 4, 6, 8, 16, 64, 128, 256, 512};
uint16_t APB1_PreScaler[4] = {2, 4, 8, 16};
uint8_t  APB2_PreScaler[4] = {2, 4, 8, 16};
uint32_t RCC_GetPLLOutput();

uint32_t RCC_GetPLLOutput(){
	return;
}

uint32_t RCC_GetPCLK1Value(void){
	uint32_t pclk1;
	uint32_t SystemClk;
	uint8_t clksrc, temp, ahbp, temp2, apb1p;
	clksrc= (RCC->CFGR >> 2)& 0x3;

	if(clksrc==0){
		SystemClk = 16000000;
	}
	else if(clksrc == 1){
		SystemClk = 8000000;
	}
	else if(clksrc == 2){
		SystemClk = RCC_GetPLLOutput();
	}
	 //ahb
	temp = ((RCC->CFGR >> 4) & 0xF);
	if(temp <8){
		ahbp = 1;
	}
	else{
		ahbp = AHB_PreScaler[temp-8];
	}

	//apb1
	temp2 = ((RCC->CFGR >> 10) & 0x7);

	if(temp2 <4){
		apb1p =1;
	}
	else{
		apb1p = APB1_PreScaler[temp2-4];
	}

	pclk1 = (SystemClk/ahbp)/apb1p;
	return pclk1;

}

uint32_t RCC_GetPCLK2Value(void)
{
    uint32_t pclk2;
    uint32_t SystemClk;

    uint8_t clksrc, temp, ahbp, apb2p;

    // Determine clock source
    clksrc = (RCC->CFGR >> 2) & 0x3;

    if(clksrc == 0)
    {
        SystemClk = 16000000;
    }
    else if(clksrc == 1)
    {
        SystemClk = 8000000;
    }
    else if(clksrc == 2)
    {
        SystemClk = RCC_GetPLLOutput();
    }
    else
    {
        SystemClk = 16000000; // Fallback
    }

    // AHB prescaler
    temp = (RCC->CFGR >> 4) & 0xF;

    if(temp < 8)
    {
        ahbp = 1;
    }
    else
    {
        ahbp = AHB_PreScaler[temp - 8];
    }

    // APB2 prescaler
    temp = (RCC->CFGR >> 13) & 0x7;

    if(temp < 4)
    {
        apb2p = 1;
    }
    else
    {
        apb2p = APB2_PreScaler[temp - 4];
    }

    // Calculate PCLK2
    pclk2 = (SystemClk / ahbp) / apb2p;

    return pclk2;
}

