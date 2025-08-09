/*
 * stm32f072xx_i2c_driver.c
 *
 *  Created on: Jul 15, 2025
 *      Author: Sikandar Mulla
 */
#include "stm32f072xx_i2c_driver.h"
#define RX_BUFFER_SIZE 64

uint16_t AHB_PreScalar[8] = {2,4,8,16,64,128,256,512};
uint16_t APB1_PreScalar[4] = {2,4,8,16};
uint8_t slaveTxBuffer[] = "STM32 Slave Response";
static uint8_t slaveTxIndex = 0;
static uint8_t rx_buffer[RX_BUFFER_SIZE];
static volatile uint8_t rx_index = 0;

void store_slave_received_data(uint8_t data);
void clear_rx_buffer(void);
void I2C_SetTiming(I2C_Handle_t *pI2CHandle);
static void I2C_GeneratesStartCondition(I2C_RegDef_t *pI2Cx);
void I2C_GenerateStartRead(I2C_Handle_t *pI2CHandle);
uint8_t get_next_slave_data(void);
//static void I2C_ExecuteAddressPhaseWrite(I2C_RegDef_t *pI2Cx, uint8_t SlaveAddr);
//static void I2C_ExecuteAddressPhaseRead(I2C_RegDef_t *pI2Cx, uint8_t SlaveAddr);
//static void I2C_ClearAddrFlag(I2C_RegDef_t *pI2Cx);
//static void I2C_MasterHandleRXNEInterrupt(I2C_Handle_t *pI2CHandle );
//static void I2C_MasterHandleTXEInterrupt(I2C_Handle_t *pI2CHandle );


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

uint8_t I2C_GetFlagStatus(I2C_RegDef_t *pI2Cx , uint32_t FlagName)
{
	if(pI2Cx->ISR & FlagName)
	{
		return FLAG_SET;
	}
	return FLAG_RESET;
}


