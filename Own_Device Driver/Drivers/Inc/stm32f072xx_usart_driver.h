/*
 * stm32f072xx_usart_driver.h
 *
 *  Created on: Jul 31, 2025
 *      Author: Sikandar Mulla
 */

#ifndef INC_STM32F072XX_USART_DRIVER_H_
#define INC_STM32F072XX_USART_DRIVER_H_

#include<stdio.h>
#include<stdint.h>

#include "STM32f072xx.h"

/* Configuring structure for USARTx peripheral*/

typedef struct
{
	uint8_t	  USART_Mode;
	uint32_t  USART_Baud;
	uint8_t   USART_NoOfStopBits;
	uint8_t	  USART_WordLength;
	uint8_t	  USART_ParityControl;
	uint8_t	  USART_HWFlowControl;
}USART_Config_t;

/*Handle Structure For USARTx Peripheral*/
typedef struct
{
	USART_RegDef_t *pUSARTx;
	USART_Config_t USART_Config;
	uint8_t	*pTxBuffer;
	uint8_t *pRxBuffer;
	uint32_t TxLen;
	uint32_t RxLen;
	uint8_t TxBusyState;
	uint8_t RxBusyState;
}USART_Handle_t;

/*
 * @USART_DeviceMode
 * Possible Mode
 */
#define USART_MODE_ONLY_Tx									0		// DEVIVE MODE
#define USART_MODE_ONLY_Rx									1		// DEVIVE MODE
#define USART_MODE_TxRx										2		// DEVIVE MODE

/*
 * @USART_BAUD
 * Paossible Option for BAUD Rate
 */
#define USART_STD_BAUD_1200									1200
#define USART_STD_BAUD_2400									2400
#define USART_STD_BAUD_9600									9600
#define USART_STD_BAUD_19200								19200
#define USART_STD_BAUD_38400								38400
#define USART_STD_BAUD_57600								57600
#define USART_STD_BAUD_115200								115200
#define USART_STD_BAUD_230400								230400
#define USART_STD_BAUD_460800								460800
#define USART_STD_BAUD_921600								921600
#define USART_STD_BAUD_2M									2000000
#define USART_STD_BAUD_3M									3000000

/*
 * @USART_ParityControl
 * Possible parity option
 */
#define USART_PARITY_EN_ODD 							  	2
#define USART_PARITY_EN_EVEN  							  	1
#define USART_PARITY_DISABLE   							  	0

/*
 * @USART_WordLength
 * Possible option for USART_WordLength
 */
#define USART_WORDLEN_8BITS									0
#define USART_WORDLEN_9BITS									1
#define USART_WORDLEN_7BITS									2

/*
 * @USART_NoOfStopBit
 * Possible options for USART_NoOfStopBits
 */
#define USART_STOPBITS_1     								0
#define USART_STOPBITS_0_5  								1
#define USART_STOPBITS_2     								2
#define USART_STOPBITS_1_5  								3



/*
 *@USART_HWFlowControl
 *Possible options for USART_HWFlowControl
 */
#define USART_HW_FLOW_CTRL_NONE    							0
#define USART_HW_FLOW_CTRL_CTS    							1
#define USART_HW_FLOW_CTRL_RTS    							2
#define USART_HW_FLOW_CTRL_CTS_RTS							3

/*
 * USART flags
 */
#define USART_FLAG_PE     								( 1 << USART_ISR_PE)   		// Parity error
#define USART_FLAG_FE     								( 1 << USART_ISR_FE)   		// Framing error
#define USART_FLAG_NE     								( 1 << USART_ISR_NF)   		// Noise error
#define USART_FLAG_ORE    								( 1 << USART_ISR_ORE)   	// Overrun error
#define USART_FLAG_IDLE   								( 1 << USART_ISR_IDLE)   	// IDLE line detected
#define USART_FLAG_TXE 									( 1 << USART_ISR_TXE)
#define USART_FLAG_RXNE 								( 1 << USART_ISR_RXNE)
#define USART_FLAG_TC 									( 1 << USART_ISR_TC)  // Transmission complete

/*
 * Application states
 */
#define USART_BUSY_IN_RX 									1
#define USART_BUSY_IN_TX 									2
#define USART_READY 										0


#define USART_EVENT_TX_CMPLT   								0
#define	USART_EVENT_RX_CMPLT   								1
#define	USART_EVENT_IDLE      								2
#define	USART_EVENT_CTS       								3
#define	USART_EVENT_PE        								4
#define	USART_ERR_FE     									5
#define	USART_ERR_NE    	 								6
#define	USART_ERR_ORE    									7
//
///**************************************************************************************
// * 								API Supported by this driver
// * 		For  more information about the APIs check the function definition
// ***************************************************************************************/
//										/*(Prototyping)*/
/*
 * Peripheral Clock setup
 */
void USART_PeriClockControl(USART_RegDef_t *pUSARTx, uint8_t EnOrDi);

/*
 * Init and De-init
 */
void USART_Init(USART_Handle_t *pUSARTHandle);
void USART_DeInit(USART_Handle_t *pUSARTx);

/*
 * Data Send and Receive
 */
void USART_SendData(USART_Handle_t *pUSARTHandle, uint8_t *pTxBuffer, uint32_t Len);
void USART_ReceiveData(USART_Handle_t *pUSARTHandle,uint8_t *pRxBuffer, uint32_t Len);

uint8_t USART_SendDataIT(USART_Handle_t *pUSARTHandle,uint8_t *pTxBuffer, uint32_t Len);
uint8_t USART_ReceiveDataIT(USART_Handle_t *pUSARTHandle,uint8_t *pRxBuffer, uint32_t Len);

/*
 * IRQ Configuration and ISR handling
 */
void USART_IRQInterruptConfig(uint8_t IRQNumber, uint8_t EnorDi);
void USART_IRQPriorityConfig(uint8_t IRQNumber, uint32_t IRQPriority);
void USART_IRQHandling(USART_Handle_t *pUSARTHandle);

/*
 * Other Peripheral Control APIs
 */

uint8_t USART_GetFlagStatus(USART_RegDef_t *pUSARTx, uint8_t StatusFlagName);
void USART_ClearFlag(USART_RegDef_t *pUSARTx, uint16_t StatusFlagName);
void USART_PeripheralControl(USART_RegDef_t *pUSARTx, uint8_t EnOrDi);
void USART_SetBaudRate(USART_RegDef_t *pUSARTx, uint32_t BaudRate);


/*
 * Application Callbacks
 */
void USART_ApplicationEventCallback(USART_Handle_t *pUSARTHandle,uint8_t ApEv);


#endif /* INC_STM32F072XX_USART_DRIVER_H_ */
