/*
 * stm32f072xx_usart_driver.c
 *
 *  Created on: Jul 31, 2025
 *      Author: Sikandar Mulla
 */

#include "stm32f072xx_usart_driver.h"

uint32_t RCC_GetPCLK1Value(void);

/*****************************************************************************************/
/*
 * @fn					:-USART Peripheral Clock Control (Peripheral Clock Setup)
 *
 * @brief				:-This function enable disable clock peripheral for given USRT port
 *
 * @param[in]			:-
 * @param[in]			:-
 * @param[in]			:-
 *
 * @return				:-none
 *
 * @note				:-
 *
 */
void USART_PeriClockControl(USART_RegDef_t *pUSARTx, uint8_t EnOrDi)
{
	//Enable PCLK For Each port
	if(EnOrDi == Enable)
	{
		if(pUSARTx == USART1)
		{
			USART1_PCLK_EN();
		}else if(pUSARTx == USART2)
		{
			USART2_PCLK_EN();
		}else if(pUSARTx == USART3)
		{
			USART3_PCLK_EN();
		}else if(pUSARTx == USART4)
		{
			USART4_PCLK_EN();
		}else if(pUSARTx == USART5)
		{
			USART5_PCLK_EN();
		}else if(pUSARTx == USART6)
		{
			USART6_PCLK_EN();
		}else if(pUSARTx == USART7)
		{
			USART7_PCLK_EN();
		}else if(pUSARTx == USART8)
		{
			USART8_PCLK_EN();
		}
	}else
	{
		if(pUSARTx == USART1)
		{
			USART1_PCLK_DI();
		}else if(pUSARTx == USART2)
		{
			USART2_PCLK_DI();
		}else if(pUSARTx == USART3)
		{
			USART3_PCLK_DI();
		}else if(pUSARTx == USART4)
		{
			USART4_PCLK_DI();
		}else if(pUSARTx == USART5)
		{
			USART5_PCLK_DI();
		}else if(pUSARTx == USART6)
		{
			USART6_PCLK_DI();
		}else if(pUSARTx == USART7)
		{
			USART7_PCLK_DI();
		}else if(pUSARTx == USART8)
		{
			USART8_PCLK_DI();
		}
	}
}

/*****************************************************************************************/
/*
 * @fn					:-USART Init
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
void USART_Init(USART_Handle_t *pUSARTHandle)
{
	//Temporary variable
		uint32_t tempreg=0;

	/******************************** Configuration of CR1******************************************/

		//Implement the code to enable the Clock for given USART peripheral
		 USART_PeriClockControl(pUSARTHandle->pUSARTx,Enable);

		//Enable USART Tx and Rx engines according to the USART_Mode configuration item
		if ( pUSARTHandle->USART_Config.USART_Mode == USART_MODE_ONLY_Rx)
		{
			//Implement the code to enable the Receiver bit field
			tempreg|= (1 << USART_CR1_RE);
		}else if (pUSARTHandle->USART_Config.USART_Mode == USART_MODE_ONLY_Tx)
		{
			//Implement the code to enable the Transmitter bit field
			tempreg |= ( 1 << USART_CR1_TE );

		}else if (pUSARTHandle->USART_Config.USART_Mode == USART_MODE_TxRx)
		{
			//Implement the code to enable the both Transmitter and Receiver bit fields
			tempreg |= ( ( 1 << USART_CR1_RE) | ( 1 << USART_CR1_TE) );
		}

	    //Implement the code to configure the Word length configuration item
		// Clear both M0 and M1 first
		tempreg &= ~((1 << USART_CR1_M) | (1 << USART_CR1_M1));

		if(pUSARTHandle->USART_Config.USART_WordLength == USART_WORDLEN_9BITS)
		{
		    tempreg |= (1 << USART_CR1_M); // M0 = 1, M1 = 0
		}
		else if(pUSARTHandle->USART_Config.USART_WordLength == USART_WORDLEN_7BITS)
		{
		    tempreg |= (1 << USART_CR1_M1); // M0 = 0, M1 = 1
		}
		// else leave both cleared for 8-bit (default)
	    //Configuration of parity control bit fields
		if ( pUSARTHandle->USART_Config.USART_ParityControl == USART_PARITY_EN_EVEN)
		{
			//Implement the code to enable the parity control
			tempreg |= ( 1 << USART_CR1_PCE);

			//Implement the code to enable EVEN parity
			//Not required because by default EVEN parity will be selected once you enable the parity control

		}else if (pUSARTHandle->USART_Config.USART_ParityControl == USART_PARITY_EN_ODD )
		{
			//Implement the code to enable the parity control
		    tempreg |= ( 1 << USART_CR1_PCE);

		    //Implement the code to enable ODD parity
		    tempreg |= ( 1 << USART_CR1_PS);

		}

	   //Program the CR1 register
		pUSARTHandle->pUSARTx->CR1 = tempreg;

	/******************************** Configuration of CR2******************************************/

		tempreg=0;

		//Implement the code to configure the number of stop bits inserted during USART frame transmission
		tempreg |= pUSARTHandle->USART_Config.USART_NoOfStopBits << USART_CR2_STOP0;

		//Program the CR2 register
		pUSARTHandle->pUSARTx->CR2 = tempreg;

	/******************************** Configuration of CR3******************************************/

		tempreg=0;

		//Configuration of USART hardware flow control
		if ( pUSARTHandle->USART_Config.USART_HWFlowControl == USART_HW_FLOW_CTRL_CTS)
		{
			//Implement the code to enable CTS flow control
			tempreg |= ( 1 << USART_CR3_CTSE);


		}else if (pUSARTHandle->USART_Config.USART_HWFlowControl == USART_HW_FLOW_CTRL_RTS)
		{
			//Implement the code to enable RTS flow control
			tempreg |= ( 1 << USART_CR3_RTSE);

		}else if (pUSARTHandle->USART_Config.USART_HWFlowControl == USART_HW_FLOW_CTRL_CTS_RTS)
		{
			//Implement the code to enable both CTS and RTS Flow control
			tempreg |= ( 1 << USART_CR3_CTSE);
			tempreg |= ( 1 << USART_CR3_RTSE);
		}


		pUSARTHandle->pUSARTx->CR3 = tempreg;

	/******************************** Configuration of BRR(Baudrate register)******************************************/

		//Implement the code to configure the baud rate
		//We will cover this in the lecture. No action required here
		USART_SetBaudRate(pUSARTHandle->pUSARTx,pUSARTHandle->USART_Config.USART_Baud);
		pUSARTHandle->pUSARTx->CR1 |= (1 << USART_CR1_UE);
}