/*****************************************************************************************/
/*
 * @fn					:-I2C Peripheral Clock Control (Peripheral Clock Setup)
 *
 * @brief				:-This function enable disable clock peripheral for given I2C port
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
void I2C_PeriClockControl(I2C_RegDef_t *pI2Cx , uint8_t EnorDi)
{
	//Enable PCLK For Each port
			if(EnorDi == Enable)
			{
				if(pI2Cx == I2C1)
				{
					I2C1_PCLK_EN();
				}else if(pI2Cx == I2C2)
				{
					I2C2_PCLK_EN();
				}
			}else
			{
				if(pI2Cx == I2C1)
				{
					I2C1_PCLK_DI();
				}else if(pI2Cx == I2C2)
				{
					I2C2_PCLK_DI();
				}
			}
}

/*****************************************************************************************/
/*
 * @fn					:-Init I2C
 *
 * @brief				:-This function is for given I2C Initialization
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
void I2C_Init(I2C_Handle_t *pI2CHandle)
{
	//1. Enable I2C peripheral Control
	I2C_PeriClockControl(pI2CHandle->pI2Cx, Enable);
	//2. Disable I2C before Configuration.
	//uint32_t tempreg = 0;
	pI2CHandle->pI2Cx->CR1 &= ~(I2C_CR1_PE);
	//4. Configuring Timing Reg.
	// TIMINGR = 0x2000090E; for 100KHz,PCLK = 48MHz
	// >. Configure timing
	I2C_SetTiming(pI2CHandle);
	// program the device own address
	pI2CHandle->pI2Cx->OAR1 &= ~(1 << 15); // 7-bit mode
	pI2CHandle->pI2Cx->OAR1 |= (pI2CHandle->I2C_Config.I2C_DeviceAddress << 1);
	pI2CHandle->pI2Cx->OAR1 |= (1 << 15); // OA1EN
	//5. Enable I2C Peripheral
	pI2CHandle->pI2Cx->CR1 |= (I2C_CR1_PE);

	// 4. ACK Control
	if (pI2CHandle->I2C_Config.I2C_ACKControl == I2C_ACK_ENABLE)
	{
		pI2CHandle->pI2Cx->CR2 |= I2C_CR2_NACK;
	}
	else
	{
		pI2CHandle->pI2Cx->CR2 &= ~I2C_CR2_NACK;
	}
}

/*****************************************************************************************/
/*
 * @fn					:-DeInit I2C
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
void I2C_DeInit(I2C_RegDef_t *pI2Cx)
{
	if(pI2Cx == I2C1)
	{
		I2C1_REG_RESET();
	}else if(pI2Cx == I2C2)
	{
		I2C2_REG_RESET();
	}
}


/*****************************************************************************************/
/*
 * @fn					:-data Send
 *
 * @brief				:-This function Send Data as a Master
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
void I2C_MasterSendData(I2C_Handle_t *pI2CHandle, uint8_t *pTxBuffer, uint8_t Len, uint8_t SlaveAddr,uint8_t Sr)
{
	// 1. Generate START condition
		    I2C_GeneratesStartCondition(pI2CHandle->pI2Cx);

		    // 2. Wait for START to be generated
		    while (!(pI2CHandle->pI2Cx->ISR & I2C_ISR_TXIS) &&
		           !(pI2CHandle->pI2Cx->ISR & I2C_ISR_NACKF));

	//I2C_GeneratesStartCondition(pI2CHandle->pI2Cx);
	//2. Confirm  the start generate is completed by checking the Busy Flag in the ISR
	while(I2C_GetFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_BUSY));

	// Corrected Code
	uint32_t tempreg = 0;
	tempreg |= (SlaveAddr << 1);               // 7-bit address
	tempreg |= (Len << I2C_CR2_NBYTES_Pos);    // number of bytes
	tempreg &= ~(I2C_CR2_RD_WRN);              // write mode
	tempreg |= I2C_CR2_START;                  // generate START
	pI2CHandle->pI2Cx->CR2 = tempreg;

	for (uint8_t i = 0; i < Len; i++)
		    {

				//6. Send the data untill len become 0
				while (Len > 0)
				{
					while (! I2C_GetFlagStatus(pI2CHandle->pI2Cx,I2C_FLAG_TXE));	// wait till TXE is set
					pI2CHandle->pI2Cx->TXDR = *pTxBuffer;
					pTxBuffer++;
					Len--;
					if ( i == (Len - 1))
					{
						// Last byte: generate STOP
						if (Sr == I2C_DISABLE_SR)
							pI2CHandle->pI2Cx->CR2 |= I2C_CR2_STOP;
					}
				}
		    }
	//7. When len become 0 wait for TXE =1 and BTF =1 before generating the STOP condition
	//Note:- TXE=1 , BTF=1, Means that both SR and DR are empty and next transmission should begin
	//when BTF=1 SCL will be stretched (Pulled to LOW)
	while (! I2C_GetFlagStatus(pI2CHandle->pI2Cx,I2C_FLAG_TXE));

	while (! I2C_GetFlagStatus(pI2CHandle->pI2Cx,I2C_FLAG_TC_BTF));
	//8. Generating STOP condition and master need not to wait for the completion of stop condition
	//Note:- Generating STOP, automatically clears the BTF
	I2C_GeneratesStopCondition(pI2CHandle->pI2Cx);
}

/*****************************************************************************************/
/*
 * @fn					:-data Receive
 *
 * @brief				:-This function Send Data as a Master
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
void I2C_MasterReceiveData(I2C_Handle_t *pI2CHandle, uint8_t *pRxBuffer, uint8_t Len, uint8_t SlaveAddr,uint8_t Sr)
{
	// 1. Generate START condition
	    I2C_GeneratesStartCondition(pI2CHandle->pI2Cx);

	    // 2. Wait for START to be generated
	    while (!(pI2CHandle->pI2Cx->ISR & I2C_ISR_TXIS) &&
	           !(pI2CHandle->pI2Cx->ISR & I2C_ISR_NACKF));

	    // 3. Send slave address with read direction
	    pI2CHandle->pI2Cx->CR2 = (SlaveAddr << 1) | (Len << 16) | I2C_CR2_START | I2C_CR2_RD_WRN;

	    // 4. Read data bytes
	    for (uint8_t i = 0; i < Len; i++)
	    {
	        while (!(pI2CHandle->pI2Cx->ISR & I2C_ISR_RXNE));  // wait for RXNE

	        pRxBuffer[i] = pI2CHandle->pI2Cx->RXDR;

	        if (i == (Len - 1))
	        {
	            // Last byte: generate STOP
	            if (Sr == I2C_DISABLE_SR)
	                pI2CHandle->pI2Cx->CR2 |= I2C_CR2_STOP;
	        }
	    }

	    // Wait for STOP to be sent
	    while (!(pI2CHandle->pI2Cx->ISR & I2C_ISR_STOPF));
	    pI2CHandle->pI2Cx->ICR |= I2C_ICR_STOPCF;  // clear STOP flag
}

/*****************************************************************************************/
/*
 * @fn					:-data Send Interrupt Function(API)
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
uint8_t I2C_MasterSendDataIT(I2C_Handle_t *pI2CHandle, uint8_t *pTxBuffer, uint8_t Len, uint8_t SlaveAddr,uint8_t Sr)
{
	uint8_t BusyState = pI2CHandle ->TxRxState;
	if((BusyState != I2C_BUSY_IN_TX) && (BusyState != I2C_BUSY_IN_RX))
	{
		pI2CHandle->pTxBuffer = pTxBuffer;
		pI2CHandle->TxLen = Len;
		pI2CHandle->TxRxState = I2C_BUSY_IN_TX;
		pI2CHandle->DevAddr = SlaveAddr;
		pI2CHandle->Sr = Sr;
	  // 2. Configure I2C CR2 register
		uint32_t tempreg = 0;
		tempreg |= (SlaveAddr << 1);                // 7-bit address
		tempreg &= ~I2C_CR2_RD_WRN;                 // Write direction
		tempreg |= (Len << I2C_CR2_NBYTES_Pos);     // Number of bytes to send
		if (Sr == I2C_DISABLE_SR)
			tempreg |= I2C_CR2_AUTOEND;             // Auto STOP after last byte

		// Implement code to Generate Start Condition
		I2C_GeneratesStartCondition(pI2CHandle->pI2Cx);
		//Implement code to enable ITBUFEN control bit
		pI2CHandle->pI2Cx->CR1 |= (1 << I2C_CR1_TXIE);
		//Implement Interrupt event control bit
		pI2CHandle->pI2Cx->CR1 |= ((I2C_CR1_ADDRIE) | (I2C_CR1_TCIE) | (I2C_CR1_STOPIE) | (I2C_CR1_NACKIE));
		//Implement Code  to enable I
		pI2CHandle->pI2Cx->CR1 |= (1 << I2C_CR1_ERRIE);
	}
	return BusyState;
}

/*****************************************************************************************/
/*
 * @fn					:-data Receive Interrupt Function (API)
 *
 * @brief				:-This function enable disable clock peripheral for given SPI port
 *
 * @param[in]			:-Base address of SPI peripheral
 * @param[in]			:- Enable Disable macros
 * @param[in]			:-
 *
 * @return				:-none
 *
 * @note				:-
 *
 */
