/*
 * stm32f072xx_spi_driver.c
 *
 *  Created on: Jun 19, 2025
 *      Author: Sikandar Mulla
 */


#include "stm32f072xx_spi_driver.h"

static void spi_txe_interrupt_handle(SPI_Handle_t *pHandle);
static void spi_rxne_interrupt_handle(SPI_Handle_t *pHandle);
static void spi_ovr_err_interrupt_handle(SPI_Handle_t *pHandle);

/*****************************************************************************************/
/*
 * @fn					:-Peripheral Clock Control
 *
 * @brief				:-This function enable disable clock peripheral for given SPI port
 *
 * @param[in]			:-Base address of SPI peripheral
 * @param[in]			:- Enable Disable macros
 * @param[in]			:-
 *
 * @return				:-none
 *
 * @note				:-none
 *
*/
void SPI_PeriClockControl(SPI_RegDef_t *pSPIx , uint8_t EnorDi)
{
	//Enable PCLK For Each port
		if(EnorDi == Enable)
		{
			if(pSPIx == SPI1)
			{
				SPI1_PCLK_EN();
			}else if(pSPIx == SPI2)
			{
				SPI2_PCLK_EN();
			}
		}else
		{
			if(pSPIx == SPI1)
			{
				SPI1_PCLK_DI();
			}else if(pSPIx == SPI2)
			{
				SPI2_PCLK_DI();
			}
		}
}

/*****************************************************************************************/
/*
 * @fn					:-SPI Initialization
 *
 * @brief				:-This function Initialization for given SPI port
 *
 * @param[in]			:-
 * @param[in]			:-
 * @param[in]			:-
 *
 * @return				:-none
 *
 * @note				:-none
 *
*/
void SPI_Init(SPI_Handle_t *pSPIHandle)
{
	// Enable SPI peripheral Control
	SPI_PeriClockControl(pSPIHandle->pSPIx, Enable);
	// Lets Config SPI_CR1 Reg.
	uint32_t tempreg = 0;
	// Confige Device Mode as Master
	tempreg |= pSPIHandle->SPIConfig.SPI_DeviceMode << SPI_CR1_MODE;
	// Config Bus Simplex/Duplex/Half duplex
	if(pSPIHandle->SPIConfig.SPI_BusConfig == SPI_BUS_CONFIG_FD)
	{
		// BIDI Mode should be cleared
		tempreg &=  ~(1<< SPI_CR1_BIDIMODE);
	}else if(pSPIHandle->SPIConfig.SPI_BusConfig == SPI_BUS_CONFIG_HD)
	{
		// BIDI Mode should be set
		tempreg |=  (1<< SPI_CR1_BIDIMODE);
	}else if (pSPIHandle->SPIConfig.SPI_BusConfig == SPI_BUS_CONFIG_Siplex_RXONLY)
	{
		// BIDI Mode should be cleared
		tempreg &=  ~(1<< SPI_CR1_BIDIMODE);
		// Rx bit must be set
		tempreg |=  (1<< SPI_CR1_RXONLY);
	}
	// configure the spi serial clcok speed (baud rate)
	tempreg |= pSPIHandle->SPIConfig.SPI_SclkSpeed << SPI_CR1_BR;
	// Configure the DFF
	tempreg |= pSPIHandle->SPIConfig.SPI_DFF << SPI_CR1_DFF;
	// Configure the CPOL
	tempreg |= pSPIHandle->SPIConfig.SPI_CPOL << SPI_CR1_CPOL;
	// Configure The CPHA
	tempreg |= pSPIHandle->SPIConfig.SPI_CPHA << SPI_CR1_CPHA;
	// Store all these value of tempreg to CR1 For Configuration of CR1 Reg.
	pSPIHandle->pSPIx->CR1 = tempreg;
}

/*****************************************************************************************/
/*
 * @fn					:- SPI De-initialization
 *
 * @brief				:-This function De-Initialize given SPI port
 *
 * @param[in]			:-
 * @param[in]			:-
 * @param[in]			:-
 *
 * @return				:-none
 *
 * @note				:-none
 *
*/
void SPI_DeInit(SPI_RegDef_t *pSPIx)
{
	if(pSPIx == SPI1)
	{
		SPI1_REG_RESET();
	}else if(pSPIx == SPI2)
	{
		SPI2_REG_RESET();
	}
}