/*****************************************************************************************/
/*
 * @fn					:-USART DeInit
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
void USART_DeInit(USART_Handle_t *pUSARTHandle)
{
	if(pUSARTHandle->pUSARTx == USART1)
	{
		USART1_REG_RESET();
	}else if(pUSARTHandle->pUSARTx == USART2)
	{
		USART2_REG_RESET();
	}else if(pUSARTHandle->pUSARTx == USART3)
	{
		USART3_REG_RESET();
	}else if(pUSARTHandle->pUSARTx == USART4)
	{
		USART4_REG_RESET();
	}else if(pUSARTHandle->pUSARTx == USART5)
	{
		USART5_REG_RESET();
	}else if(pUSARTHandle->pUSARTx == USART6)
	{
		USART6_REG_RESET();
	}else if(pUSARTHandle->pUSARTx == USART7)
	{
		USART7_REG_RESET();
	}else if(pUSARTHandle->pUSARTx == USART8)
	{
		USART8_REG_RESET();
	}
}

/*****************************************************************************************/
/*
 * @fn					:-USART Send Data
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
void USART_SendData(USART_Handle_t *pUSARTHandle, uint8_t *pTxBuffer, uint32_t Len)
{
	uint16_t *pdata;

	for (uint32_t i = 0; i < Len; i++)
	{
		// Wait until TXE flag is set
		while (!USART_GetFlagStatus(pUSARTHandle->pUSARTx, USART_FLAG_TXE));

		if (pUSARTHandle->USART_Config.USART_WordLength == USART_WORDLEN_9BITS)
		{
			pdata = (uint16_t *)pTxBuffer;
			pUSARTHandle->pUSARTx->TDR = (*pdata & (uint16_t)0x01FF);

			if (pUSARTHandle->USART_Config.USART_ParityControl == USART_PARITY_DISABLE)
			{
				pTxBuffer += 2;  // No parity → 9 data bits sent → 2 bytes from buffer
			}
			else
			{
				pTxBuffer += 1;  // Parity used → only 8 bits from buffer
			}
		}
		else
		{
			pUSARTHandle->pUSARTx->TDR = (*pTxBuffer & (uint8_t)0xFF);
			pTxBuffer++;
		}
	}

	// Wait for TC (Transmission Complete) flag
	while (!USART_GetFlagStatus(pUSARTHandle->pUSARTx, USART_FLAG_TC));
}

/*****************************************************************************************/
/*
 * @fn					:-USART Receive Data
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
void  USART_ReceiveData(USART_Handle_t *pUSARTHandle,uint8_t *pRxBuffer, uint32_t Len)
{
	for (uint32_t i = 0; i < Len; i++)
	{
		// Wait until RXNE flag is set
		while (!USART_GetFlagStatus(pUSARTHandle->pUSARTx, USART_FLAG_RXNE));
		if (pUSARTHandle->USART_Config.USART_WordLength == USART_WORDLEN_9BITS)
		{
			if (pUSARTHandle->USART_Config.USART_ParityControl == USART_PARITY_DISABLE)
			{
				// All 9 bits are user data
				*((uint16_t *)pRxBuffer) = (pUSARTHandle->pUSARTx->RDR & (uint16_t)0x01FF);
				pRxBuffer += 2;
			}else
			{
				// 8 bits of user data, 1 bit parity
				*pRxBuffer = (uint8_t)(pUSARTHandle->pUSARTx->RDR & 0xFF);
				pRxBuffer++;
			}
		}else
		{
			if (pUSARTHandle->USART_Config.USART_ParityControl == USART_PARITY_DISABLE)
			{
				// All 8 bits are user data
				*pRxBuffer = (uint8_t)(pUSARTHandle->pUSARTx->RDR & 0xFF);
			}else
			{
				// 7 bits of user data, 1 bit parity
				*pRxBuffer = (uint8_t)(pUSARTHandle->pUSARTx->RDR & 0x7F);
			}
			pRxBuffer++;
		}
	}
}

/*****************************************************************************************/
/*
 * @fn					:-USART Sent Data IT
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
uint8_t USART_SendDataIT(USART_Handle_t *pUSARTHandle,uint8_t *pTxBuffer, uint32_t Len)
{
	uint8_t txstate = pUSARTHandle->TxBusyState;
		if(txstate != USART_BUSY_IN_TX)
		{
			pUSARTHandle->TxLen = Len;
			pUSARTHandle->pTxBuffer = pTxBuffer;
			pUSARTHandle->TxBusyState = USART_BUSY_IN_TX;
			//Implement the code to enable interrupt for TXE
			pUSARTHandle->pUSARTx->CR1 |= ( 1 << USART_CR1_TXEIE);
			//Implement the code to enable interrupt for TC
			pUSARTHandle->pUSARTx->CR1 |= ( 1 << USART_CR1_TCIE);
		}
		return txstate;
}

/*****************************************************************************************/
/*
 * @fn					:-USART Received Data IT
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
uint8_t USART_ReceiveDataIT(USART_Handle_t *pUSARTHandle,uint8_t *pRxBuffer, uint32_t Len)
{
	uint8_t rxstate = pUSARTHandle->RxBusyState;
	if(rxstate != USART_BUSY_IN_RX)
	{
		pUSARTHandle->RxLen = Len;
		pUSARTHandle->pRxBuffer = pRxBuffer;
		pUSARTHandle->RxBusyState = USART_BUSY_IN_RX;
		(void)pUSARTHandle->pUSARTx->RDR;
		//Implement the code to enable interrupt for RXNE
		pUSARTHandle->pUSARTx->CR1 |= ( 1 << USART_CR1_RXNEIE);
	}
	return rxstate;
}

/*****************************************************************************************/
/*
 * @fn					:-USART IRQ Interrupt Config
 *
 * @brief				:-
 *
 * @param[in]			:-
 * @param[in]			:-
 * @param[in]			:-
 *
 * @return				:-none
 *
 * @note				:-
 *
 */