uint8_t I2C_MasterReceiveDataIT(I2C_Handle_t *pI2CHandle, uint8_t *pRxBuffer, uint8_t Len, uint8_t SlaveAddr,uint8_t Sr)
{
	int8_t busystate = pI2CHandle->TxRxState;

		if( (busystate != I2C_BUSY_IN_TX) && (busystate != I2C_BUSY_IN_RX))
		{
			pI2CHandle->pRxBuffer = pRxBuffer;
			pI2CHandle->RxLen = Len;
			pI2CHandle->TxRxState = I2C_BUSY_IN_RX;
			pI2CHandle->RxSize = Len;
			pI2CHandle->DevAddr = SlaveAddr;
			pI2CHandle->Sr = Sr;

			// Enable I2C interrupt sources
			pI2CHandle->pI2Cx->CR1 |= (1 << I2C_CR1_RXIE);      // RX interrupt
			pI2CHandle->pI2Cx->CR1 |= (1 << I2C_CR1_TCIE);    // Transfer complete
			pI2CHandle->pI2Cx->CR1 |= (1 << I2C_CR1_STOPIE);   // STOP detection
			pI2CHandle->pI2Cx->CR1 |= (1 << I2C_CR1_NACKIE);   // NACK detection
			pI2CHandle->pI2Cx->CR1 |= (1 << I2C_CR1_ERRIE);    // Error interrupt
			pI2CHandle->pI2Cx->CR1 |= (1 << I2C_CR1_ADDRIE);   // Address match

			// Generate Start condition and send address
			I2C_GenerateStartRead(pI2CHandle);  // You must write this function
		}

		return busystate;
}