/*****************************************************************************************/
/*
 * @fn					:- Checking Flag status
 *
 * @brief				:-
 *
 * @param[in]			:-
 * @param[in]			:-
 * @param[in]			:-
 *
 * @return				:-none
 *
 * @note				:-none
 *
*/

uint8_t SPI_GetFlagStatus(SPI_RegDef_t *pSPIx , uint32_t FlagName)
{
	if(pSPIx->SR & FlagName)
	{
		return FLAG_SET;
	}
	return FLAG_RESET;
}

/*****************************************************************************************/
/*
 * @fn					:-
 *
 * @brief				:-
 *
 * @param[in]			:-
 * @param[in]			:-
 * @param[in]			:-
 *
 * @return				:-none
 *
 * @note				:-none
 *
*/
void SPI_SendData(SPI_RegDef_t *pSPIx , uint8_t *pTxBuffer , uint32_t Len)
{
	while(Len > 0)
	{
		// 1. Wait until TXE is Set
		/*while(!(pSPIx->SR & (1 << 1)))
		{

		}*/ // Instead of doing this we can use flag status function
		while(SPI_GetFlagStatus(pSPIx, SPI_TXE_FLAG) == FLAG_RESET);
		// 2. Check the DFF bit in CR1
		if ( (pSPIx->CR1 & (1 << SPI_CR1_DFF)))
		{
			// 16 bit DFF
			//1.Load the data in to the DR
			pSPIx->DR = *((uint16_t*)pTxBuffer);   //At the time of defination  we use 8bit uint buffer thats why we typecasted with dereferebce
			Len--;
			Len--;      // reducing data length 2 times because of 16 bit data buffer (2 bytes)
			(uint16_t*)pTxBuffer++;
		}else
		{
			// 8bit data
			pSPIx->DR = *(pTxBuffer); // defaultly 8 bit data
			Len--;
			pTxBuffer++;
		}
	}
}

/*****************************************************************************************/
/*
 * @fn					:-   SPI Receive data function API
 *
 * @brief				:-
 *
 * @param[in]			:-
 * @param[in]			:-
 * @param[in]			:-
 *
 * @return				:-none
 *
 * @note				:-none
 *
*/
void SPI_ReceiveData(SPI_RegDef_t *pSPIx , uint8_t *pRxBuffer , uint32_t Len)
{
	while(Len > 0)
		{
			// 1. Wait until RXNE is Set
			while(SPI_GetFlagStatus(pSPIx, SPI_RXNE_FLAG) == FLAG_RESET);
			// 2. Check the DFF bit in CR1
			if ( (pSPIx->CR1 & (1 << SPI_CR1_DFF)))
			{
				// 16 bit DFF
				//1.Load the data in DR to the RX_Buffer
			  *((uint16_t*)pRxBuffer) = pSPIx->DR;   //At the time of defination  we use 8bit uint buffer thats why we typecasted with dereferebce
				Len--;
				Len--;      // reducing data length 2 times because of 16 bit data buffer (2 bytes)
				(uint16_t*)pRxBuffer++;
			}else
			{
				// 8bit data
				 *(pRxBuffer) = pSPIx->DR; // defautly 8 bit data
				Len--;
				pRxBuffer++;
			}
		}
}

/*****************************************************************************************/
/*
 * @fn					:-   SPI Send data interrupt function API
 *
 * @brief				:-
 *
 * @param[in]			:-
 * @param[in]			:-
 * @param[in]			:-
 *
 * @return				:-state variable
 *
 * @note				:-none
 *
*/
uint8_t SPI_SendDataIT(SPI_Handle_t *pSPIHandle , uint8_t *pTxBuffer , uint32_t Len)
{
	uint8_t state = pSPIHandle->TxState;
	if(state |= SPI_BUSY_IN_TX )
	{
	// 1. Save the Tx buffer address and len information in some global variable.
	pSPIHandle->pTxBuffer = pTxBuffer;
	pSPIHandle->TxLen     = Len;
	// 2. Mark the SPI State as buy in transmission so that no other code can take over same SPI peripheral until transmission is over.
	pSPIHandle->TxState   = SPI_BUSY_IN_TX;
	// 3. Enable the TXEIE Control bit to get interrupt wheneveTXE flag is set in SR.
	pSPIHandle->pSPIx->CR2 |= (1 << SPI_CR2_TXEIE);
	}
	return state;
}

