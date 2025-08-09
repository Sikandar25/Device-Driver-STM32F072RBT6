/*
 * USART_Matser_Tx_Testing_.c
 *
 *  Created on: Jul 31, 2025
 *      Author: Sikandar Mulla
 */

/**/
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include "STM32F072xx.h"

void USART2_GPIOInit(void);
void USART2_Init(void);
void GPIO_ButtonInit(void);


USART_Handle_t 		USART2_Handle;


void delay()
{
	for (uint32_t i=0;i<200000;i++);
}

//Receive Data Buffer
uint8_t Tx_buf[32] = "STM32 Slave Mode Testing";

int main()
{
	//USART Pin Init
	USART2_GPIOInit();
	//USART Peripheral Configuration
	USART2_Init();

	USART_PeripheralControl(USART2, Enable);
	USART_SendData(&USART2_Handle,(uint8_t*)Tx_buf, strlen((const char*)Tx_buf));
	while(1);
	return 0;
}

void USART2_GPIOInit(void)
{
	GPIO_Handle_t USARTPins;

	USARTPins.pGPIOx										= GPIOA;
	USARTPins.GPIO_PinConfig.GPIO_PinMode					= GPIO_MODE_ALTFN;
	USARTPins.GPIO_PinConfig.GPIO_PinOpType 				= GPIO_OP_TYPE_PP;
	USARTPins.GPIO_PinConfig.GPIO_PinPuPdControl 			= GPIO_PIN_PU;
	USARTPins.GPIO_PinConfig.GPIO_PinAltFunMode				= 1;

	//Tx
	USARTPins.GPIO_PinConfig.GPIO_PinNumber 				= GPIO_PIN_2;
	GPIO_Init(&USARTPins);

	//Rx
	USARTPins.GPIO_PinConfig.GPIO_PinNumber 				= GPIO_PIN_3;
	GPIO_Init(&USARTPins);
}

void USART2_Init(void)
{
	USART2_Handle.pUSARTx  								= USART2;
	USART2_Handle.USART_Config.USART_Baud				= USART_STD_BAUD_9600;
	USART2_Handle.USART_Config.USART_HWFlowControl		= USART_HW_FLOW_CTRL_NONE;
	USART2_Handle.USART_Config.USART_Mode				= USART_MODE_ONLY_Tx;
	USART2_Handle.USART_Config.USART_NoOfStopBits		= USART_STOPBITS_1;
	USART2_Handle.USART_Config.USART_WordLength			= USART_WORDLEN_8BITS;
	USART2_Handle.USART_Config.USART_ParityControl 		= USART_PARITY_DISABLE;

	USART_Init(&USART2_Handle);
}