/*****************************************************************************************/
/*
 * @fn					:-IRQ Configuration and ISR handling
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
void I2C_IRQInterruptConfig(uint8_t IRQNumber,  uint8_t EnorDi)
{
	if (EnorDi == Enable)
	    {
	        if (IRQNumber <= 31)
	        {
	            // Enable interrupt in NVIC ISER0
	            *NVIC_ISER0 |= (1 << IRQNumber);
	        }
	    }
	    else
	    {
	        if (IRQNumber <= 31)
	        {
	            // Disable interrupt in NVIC ICER0
	            *NVIC_ICER0 |= (1 << IRQNumber);
	        }
	    }
}

/*****************************************************************************************/
/*
 * @fn					:-I2C IRQ Priority Configuration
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
void I2C_IRQPriorityConfig(uint8_t IRQNumber,uint32_t IRQPriority)
{
	uint8_t iprx = IRQNumber / 4;
	uint8_t iprx_section = IRQNumber % 4;
	uint8_t shift_amount = (8 * iprx_section) + (8 - No_PR_BITS_IMPLEMENTED);
	// clear existing priority
	//*(NVIC_PR_BASE_ADDR + iprx ) &= ~(0xff << (8 * amount));
	*(NVIC_PR_BASE_ADDR + iprx) &= ~(0xFF << (8 * iprx_section));
	// Set New Priority
	*(NVIC_PR_BASE_ADDR + (iprx * 4)) |= (IRQPriority << shift_amount);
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
void I2C_CloseReceiveData(I2C_Handle_t *pI2CHandle)
{
	// Implement the code to disable ITBUFEN control bit
	pI2CHandle->pI2Cx->CR1 &= ~(1 << I2C_CR1_RXIE);
	// Implement the code to disable ITEVFEN Control bit
	pI2CHandle->pI2Cx->CR1 &= ~(1 << (I2C_CR1_ADDRIE | I2C_CR1_STOPIE | I2C_CR1_TCIE | I2C_CR1_NACKIE));
	//Optional : Reset handle state
	pI2CHandle->TxRxState  = I2C_READY;
	pI2CHandle->RxLen      = 0;
	pI2CHandle-> pRxBuffer = NULL;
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
void I2C_CloseSendData(I2C_Handle_t *pI2CHandle)
{
	// Disable TXE interrupt (Buffer interrupt)
	pI2CHandle->pI2Cx->CR1 &= ~(1 << I2C_CR1_TXIE);
	// Disable event interrupt (equivalent of ITEVFEN in Older device)
	pI2CHandle->pI2Cx->CR1 &= ~(1 << (I2C_CR1_ADDRIE | I2C_CR1_TCIE | I2C_CR1_STOPIE | I2C_CR1_NACKIE));
	// Disable Error interrupt
	pI2CHandle->pI2Cx->CR1 &= ~(1 << I2C_CR1_ERRIE);
	// Reset I2C Handle State
	pI2CHandle->TxRxState = I2C_READY;
	pI2CHandle->pTxBuffer = NULL;
	pI2CHandle->TxLen     = 0;
}

/*****************************************************************************************/
/*
 * @fn					:-I2C Event IRQ Configuration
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
void I2C_EV_IRQHandling(I2C_Handle_t *pI2CHandle )
{
	// Interrupt Handling for both master and slave mode of a device
	uint32_t temp1,temp2;
	//1. Handle For Interrupt Generated by Transfer Byte Event
	//Note :- Transfer Byte flag is only applicable in master mode
	temp1 = pI2CHandle->pI2Cx->ISR & (1 << I2C_ISR_TXIS);
	temp2 = pI2CHandle->pI2Cx->CR1 & (1 << I2C_CR1_TXIE);
	if(temp1 && temp2)
	{
		if (pI2CHandle->TxLen > 0)
		{
			pI2CHandle->pI2Cx->TXDR = *(pI2CHandle->pTxBuffer);
			pI2CHandle->pTxBuffer++;
			pI2CHandle->TxLen--;
		}else
		{

		}
	}

	//2. Handle For Interrupt generated by BTF (Byte Transfer Finished) Events
		temp1 = pI2CHandle->pI2Cx->ISR & (1 << I2C_ISR_TC);
		temp2 = pI2CHandle->pI2Cx->CR1 & (1 << I2C_CR1_TCIE);
		if(temp1 && temp2)
		{
			// if no repeated start requested , send STOP
			if(pI2CHandle->Sr == I2C_DISABLE_SR)
			{
				pI2CHandle->pI2Cx->CR2 |= I2C_CR2_STOP;
			}
		}
	//3. Handle For Interrupt generated by STOPF event
	//Note :- Stop detection flag is applicable only slave mode . for master this flag will
		temp1 = pI2CHandle->pI2Cx->ISR & (1 << I2C_ISR_STOPF);
		temp2 = pI2CHandle->pI2Cx->CR1 & (1 << I2C_CR1_STOPIE);
		if(temp1 && temp2)
		{
			// Clear STOPF flag (by reading ISR and writing ICR)
			pI2CHandle->pI2Cx->ICR |= I2C_ICR_STOPCF;
			//Reset Handle State
			pI2CHandle->TxRxState = I2C_READY;
			//notify application
			I2C_ApplicationCallback(pI2CHandle, I2C_EV_TX_CMPLT);
		}
	//4. Handle For NACK (Slave Not Acknowledge address/ data)
		temp1 = pI2CHandle->pI2Cx->ISR & (1 << I2C_ISR_NACKF);
		temp2 = pI2CHandle->pI2Cx->CR1 & (1 << I2C_CR1_NACKIE);
		if(temp1 && temp2)
		{
			// Clear NACK Flag
			pI2CHandle->pI2Cx->ICR |= I2C_ICR_NACKCF;
			// Notify application about NACK
			I2C_ApplicationCallback(pI2CHandle, I2C_ERROR_AF);
		}
	//5. Handle For Interrupt generated by RXNE Event
		temp1 = pI2CHandle->pI2Cx->ISR & (1 << I2C_ISR_RXNE);
		temp2 = pI2CHandle->pI2Cx->CR1 & (1 << I2C_CR1_RXIE);
		if(temp1 && temp2)
		{
			if(pI2CHandle->RxLen > 0)
			{
				*(pI2CHandle->pRxBuffer) = pI2CHandle->pI2Cx->RXDR;
				pI2CHandle->pRxBuffer++ ;
				pI2CHandle->RxLen-- ;
			}
		}
		if (I2C1->ISR & (1 << I2C_ISR_TXIS))
		{
			uint8_t data = get_next_slave_data();  // Fill this function
			I2C_SlaveSendData(pI2CHandle, data);
		}

		if (I2C1->ISR & (1 << I2C_ISR_RXNE))
		{
			uint8_t received = I2C_SlaveReceiveData(pI2CHandle);
			store_slave_received_data(received);  // Store or print
		}

		if (I2C1->ISR & (1 << I2C_ISR_STOPF))
		{
			I2C1->ICR |= (1<< I2C_ICR_STOPCF); // Clear STOPF flag
		}
}

/*****************************************************************************************/
/*
 * @fn					:-I2C Error IRQ Configuration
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
void I2C_ER_IRQHandling(I2C_Handle_t *pI2CHandle )
{
	uint32_t temp1,temp2;

	//Know the status of  ITERREN control bit in the CR2
	temp2 = (pI2CHandle->pI2Cx->CR1) & ( 1 << I2C_CR1_ERRIE);


	/***********************Check for Bus error************************************/
	temp1 = (pI2CHandle->pI2Cx->ISR) & ( 1<< I2C_ISR_BERR);
	if(temp1  && temp2 )
	{
		//This is Bus error
		pI2CHandle->pI2Cx->ICR |= (1 << I2C_ICR_BERRCF);
		//Implement the code to notify the application about the error
	   I2C_ApplicationCallback(pI2CHandle,I2C_ERROR_BERR);
	}
	/***********************Check for arbitration lost error************************************/
	temp1 = (pI2CHandle->pI2Cx->ISR) & ( 1 << I2C_ISR_ARLO );
	if(temp1  && temp2)
	{
		//This is arbitration lost error
		pI2CHandle->pI2Cx->ICR |= (1 << I2C_ICR_ARLOCF);
		//Implement the code to notify the application about the error
	   I2C_ApplicationCallback(pI2CHandle, I2C_ERROR_ARLO);
	}
	/***********************Check for ACK failure  error************************************/
	temp1 = (pI2CHandle->pI2Cx->ISR) & ( 1 << I2C_ISR_NACKF);
	if(temp1  && temp2)
	{
		//This is NACK failure error
		pI2CHandle->pI2Cx->ICR |= (1 << I2C_ICR_NACKCF);
		//Implement the code to notify the application about the error
		I2C_ApplicationCallback(pI2CHandle, I2C_ERROR_AF);
	}
	/***********************Check for Overrun/under-run error************************************/
	temp1 = (pI2CHandle->pI2Cx->ISR) & ( 1 << I2C_ISR_OVR);
	if(temp1  && temp2)
	{
		//This is Overrun/under-run
		pI2CHandle->pI2Cx->ICR |= (1 << I2C_ICR_OVRCF);
		//Implement the code to notify the application about the error
		I2C_ApplicationCallback(pI2CHandle, I2C_ERROR_OVR);
	}
	/***********************Check for Time out error************************************/
	temp1 = (pI2CHandle->pI2Cx->ISR) & ( 1 << I2C_ISR_TIMEOUT);
	if(temp1  && temp2)
	{
		//This is Time out error
		pI2CHandle->pI2Cx->ICR |= (1 << I2C_ICR_TIMOUTCF);
		//Implement the code to notify the application about the error
		I2C_ApplicationCallback(pI2CHandle, I2C_ERROR_TIMEOUT);
	}
}