/*****************************************************************************************/
/*
 * @fn					:-   SPI Receive data interrupt function API
 *
 * @brief				:-
 *
 * @param[in]			:-
 * @param[in]			:-
 * @param[in]			:-
 *
 * @return				:-state variable
 *
 * @note				:-none
 *
*/
uint8_t SPI_ReceiveDataIT(SPI_Handle_t *pSPIHandle , uint8_t *pRxBuffer , uint32_t Len)
{
	uint8_t state = pSPIHandle->RxState;
	if(state |= SPI_BUSY_IN_RX )
	{
	// 1. Save the Tx buffer address and len information in some global variable.
	pSPIHandle->pRxBuffer = pRxBuffer;
	pSPIHandle->RxLen     = Len;
	// 2. Mark the SPI State as buy in transmission so that no other code can take over same SPI peripheral until transmission is over.
	pSPIHandle->RxState   = SPI_BUSY_IN_RX;
	// 3. Enable the TXEIE Control bit to get interrupt wheneveTXE flag is set in SR.
	pSPIHandle->pSPIx->CR2 |= (1 << SPI_CR2_RXNEIE);
	}
	return state;
}

/*****************************************************************************************/
/*
 * @fn					:-
 *
 * @brief				:-
 *
 * @param[in]			:-
 * @param[in]			:- Enable Disable macros
 * @param[in]			:-
 *
 * @return				:-none
 *
 * @note				:- May be modify properly as per SPI or may not be used
 *
*/
void SPI_IRQInterruptConfig(uint8_t IRQNumber,  uint8_t EnorDi)
{
	if (EnorDi == Enable)
		{
			if(IRQNumber <= 31)
			{
					//program for ISER0 Resistor
				*NVIC_ISER0 |= (1 << IRQNumber);
			}/*else if(IRQNumber >31 && IRQNumber <64) //32 to 63
			{
				//program for ISER1 Resistor
				*NVIC_ISER1 |= (1 << IRQNumber %32);
			}else if (IRQNumber >= 64 && IRQNumber <96) //64 to 95
			{
				//program ISER2 Resistor
				*NVIC_ISER2 |= (1 << IRQNumber %64);
			}*/
		}else
		{
			if(IRQNumber <= 31)
			{
				//program for ICER0 Resistor
				*NVIC_ICER0 |= (1 << IRQNumber);
			}/*else if(IRQNumber >31 && IRQNumber <64) //32 to 63
			{
				//program for ICER1 Resistor
				*NVIC_ICER1 |= (1 << IRQNumber %32);
			}else if (IRQNumber >= 64 && IRQNumber <96) //64 to 95
			{
				//program ICER2 Resistor
				*NVIC_ICER2 |= (1 << IRQNumber %64);
			}*/
		}
}

/*****************************************************************************************/
/*
 * @fn					:-
 *
 * @brief				:-
 *
 * @param[in]			:-
 * @param[in]			:- Enable Disable macros
 * @param[in]			:-
 *
 * @return				:-none
 *
 * @note				:-May be modify properly as per SPI or may not be used
 *
*/
void SPI_IRQPriorityConfig(uint8_t IRQNumber,uint32_t IRQPriority)
{
	uint8_t iprx = IRQNumber / 4;
	uint8_t iprx_section = IRQNumber % 4;
	uint8_t shift_amount = (8 * iprx_section) + (8 - No_PR_BITS_IMPLEMENTED);
	//*(NVIC_PR_BASE_ADDR + (iprx * 4)) &= ~(0x03 << shift_amount);
	*(NVIC_PR_BASE_ADDR + (iprx * 4)) &= ~(0xFF << (8 * iprx_section));
	*(NVIC_PR_BASE_ADDR + (iprx * 4)) |= (IRQPriority << shift_amount);
}