void USART_IRQInterruptConfig(uint8_t IRQNumber, uint8_t EnorDi)
{
	 if (EnorDi == Enable)
	    {
	        if (IRQNumber <= 31)
	        {
	            *NVIC_ISER0 |= (1 << IRQNumber);
	        }
	        else if (IRQNumber <= 63)
	        {
	            *(NVIC_ISER0 + 1) |= (1 << (IRQNumber % 32));
	        }
	        else if (IRQNumber <= 95)
	        {
	            *(NVIC_ISER0 + 2) |= (1 << (IRQNumber % 32));
	        }
	    }
	    else
	    {
	        if (IRQNumber <= 31)
	        {
	            *NVIC_ICER0 |= (1 << IRQNumber);
	        }
	        else if (IRQNumber <= 63)
	        {
	            *(NVIC_ICER0 + 1) |= (1 << (IRQNumber % 32));
	        }
	        else if (IRQNumber <= 95)
	        {
	            *(NVIC_ICER0 + 2) |= (1 << (IRQNumber % 32));
	        }
	    }
}

/*****************************************************************************************/
/*
 * @fn					:-USART Priority Configuration
 *
 * @brief				:-
 *
 * @param[in]			:-
 * @param[in]			:-
 * @param[in]			:-
 *
 * @return				:-none
 *
 * @note				:-
 *
 */