/*****************************************************************************************/
/*
 * @fn					:-Other Peripherals control API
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
void I2C_PeripheralControl(I2C_RegDef_t *pI2Cx ,uint8_t EnorDi)
{
	 if (EnorDi == Enable)
	    {
	        // Set the PE (Peripheral Enable) bit in I2C_CR1 to enable the I2C peripheral
	        pI2Cx->CR1 |= (1 << I2C_CR1_PE);
	    }
	    else
	    {
	        // Clear the PE bit to disable the I2C peripheral
	        pI2Cx->CR1 &= ~(1 << I2C_CR1_PE);
	    }
}

/*****************************************************************************************/
/*
 * @fn					:-APPLICATION Callback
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
void I2C_SalveEnableDisableCallbackEvents(I2C_RegDef_t *pI2Cx, uint8_t EnorDi)
{
	if(EnorDi == Enable)
	{
		pI2Cx->CR1 |= (1 << (I2C_CR1_RXIE | I2C_CR1_TXIE | I2C_CR1_STOPIE | I2C_CR1_ADDRIE | I2C_CR1_TCIE | I2C_CR1_ERRIE));
	}else
	{
		pI2Cx->CR1 &= ~(1 << (I2C_CR1_RXIE | I2C_CR1_TXIE | I2C_CR1_STOPIE | I2C_CR1_ADDRIE | I2C_CR1_TCIE | I2C_CR1_ERRIE));
	}
}

/*****************************************************************************************/
/*
 * @fn					:- Slave Send Data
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
void I2C_SlaveSendData(I2C_Handle_t *pI2C, uint8_t data)
{
	//wait until TXIS (Transmit Interrupt Status) is set before writing to TXDR
	if(pI2C->pI2Cx->ISR & (1 << I2C_ISR_TXIS))
	{
		pI2C->pI2Cx->TXDR = data;
	}
}

/*****************************************************************************************/
/*
 * @fn					:- Slave Receive data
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
uint8_t I2C_SlaveReceiveData(I2C_Handle_t *pI2C)
{
	if(pI2C->pI2Cx->ISR & (1 << I2C_ISR_RXNE))  	// RXNE = 1 Data available
	{
		return (uint8_t) pI2C->pI2Cx->RXDR;
	}
	return 0;
}

/*****************************************************************************************/
/**********************************HELPER FUNCTION****************************************/
/*****************************************************************************************/
static void I2C_GeneratesStartCondition(I2C_RegDef_t *pI2Cx)
{
	pI2Cx->CR2 |= (1 << I2C_CR2_START);
}