/*****************************************************************************************/
/*
 * @fn					:-
 *
 * @brief				:-
 *
 * @param[in]			:-
 * @param[in]			:- Enable Disable macros
 * @param[in]			:-
 *
 * @return				:-none
 *
 * @note				:-May be modify properly as per SPI
 *
*/
void SPI_IRQHandling(SPI_Handle_t *pSPIHandle )
{
	uint8_t temp1,temp2;
	// first lets checks for txe
	temp1 = pSPIHandle->pSPIx->SR & (1 << SPI_SR_TXE);
	temp2 = pSPIHandle->pSPIx->CR2 & (1 << SPI_CR2_TXEIE);
	if (temp1 & temp2)
	{
		// handle txe
		spi_txe_interrupt_handle(pSPIHandle);
	}
	// check for rxne
	temp1 = pSPIHandle->pSPIx->SR & (1 << SPI_SR_RXNE);
	temp2 = pSPIHandle->pSPIx->CR2 & (1 << SPI_CR2_RXNEIE);
	if (temp1 && temp2)
	{
		//handle rxne
		spi_rxne_interrupt_handle(pSPIHandle);
	}
	//check for ovr flag
	temp1 = pSPIHandle->pSPIx->SR & (1 << SPI_SR_OVR);
	temp2 = pSPIHandle->pSPIx->CR2 & (1 << SPI_CR2_ERRIE);
	if (temp1 && temp2)
	{
		//handle over run error
		spi_ovr_err_interrupt_handle(pSPIHandle);
	}
}


/*****************************************************************************************/
/* File specific function not useful for user on used for interrupt handle  */
/*****************************************************************************************/
static void spi_txe_interrupt_handle(SPI_Handle_t *pSPIHandle)
{
	//  Check the DFF bit in CR1
		if ( (pSPIHandle->pSPIx->CR1 & (1 << SPI_CR1_DFF)))
		{
			// 16 bit DFF
			//1.Load the data in to the DR
			pSPIHandle->pSPIx->DR = *((uint16_t*)pSPIHandle->pTxBuffer);   //At the time of defination  we use 8bit uint buffer thats why we typecasted with dereferebce
			pSPIHandle->TxLen--;
			pSPIHandle->TxLen--;      // reducing data length 2 times because of 16 bit data buffer (2 bytes)
			(uint16_t*)pSPIHandle->pTxBuffer++;
		}else
		{
			// 8bit data
			pSPIHandle->pSPIx->DR = *(pSPIHandle->pTxBuffer); // defaultly 8 bit data
			pSPIHandle->TxLen--;
			pSPIHandle->pTxBuffer++;
		}
		if (!pSPIHandle->TxLen)
		{
			//TxLen is zero , so close the spi communication and information the application that
			//Tx is over.
			// this prevents interrupt from setting up of TXE flag
			SPI_CloseTransmission(pSPIHandle);
			SPI_ApplicationCallback(pSPIHandle,SPI_EVENT_TX_CMPLT);
		}
}
static void spi_rxne_interrupt_handle(SPI_Handle_t *pSPIHandle)
{
	// Check the DFF bit in CR1
		if ( (pSPIHandle->pSPIx->CR1 & (1 << 11)))
		{
			// 16 bit DFF
			//1.Load the data in to the DR
			 *((uint16_t*)pSPIHandle->pRxBuffer) = (uint16_t) pSPIHandle->pSPIx->DR;   //At the time of defination  we use 8bit uint buffer thats why we typecasted with dereferebce
			pSPIHandle->RxLen-=2;			// reducing data length 2 times because of 16 bit data buffer (2 bytes)
			pSPIHandle->pRxBuffer--;
			pSPIHandle->pRxBuffer--;
		}else
		{
			// 8bit data
			*(pSPIHandle->pRxBuffer) = (uint8_t)pSPIHandle->pSPIx->DR;  // defaultly 8 bit data
			pSPIHandle->RxLen--;
			pSPIHandle->pRxBuffer++;
		}
		if (!pSPIHandle->RxLen)
		{
			//TxLen is zero , so close the spi communication and information the application that
			//Tx is over.
			// this prevents interrupt from setting up of TXE flag
			SPI_CloseReception(pSPIHandle);
			SPI_ApplicationCallback(pSPIHandle,SPI_EVENT_RX_CMPLT);
		}
}
static void spi_ovr_err_interrupt_handle(SPI_Handle_t *pSPIHandle)
{
	uint8_t temp;
	// 1. Clear the ovr flag
	if(pSPIHandle->TxState |= SPI_BUSY_IN_TX)
	{
		temp = pSPIHandle->pSPIx->DR;
		temp = pSPIHandle->pSPIx->SR;
	}
	(void)temp;
	// 2. Inform the application

	SPI_ApplicationCallback(pSPIHandle,SPI_EVENT_OVR_ERR);
}

