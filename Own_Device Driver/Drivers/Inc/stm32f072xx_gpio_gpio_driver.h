/*
 * stm32f072xx_gpio_gpio_driver.h
 *
 *  Created on: May 11, 2025
 *      Author: Sikandar Mulla
 */

#ifndef INC_STM32F072XX_GPIO_GPIO_DRIVER_H_
#define INC_STM32F072XX_GPIO_GPIO_DRIVER_H_
#include<stdio.h>
#include<stdint.h>

#include "STM32f072xx.h"

typedef struct
{
	uint8_t GPIO_PinNumber;				/*|<Pssible values For Mode From @GPIO_PIN_Numbed >*/
	uint8_t GPIO_PinMode;				/*|<Pssible values For Mode From @GPIO_PIN_MODES >*/
	uint8_t GPIO_PinSpeed;				/*|<Pssible values For Speed From @GPIO_PIN_SPEED >*/
	uint8_t GPIO_PinPuPdControl;		/*|<Pssible values For PIN PUPD OUT Type From @GPIO_PIN_PUPD_TYPE >*/
	uint8_t GPIO_PinOpType;				/*|<Pssible values For OUTPUT TYPE From @GPIO_PIN_OUTPT_TYPE >*/
	uint8_t GPIO_PinAltFunMode;			/*|<Pssible values FOR ALT FUn MODE From @GPIO_PIN_MODES  >*/
}GPIO_PinConfig_t;

/*this is Handle structure for a GPIO pin*/


typedef struct
{
	//pointer to hold the base address of the GPIO pepheral
	GPIO_RegDef_t *pGPIOx; 	//this holds the base addresse of GPIO port to which the pin belongs
	GPIO_PinConfig_t GPIO_PinConfig; 	// this holds the GPIO pin Configuration
}GPIO_Handle_t;

//@GPIO_PIN_Numbed
/*GPIO Pins Possible numbers*/
#define GPIO_PIN_0				0
#define GPIO_PIN_1				1
#define GPIO_PIN_2				2
#define GPIO_PIN_3				3
#define GPIO_PIN_4				4
#define GPIO_PIN_5				5
#define GPIO_PIN_6				6
#define GPIO_PIN_7				7
#define GPIO_PIN_8				8
#define GPIO_PIN_9				9
#define GPIO_PIN_10				10
#define GPIO_PIN_11				11
#define GPIO_PIN_12				12
#define GPIO_PIN_13				13
#define GPIO_PIN_14				14
#define GPIO_PIN_15				15

//@GPIO_PIN_MODES
/*GPIO Pins Possible Modes*/
#define GPIO_MODE_IN		0
#define GPIO_MODE_OUT		1
#define GPIO_MODE_ALTFN		2
#define GPIO_MODE_ANALOG	3
#define GPIO_MODE_IT_FT		4
#define GPIO_MODE_IT_RT		5
#define GPIO_MODE_IT_FRT	6

//@GPIO_PIN_OUTPT_TYPE
/*GPIO Pins  OUT type*/
#define GPIO_OP_TYPE_PP		0
#define GPIO_OP_TYPE_OD		1

//@GPIO_PIN_SPEED
/*GPIO Pins Possible  OUT Speed*/
#define GPIO_LOW_SPEED		0
#define GPIO_MEDIUM_SPEED	1
#define GPIO_HIGH_SPEED		2

//@GPIO_PIN_PUPD_TYPE
/*GPIO Pins PULL up PULL Down CONFG*/
#define GPIO_NO_PUPD		0
#define GPIO_PIN_PU			1
#define GPIO_PIN_PD			2

/**************************************************************************************
 * 								API Supported by this driver
 * 		For  more information about the APIs check the function definition
 ***************************************************************************************/
										/*(Prototyping)*/
/*Peri Clock Setup*/
void GPIO_PeriClockControl(GPIO_RegDef_t *pGPIOx , uint8_t EnorDi);

/*Peri Init_DeInit*/
void GPIO_Init(GPIO_Handle_t *pGPIOHandle);
void GPIO_DeInit(GPIO_RegDef_t *pGPIOx);

/*Data Read Write*/
uint8_t GPIO_ReadFromInputPin(GPIO_RegDef_t *pGPIOx , uint8_t PinNumber);
uint16_t GPIO_ReadFromInputPort(GPIO_RegDef_t *pGPIOx);
void GPIO_WriteToOutputPin(GPIO_RegDef_t *pGPIOx , uint8_t PinNumber , uint8_t value);
void GPIO_WriteToOutputPort(GPIO_RegDef_t *pGPIOx ,  uint16_t value);
void GPIO_ToggleOutputPin(GPIO_RegDef_t *pGPIOx , uint8_t PinNumber);

/*IRQ & ISR  Handling*/
void GPIO_IRQConfig(uint8_t IRQNumber,uint8_t EnorDi);
void GPIO_IRQInterruptConfig(uint8_t IRQNumber,  uint8_t EnorDi);
void GPIO_IRQPriorityConfig(uint8_t IRQNumber,uint32_t IRQPriority);
void GPIO_IRQHandling(uint8_t PinNumber);


#endif /* INC_STM32F072XX_GPIO_GPIO_DRIVER_H_ */