/*****************************************************************************************/
void I2C_GeneratesStopCondition(I2C_RegDef_t *pI2Cx)
{
	pI2Cx->CR2 |= (1 << I2C_CR2_STOP);
}
/*****************************************************************************************/
void I2C_SetTiming(I2C_Handle_t *pI2CHandle)
{
	if (pI2CHandle->I2C_Config.I2C_SCLSpeed == I2C_SCL_SPEED_SM) // 100 kHz
	{
		// TIMINGR value for 100kHz, PCLK1 = 48 MHz
		pI2CHandle->pI2Cx->TIMINGR = 0x10C0ECFF;  // You can fine-tune this if needed
	}
	else if (pI2CHandle->I2C_Config.I2C_SCLSpeed == I2C_SCL_SPEED_FM4K) // 400 kHz
	{
		// TIMINGR value for 400kHz, PCLK1 = 48 MHz
		pI2CHandle->pI2Cx->TIMINGR = 0x00B01B58;
	}
	else
	{
		// Default to 100 kHz
		pI2CHandle->pI2Cx->TIMINGR = 0x10C0ECFF;
	}
}
/*****************************************************************************************/
uint8_t get_next_slave_data(void)
{
    uint8_t data = slaveTxBuffer[slaveTxIndex++];

    // Wrap around or stop at the end
    if (slaveTxIndex >= sizeof(slaveTxBuffer) - 1) {
        slaveTxIndex = 0;
    }

    return data;
}