void USART_IRQPriorityConfig(uint8_t IRQNumber, uint32_t IRQPriority)
{
	const uint8_t No_PR_BITS_IMPLEMENTED_t = No_PR_BITS_IMPLEMENTED + 2;

	uint8_t iprx = IRQNumber / 4;
	uint8_t iprx_section = IRQNumber % 4;

	// Shift amount based on which section of the register
	uint8_t shift_amount = (8 * iprx_section) + (8 - No_PR_BITS_IMPLEMENTED_t);

	volatile uint32_t *priority_reg = (volatile uint32_t *)(NVIC_PR_BASE_ADDR + iprx);

	*priority_reg &= ~(0xFF << (8 * iprx_section));  // Clear previous priority
	*priority_reg |= (IRQPriority << shift_amount);  // Set
}

/*****************************************************************************************/
/*
 * @fn					:-USART IRQ Handling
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
void USART_IRQHandling(USART_Handle_t *pUSARTHandle)
{
	 uint32_t temp1, temp2;

	    // -------- TXE --------
	    temp1 = pUSARTHandle->pUSARTx->CR1 & (1 << USART_CR1_TXEIE);
	    temp2 = pUSARTHandle->pUSARTx->ISR & (1 << USART_ISR_TXE);

	    if (temp1 && temp2)
	    {
	        if (pUSARTHandle->TxLen > 0)
	        {
	            if (pUSARTHandle->USART_Config.USART_WordLength == USART_WORDLEN_9BITS)
	            {
	                uint16_t *pdata = (uint16_t *)pUSARTHandle->pTxBuffer;
	                pUSARTHandle->pUSARTx->TDR = (*pdata & 0x01FF);

	                if (pUSARTHandle->USART_Config.USART_ParityControl == USART_PARITY_DISABLE)
	                {
	                    pUSARTHandle->pTxBuffer += 2;
	                    pUSARTHandle->TxLen -= 2;
	                }
	                else
	                {
	                    pUSARTHandle->pTxBuffer += 1;
	                    pUSARTHandle->TxLen -= 1;
	                }
	            }
	            else
	            {
	                pUSARTHandle->pUSARTx->TDR = (*pUSARTHandle->pTxBuffer & 0xFF);
	                pUSARTHandle->pTxBuffer++;
	                pUSARTHandle->TxLen--;
	            }
	        }

	        if (pUSARTHandle->TxLen == 0)
	        {
	            pUSARTHandle->pUSARTx->CR1 &= ~(1 << USART_CR1_TXEIE);
	        }
	    }

	    // -------- TC --------
	    temp1 = pUSARTHandle->pUSARTx->CR1 & (1 << USART_CR1_TCIE);
	    temp2 = pUSARTHandle->pUSARTx->ISR & (1 << USART_ISR_TC);

	    if (temp1 && temp2)
	    {
	        pUSARTHandle->pUSARTx->ICR |= (1 << USART_ICR_TCCF);
	        pUSARTHandle->pUSARTx->CR1 &= ~(1 << USART_CR1_TCIE);
	        pUSARTHandle->TxBusyState = USART_READY;
	        USART_ApplicationEventCallback(pUSARTHandle, USART_EVENT_TX_CMPLT);
	    }

	    // -------- RXNE --------
	    temp1 = pUSARTHandle->pUSARTx->CR1 & (1 << USART_CR1_RXNEIE);
	    temp2 = pUSARTHandle->pUSARTx->ISR & (1 << USART_ISR_RXNE);

	    if (temp1 && temp2)
	    {
	        if (pUSARTHandle->RxLen > 0)
	        {
	            if (pUSARTHandle->USART_Config.USART_WordLength == USART_WORDLEN_9BITS)
	            {
	                if (pUSARTHandle->USART_Config.USART_ParityControl == USART_PARITY_DISABLE)
	                {
	                    *((uint16_t *)pUSARTHandle->pRxBuffer) = (pUSARTHandle->pUSARTx->RDR & 0x01FF);
	                    pUSARTHandle->pRxBuffer += 2;
	                    pUSARTHandle->RxLen -= 2;
	                }
	                else
	                {
	                    *pUSARTHandle->pRxBuffer = (uint8_t)(pUSARTHandle->pUSARTx->RDR & 0xFF);
	                    pUSARTHandle->pRxBuffer += 1;
	                    pUSARTHandle->RxLen -= 1;
	                }
	            }
	            else
	            {
	                if (pUSARTHandle->USART_Config.USART_ParityControl == USART_PARITY_DISABLE)
	                {
	                    *pUSARTHandle->pRxBuffer = (uint8_t)(pUSARTHandle->pUSARTx->RDR & 0xFF);
	                }
	                else
	                {
	                    *pUSARTHandle->pRxBuffer = (uint8_t)(pUSARTHandle->pUSARTx->RDR & 0x7F);
	                }
	                pUSARTHandle->pRxBuffer++;
	                pUSARTHandle->RxLen--;
	            }
	        }

	        if (pUSARTHandle->RxLen == 0)
	        {
	            pUSARTHandle->pUSARTx->CR1 &= ~(1 << USART_CR1_RXNEIE);
	            pUSARTHandle->RxBusyState = USART_READY;
	            USART_ApplicationEventCallback(pUSARTHandle, USART_EVENT_RX_CMPLT);
	        }
	    }
}

/*****************************************************************************************/
/*
 * @fn					:-USART checking flag status
 *
 * @brief				:-
 *
 * @param[in]			:-
 * @param[in]			:-
 * @param[in]			:-
 *
 * @return				:-none
 *
 * @note				:-
 *
 */

