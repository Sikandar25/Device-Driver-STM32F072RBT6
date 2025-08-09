/*
 * USART_Matser_TxRx_Testing_IT.c
 *
 *  Created on: Jul 31, 2025
 *      Author: Sikandar Mulla
 */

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
char *msg[3] = {
	    "STM32 Slave Mode Testing 1",
	    "STM32 Slave Mode Testing 2",
	    "STM32 Slave Mode Testing 3"
	};;

// reply from device
char rx_buf[1024];
// reception complete indication
uint8_t rxCmplt = Reset;
uint8_t g_data = 0;

int main()
{
		uint32_t cnt = 0;
		USART2_GPIOInit();
	    USART2_Init();
	    USART_IRQInterruptConfig(IRQ_NO_USART2,Enable);
	    USART_PeripheralControl(USART2,Enable);
	    printf("Application is running\n");
	    //do forever
	    while(1)
	    {
			//wait till button is pressed
			while( ! GPIO_ReadFromInputPin(GPIOA,GPIO_PIN_0) );
			//to avoid button de-bouncing related issues 200ms of delay
			delay();
			// Next message index ; make sure that cnt value doesn't cross 2
			cnt = cnt % 3;
			//First lets enable the reception in interrupt mode
			//this code enables the receive interrupt
			while (USART_ReceiveDataIT(&USART2_Handle,(uint8_t*) rx_buf, strlen(msg[cnt])) != USART_READY);
			//Send the msg indexed by cnt in blocking mode

			USART_SendData(&USART2_Handle, (uint8_t*)msg[cnt], strlen(msg[cnt]));
	    	printf("Transmitted : %s\n",msg[cnt]);
	    	//Now lets wait until all the bytes are received from the arduino .
	    	//When all the bytes are received rxCmplt will be SET in application callback
	    	while(rxCmplt != Set);
	    	//just make sure that last byte should be null otherwise %s fails while printing

	    	rx_buf[strlen(msg[cnt])] = '\0';
	    	//Print what we received from the arduino
	    	printf("Received    : %s\n",rx_buf);
	    	//invalidate the flag
	    	rxCmplt = Reset;
	    	//move on to next message indexed in msg[]
	    	cnt ++;
	    }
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
	USART2_Handle.USART_Config.USART_Mode				= USART_MODE_TxRx;
	USART2_Handle.USART_Config.USART_NoOfStopBits		= USART_STOPBITS_1;
	USART2_Handle.USART_Config.USART_WordLength			= USART_WORDLEN_8BITS;
	USART2_Handle.USART_Config.USART_ParityControl 		= USART_PARITY_DISABLE;

	USART_Init(&USART2_Handle);
}

void GPIO_ButtonInit(void)
{
	GPIO_Handle_t GpioBtn,GpioLed;
	GpioBtn.pGPIOx = GPIOC;
	GpioBtn.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_13;
	GpioBtn.GPIO_PinConfig.GPIO_PinMode   = GPIO_MODE_IN;
	GpioBtn.GPIO_PinConfig.GPIO_PinSpeed  = GPIO_HIGH_SPEED;
	GpioBtn.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;
	//GPIO_PeriClockControl(GPIOC, Enable);
	GPIO_Init(&GpioBtn);

	//this is led gpio configuration
	GpioLed.pGPIOx = GPIOD;
	GpioLed.GPIO_PinConfig.GPIO_PinNumber = GPIO_PIN_12;
	GpioLed.GPIO_PinConfig.GPIO_PinMode = GPIO_MODE_OUT;
	GpioLed.GPIO_PinConfig.GPIO_PinSpeed = GPIO_HIGH_SPEED;
	GpioLed.GPIO_PinConfig.GPIO_PinOpType = GPIO_OP_TYPE_OD;
	GpioLed.GPIO_PinConfig.GPIO_PinPuPdControl = GPIO_NO_PUPD;

	GPIO_PeriClockControl(GPIOD,Enable);

	GPIO_Init(&GpioLed);
}


void USART2_IRQHandler(void)
{
	USART_IRQHandling(&USART2_Handle);
}

void USART_ApplicationEventCallback( USART_Handle_t *pUSARTHandle,uint8_t ApEv)
{
   if(ApEv == USART_EVENT_RX_CMPLT)
   {
			rxCmplt = Set;

   }else if (ApEv == USART_EVENT_TX_CMPLT)
   {
	   ;
   }
}
