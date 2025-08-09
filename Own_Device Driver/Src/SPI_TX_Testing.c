/*
 * SPI_TX_Testing.c
 *
 *  Created on: Jun 24, 2025
 *      Author: Sikandar Mulla
 */

#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include "STM32F072xx.h"

/*
 * PB12 - SPI2_NSS
 * PB13 - SPI2_SCLK
 * PB14 - SPI2_MISO
 * PB15 - SPI2_MOSI
 *
 * Alternate FUnction :- AF0
 */
/*Proto-typing for Init function*/
void SPI2_GPIOInit(void);
void SPI2_Init(void);

int main(void)
{
	char user_data [] = "Hello Ziyana";
	//This function is used to initialize the GPIO pins to behave as SPI2 Pin
	SPI2_GPIOInit();
	// This Function is used to Initialize the SPI2 Peripheral parameter.
	SPI2_Init();
	// This makes SSI signal internally high
	SPI_SSIConfig(SPI2 ,Enable);
	// Enable the SPI2 Peripheral
	SPI_PeripheralControl(SPI2, Enable);

	SPI_SendData(SPI2, (uint8_t*)user_data, strlen(user_data));
	// Lets confirm SPI is not busy
	while(SPI_GetFlagStatus(SPI2, SPI_BUSY_FLAG));
	//Disable SPI2 Peripheral
	SPI_PeripheralControl(SPI2, Disable);
	while(1);
	return 0;
}

void SPI2_GPIOInit(void)
{
	GPIO_Handle_t SPIPins;
	SPIPins.pGPIOx									 = GPIOB;
	SPIPins.GPIO_PinConfig.GPIO_PinMode				 = GPIO_MODE_ALTFN;
	SPIPins.GPIO_PinConfig.GPIO_PinAltFunMode		 = 0;
	SPIPins.GPIO_PinConfig.GPIO_PinOpType 			 = GPIO_OP_TYPE_PP;
	SPIPins.GPIO_PinConfig.GPIO_PinPuPdControl  	 = GPIO_NO_PUPD;
	SPIPins.GPIO_PinConfig.GPIO_pinSpeed 		 	 =GPIO_HIGH_SPEED;
	//NSS
	SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_12;
	GPIO_Init(&SPIPins);
	//SCLK
	SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_13;
	GPIO_Init(&SPIPins);
	//MISO
	SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_14;
	GPIO_Init(&SPIPins);
	//MOSI
	SPIPins.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_15;
	GPIO_Init(&SPIPins);
}

void SPI2_Init(void)
{
	SPI_Handle_t SPI2Handle;
	SPI2Handle.PSPIx 						= SPI2;
	SPI2Handle.SPIConfig.SPI_BusConfig 		= SPI_BUS_CONFIG_FD;
	SPI2Handle.SPIConfig.SPI_DeviceMode 	= SPI_DEVICE_MODE_MASTER;
	SPI2Handle.SPIConfig.SPI_SclkSpeed 		= SPI_SLCK_SPEED_DIV2;		//Generate SCLK of 8MHz
	SPI2Handle.SPIConfig.SPI_DFF  			= SPI_DFF_8BIT;
	SPI2Handle.SPIConfig.SPI_CPOL 			= SPI_CPOL_LOW;
	SPI2Handle.SPIConfig.SPI_CPHA 			= SPI_CPHA_LOW;
	SPI2Handle.SPIConfig.SPI_SSM			= SPI_SSM_EN;				// Software slave management enable for NSS

	SPI_Init(&SPI2Handle);
}