/*****************************************************************************************/
void store_slave_received_data(uint8_t data)
{
    if (rx_index < RX_BUFFER_SIZE)
    {
        rx_buffer[rx_index++] = data;
    }
    // Optionally handle overflow here
}

/*****************************************************************************************/
void clear_rx_buffer(void)
{
    rx_index = 0;
}
/*****************************************************************************************/
void I2C_GenerateStartRead(I2C_Handle_t *pI2CHandle)
{
	I2C_RegDef_t *pI2Cx = pI2CHandle->pI2Cx;

	// Configure slave address and number of bytes to receive
	pI2Cx->CR2 = 0;
	pI2Cx->CR2 |= (pI2CHandle->DevAddr << 1);       // 7-bit address
	pI2Cx->CR2 |= (pI2CHandle->RxSize << 16);       // NBYTES
	pI2Cx->CR2 |= I2C_CR2_RD_WRN;                   // Read direction
	pI2Cx->CR2 |= I2C_CR2_START;                    // Generate START
}
/*****************************************************************************************/
//void I2C_SlaveEnableDisableCallbackEvents(I2C_RegDef_t *pI2Cx,uint8_t EnorDi)
// {
//	 if(EnorDi == Enable)
//	 {
//			pI2Cx->CR2 |= ( 1 << I2C_CR2_ITEVTEN);
//			pI2Cx->CR2 |= ( 1 << I2C_CR2_ITBUFEN);
//			pI2Cx->CR2 |= ( 1 << I2C_CR2_ITERREN);
//	 }else
//	 {
//			pI2Cx->CR2 &= ~( 1 << I2C_CR2_ITEVTEN);
//			pI2Cx->CR2 &= ~( 1 << I2C_CR2_ITBUFEN);
//			pI2Cx->CR2 &= ~( 1 << I2C_CR2_ITERREN);
//	 }
//
// }
/*****************************************************************************************/
//static void I2C_ExecuteAddressPhaseWrite(I2C_RegDef_t *pI2Cx, uint8_t SlaveAddr)
//{
//	SlaveAddr = SlaveAddr << 1;
//	SlaveAddr &= ~(1); //SlaveAddr is Slave address + r/nw bit=0
//	pI2Cx->TXDR = SlaveAddr;
//}
/*****************************************************************************************/
//static void I2C_ExecuteAddressPhaseRead(I2C_RegDef_t *pI2Cx, uint8_t SlaveAddr)
//{
//	SlaveAddr = SlaveAddr << 1;
//	SlaveAddr |= 1; //SlaveAddr is Slave address + r/nw bit=1
//	pI2Cx->RXDR = SlaveAddr;
//}
/*****************************************************************************************/
//static void I2C_ClearAddrFlag(I2C_RegDef_t *pI2CHandle)
//{
//	 // Clear the ADDR flag by writing 1 to the ADDRCF bit in the ICR register
//	    //pI2CHandle->ICR |= I2C_ICR_ADDRCF;
//	     if (I2C1->ISR & I2C_ISR_ADDR)
//	    {
//	        // Clear ADDR flag
//	        I2C1->ICR |= I2C_ICR_ADDRCF;
//	    }
//}
/*****************************************************************************************/
