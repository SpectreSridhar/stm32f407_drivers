/*
 * spi_tx_test.c
 *
 *  Created on: Oct 11, 2026
 *      Author: Sridharan. S
 */

/*
 * PB14 --> MISO
 * PB15 --> MOSI
 * PB13 --> SCLK
 * PB12 --> NSS
 * Alternate functionality mode 5
 */
#include "stm32f407xx.h"
#include <string.h>

void SPI_GPIOInits(){
	GPIO_Handle_t SPIPins;
	SPIPins.pGPIOx = GPIOB;
	SPIPins.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_ALTFN;
	SPIPins.GPIO_PinConfig.GPIO_PinAltFunMode = 5;
	SPIPins.GPIO_PinConfig.GPIO_PinOPType = GPIO_OTYPE_PP;
	SPIPins.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;
	SPIPins.GPIO_PinConfig.GPIO_PinSpeed = GPIO_SPEED_HIGH;

	//SCLK
	SPIPins.GPIO_PinConfig.GPIO_PinNumber= GPIO_PIN_NO_13;
	GPIO_Init(&SPIPins);

	//MISO
//	SPIPins.GPIO_PinConfig.GPIO_PinNumber= GPIO_PIN_NO_14;
//	GPIO_Init(&SPIPins);

	//MOSI
	SPIPins.GPIO_PinConfig.GPIO_PinNumber= GPIO_PIN_NO_15;
	GPIO_Init(&SPIPins);

	//NSS
//	SPIPins.GPIO_PinConfig.GPIO_PinNumber= GPIO_PIN_NO_12;
//	GPIO_Init(&SPIPins);

}

void SPI_Inits(){
	SPI_Handle_t pSPIHandle;

	pSPIHandle.pSPIx = SPI2;
	pSPIHandle.SPIConfig.SPI_DeviceMode = SPI_DEVICE_MODE_MASTER;
	pSPIHandle.SPIConfig.SPI_BusConfig = SPI_BUS_CONFIG_FD;
	pSPIHandle.SPIConfig.SPI_DFF= SPI_DFF_8BITS;
	pSPIHandle.SPIConfig.SPI_SSM = SPI_SSM_EN;
	pSPIHandle.SPIConfig.SPI_Speed = SPI_SPEED_DIV2; //8MHz clock
	pSPIHandle.SPIConfig.SPI_CPOL = SPI_CPOL_LOW;
	pSPIHandle.SPIConfig.SPI_CPHA = SPI_CPHA_LOW;

	SPI_Init(&pSPIHandle);
}
int main(void)
{

	char data[]= "Hello World";
	SPI_GPIOInits();
	SPI_Inits();

	SPI_SSIEnable(SPI2, ENABLE);

	SPI_EnorDi(SPI2, ENABLE);
	SPI_SendData(SPI2, (uint8_t *)data, strlen(data));
	while(!(SPI2->SR&(1<<SPI_SR_BSY)));
	SPI_EnorDi(SPI2, ENABLE);
	while(1);
	return 0;
}
