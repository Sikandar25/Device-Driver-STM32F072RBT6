/*
 * stm32f072xx_rcc_driver.h
 *
 *  Created on: Aug 6, 2025
 *      Author: Sikandar Mulla
 */

#ifndef INC_STM32F072XX_RCC_DRIVER_H_
#define INC_STM32F072XX_RCC_DRIVER_H_

#include<stdio.h>
#include<stdint.h>

#include "STM32f072xx.h"

/* INC_STM32F072XX_RCC_DRIVER_H_ */

typedef struct
{
//	uint8_t	  ;
//	uint32_t  ;
//	uint8_t   ;
//	uint8_t	  ;
//	uint8_t	  ;
//	uint8_t	  ;
}RCC_Config_t;

/*Handle Structure For USARTx Peripheral*/
typedef struct
{
//	USART_RegDef_t*;
//	USART_Config_t ;
//	uint8_t	*;
//	uint8_t *;
//	uint32_t ;
//	uint32_t ;
//	uint8_t ;
//	uint8_t ;
}RCC_Handle_t;

//**************************************************************************************
// * 								API Supported by this driver
// * 		For  more information about the APIs check the function definition
//***************************************************************************************/
									/*(Prototyping)*/

uint32_t RCC_GetPCLK1Value(void);
uint32_t RCC_GetPCLK2Value(void);

#endif