/*****************************************************************************************/
/*****************************************************************************************/

void SPI_CloseTransmission(SPI_Handle_t *pSPIHandle)
{
	pSPIHandle->pSPIx->CR2 &= ~(1 << SPI_CR2_TXEIE);
	pSPIHandle->pTxBuffer = NULL;
	pSPIHandle->TxLen = 0;
	pSPIHandle->TxState = SPI_READY;
}
/*****************************************************************************************/

void SPI_CloseReception(SPI_Handle_t *pSPIHandle)
{
	pSPIHandle->pSPIx->CR2 &= ~(1 << SPI_CR2_RXNEIE);
	pSPIHandle->pRxBuffer = NULL;
	pSPIHandle->RxLen = 0;
	pSPIHandle->RxState = SPI_READY;
}
/*****************************************************************************************/
void SPI_ClearOVRFlag(SPI_RegDef_t *pSPIx)
{
	uint8_t temp;
	temp = pSPIx->DR;
	temp = pSPIx->SR;
	(void)temp;
}
/*****************************************************************************************/
__weak void SPI_ApplicationCallback(SPI_Handle_t *pSPIHandle, uint8_t AppEV)
{
	//  this is a weak implementation. the application may override this function.
}

/*****************************************************************************************/
/*****************************************************************************************/
/*
 * @fn					:- SPI Peripheral control
 *
 * @brief				:-
 *
 * @param[in]			:-
 * @param[in]			:-
 * @param[in]			:-
 *
 * @return				:-none
 *
 * @note				:-none
 *
*/
void SPI_PeripheralControl(SPI_RegDef_t *pSPIx ,uint8_t EnorDi)
{
	if(EnorDi == Enable)
	{
		pSPIx->CR1 |= (1<< SPI_CR1_SPE);
	}else
	{
		pSPIx->CR1 &= ~(1<< SPI_CR1_SPE);
	}
}

/*****************************************************************************************/
/*
 * @fn					:- SPI_SSI Configuration
 *
 * @brief				:-
 *
 * @param[in]			:-
 * @param[in]			:-
 * @param[in]			:-
 *
 * @return				:-none
 *
 * @note				:-none
 *
*/
void SPI_SSIConfig(SPI_RegDef_t *pSPIx ,uint8_t EnorDi)
{
	if(EnorDi == Enable)
	{
		pSPIx->CR1 |= (1<< SPI_CR1_SSI);
	}else
	{
		pSPIx->CR1 &= ~(1<< SPI_CR1_SSI);
	}
}

/*****************************************************************************************/
/*
 * @fn					:- SPI_SSOE Configuration
 *
 * @brief				:-
 *
 * @param[in]			:-
 * @param[in]			:-
 * @param[in]			:-
 *
 * @return				:-none
 *
 * @note				:-none
 *
*/
void SPI_SSOEConfig(SPI_RegDef_t *pSPIx ,uint8_t EnorDi)
{
	if(EnorDi == Enable)
		{
			pSPIx->CR2 |= (1<< SPI_CR2_SSOE);
		}else
		{
			pSPIx->CR2 &= ~(1<< SPI_CR2_SSOE);
		}
}
