/*
 * stm32f072xx_spi_driver.h
 *
 *  Created on: Jun 19, 2025
 *      Author: Sikandar Mulla
 */

#ifndef INC_STM32F072XX_SPI_DRIVER_H_
#define INC_STM32F072XX_SPI_DRIVER_H_
#include<stdio.h>
#include<stdint.h>

#include "STM32f072xx.h"

/*Configuring structure for SPIx peripheral*/

typedef struct
{
	uint8_t	SPI_DeviceMode;		// Mode:- Master or slave
	uint8_t	SPI_BusConfig;		// Bus config full duplex , half duplex of simplex
	uint8_t SPI_SclkSpeed;		// clock speed
	uint8_t	SPI_DFF;			// 16 bit or 8 bit bi-default 8 bit
	uint8_t SPI_CPOL;			// Configuring clock pole normally 0.
	uint8_t SPI_CPHA;			// Configuring clock phase normally 0.
	uint8_t SPI_SSM;			// Slave  select  Management
}SPI_Config_t;
/*Handle structure for SPIx peripheral*/
typedef struct
{
	SPI_RegDef_t	*pSPIx;				/*This holds the base address of SPIx(x:0,1,2) peripheral*/
	SPI_Config_t	SPIConfig;
	uint8_t 		*pTxBuffer;			/* !< To store the app. Tx buffer address >*/
	uint8_t 		*pRxBuffer;			/* !< To store the app. Rx buffer address >*/
	uint32_t 		TxLen;				/* !< To store Tx len >*/
	uint32_t 		RxLen;				/* !< To store Rx len >*/
	uint8_t			TxState;			/* !< To store Tx state >*/
	uint8_t			RxState;			/* !< To store Rx state >*/
}SPI_Handle_t;

/*
 * @SPI_DeviceMode
 */
#define SPI_DEVICE_MODE_MASTER							1		// DEVIVE MODE
#define SPI_DEVICE_MODE_SLAVE							0		// DEVIVE MODE

/*
 * @SPI_BUSCONFIG
 */
#define SPI_BUS_CONFIG_FD								1		// Full Duplex
#define SPI_BUS_CONFIG_HD								2		// Half Duplex
#define SPI_BUS_CONFIG_Siplex_TXONLY					3		// Simplex Transmit
#define SPI_BUS_CONFIG_Siplex_RXONLY					4		// Simplex Receive

/*
 * @SPI_SCLKSPEED
 */
#define SPI_SLCK_SPEED_DIV2								0		//Fplk/2
#define SPI_SLCK_SPEED_DIV4								1		//Fplk/4
#define SPI_SLCK_SPEED_DIV8								2		//Fplk/8
#define SPI_SLCK_SPEED_DIV16							3		//Fplk/16
#define SPI_SLCK_SPEED_DIV32							4		//Fplk/32
#define SPI_SLCK_SPEED_DIV64							5		//Fplk/64
#define SPI_SLCK_SPEED_DIV128							6		//Fplk/128
#define SPI_SLCK_SPEED_DIV256							7		//Fplk/256

/*
 * @SPI_DFF
 */
#define SPI_DFF_8BIT									0
#define SPI_DFF_16BIT									1

/*
 * @SPI_CPOL
 */
#define SPI_CPOL_LOW									0
#define SPI_CPOL_HIGH									1

/*
 * @SPI_CPHA
 */
#define SPI_CPHA_LOW									0
#define SPI_CPHA_HIGH									1

/*
 * @SPI_SSM
 */
#define SPI_SSM_DI										0
#define SPI_SSM_EN										1

/*
 * SPI Related status flag definition
 */
#define SPI_TXE_FLAG									(1 << SPI_SR_TXE)
#define SPI_RXNE_FLAG									(1 << SPI_SR_RXNE)
#define SPI_BUSY_FLAG									(1 << SPI_SR_BSY)

/*
 * Possible Application States
 */
#define SPI_READY					0
#define SPI_BUSY_IN_RX				1
#define SPI_BUSY_IN_TX				2

/*
 * Possible SPI Application events
 */
#define SPI_EVENT_TX_CMPLT			1
#define SPI_EVENT_RX_CMPLT			2
#define SPI_EVENT_OVR_ERR			3
#define SPI_EVENT_CRC_ERR			4

/**************************************************************************************
 * 								API Supported by this driver
 * 		For  more information about the APIs check the function definition
 ***************************************************************************************/
										/*(Prototyping)*/
/*Peripheral Clock Setup*/
void SPI_PeriClockControl(SPI_RegDef_t *pSPIx , uint8_t EnorDi);

/*Init and deInit*/
void SPI_Init(SPI_Handle_t *pSPIHandle);
void SPI_DeInit(SPI_RegDef_t *pSPIx);

/*data Send and Receive*/
void SPI_SendData(SPI_RegDef_t *pSPIx , uint8_t *pTxBuffer , uint32_t Len);
void SPI_ReceiveData(SPI_RegDef_t *pSPIx , uint8_t *pRxBuffer , uint32_t Len);

uint8_t SPI_SendDataIT(SPI_Handle_t *pSPIHandle , uint8_t *pTxBuffer , uint32_t Len);
uint8_t SPI_ReceiveDataIT(SPI_Handle_t *pSPIHandle , uint8_t *pRxBuffer , uint32_t Len);

/*IRQ Configuration and ISR handling*/
//void SPI_IRQConfig(uint8_t IRQNumber,uint8_t IRQPriority, uint8_t IRQEnDi);
void SPI_IRQInterruptConfig(uint8_t IRQNumber,  uint8_t EnorDi);
void SPI_IRQPriorityConfig(uint8_t IRQNumber,uint32_t IRQPriority);
void SPI_IRQHandling(SPI_Handle_t *pHandle );

/*Other Peripherals control API*/
void SPI_PeripheralControl(SPI_RegDef_t *pSPIx ,uint8_t EnorDi);
void SPI_SSIConfig(SPI_RegDef_t *pSPIx ,uint8_t EnorDi);
void SPI_SSOEConfig(SPI_RegDef_t *pSPIx ,uint8_t EnorDi);
uint8_t SPI_GetFlagStatus(SPI_RegDef_t *pSPIx , uint32_t FlagName);
void SPI_ClearOVRFlag(SPI_RegDef_t *pSPIx);
void SPI_CloseTransmission(SPI_Handle_t *pSPIHandle);
void SPI_CloseReception(SPI_Handle_t *pSPIHandle);

/*
 APPLICATION Callback
 */
void SPI_ApplicationCallback(SPI_Handle_t *pSPIHandle, uint8_t AppEV);

#endif /* INC_STM32F072XX_SPI_DRIVER_H_ */