uint8_t USART_GetFlagStatus(USART_RegDef_t *pUSARTx, uint8_t StatusFlagName)
{
	if (pUSARTx->ISR & StatusFlagName)
		{
			return 1;
		}
		return 0;
}

/*****************************************************************************************/
/*
 * @fn					:-USART Flag Clearing
 *
 * @brief				:-
 *
 * @param[in]			:-
 * @param[in]			:-
 * @param[in]			:-
 *
 * @return				:-none
 *
 * @note				:-
 *
 */
void USART_ClearFlag(USART_RegDef_t *pUSARTx, uint16_t StatusFlagName)
{
	pUSARTx->ISR |= (1 << StatusFlagName);

}

/*****************************************************************************************/
/*
 * @fn					:-USART  Peripheral Control
 *
 * @brief				:-
 *
 * @param[in]			:-
 * @param[in]			:-
 * @param[in]			:-
 *
 * @return				:-none
 *
 * @note				:-
 */
void USART_PeripheralControl(USART_RegDef_t *pUSARTx, uint8_t EnOrDi)
{
	if (EnOrDi == Enable)
	{
		pUSARTx->CR1 |= (1 << USART_CR1_UE);  // Bit 13: UE
	}else
	{
		pUSARTx->CR1 &= ~(1 << USART_CR1_UE);
	}
}

/*****************************************************************************************/
/*
 * @fn					:-USART Baud Rate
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
void USART_SetBaudRate(USART_RegDef_t *pUSARTx, uint32_t BaudRate)
{
	uint32_t PCLKx;
	uint32_t usartdiv;
	uint32_t M_part, F_part;
	uint32_t tempreg = 0;
	// Only USART2,3,4,5 are on APB1 in STM32F072
//	if(pUSARTx == USART1)
//	{
//		// USART1 is on APB2, not present in STM32F072RB
//		return;
//	}else
//	{
//
//	}
	PCLKx = RCC_GetPCLK1Value();
	// Check OVER8 bit
	if(pUSARTx->CR1 & (1 << USART_CR1_OVER8))
	{
		usartdiv = ((25 * PCLKx) / (2 * BaudRate));
	}else
	{
		usartdiv = ((25 * PCLKx) / (4 * BaudRate));
	}
	// Mantissa
	M_part = usartdiv / 100;
	tempreg |= M_part << 4;
	// Fraction
	F_part = usartdiv - (M_part * 100);
	if(pUSARTx->CR1 & (1 << USART_CR1_OVER8))
	{
		F_part = (((F_part * 8) + 50) / 100) & 0x07;
	}else
	{
		F_part = (((F_part * 16) + 50) / 100) & 0x0F;
	}
	tempreg |= F_part;
	pUSARTx->BRR = tempreg;
}

/*****************************************************************************************/
/*
 * @fn					:-USART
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
__weak void USART_ApplicationEventCallback(USART_Handle_t *pUSARTHandle,uint8_t event)
{

}


/*****************************************************************************************/
/**********************************HELPER FUNCTION****************************************/
/*****************************************************************************************/

/*****************************************************************************************/

/*****************************************************************************************/

/*****************************************************************************************/

/*****************************************************************************************/

/*****************************************************************************************/

/*****************************************************************************************/

