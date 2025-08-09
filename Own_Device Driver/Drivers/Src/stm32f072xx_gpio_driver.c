/*
 * smt32f072xx_gpio_driver.c
 *
 *  Created on: May 11, 2025
 *      Author: Sikandar Mulla
 */
#include"stm32f072xx_gpio_gpio_driver.h"

/*****************************************************************************************/
/*
 * @fn					:-Peripheral Clock Contol
 *
 * @brief				:-This function enable disable clock peripheral for given GPIO port
 *
 * @param[in]			:-Base address of GPIO peripheral
 * @param[in]			:- Enable Disable macros
 * @param[in]			:-
 *
 * @return				:-none
 *
 * @note				:-none
 *
*/
void GPIO_PeriClockControl(GPIO_RegDef_t *pGPIOx , uint8_t EnorDi)
{
	//Enable PCLK For Each port
	if(EnorDi == Enable)
	{
		if(pGPIOx == GPIOA)
		{
			GPIOA_PCLK_EN();
		}else if(pGPIOx == GPIOB)
		{
			GPIOB_PCLK_EN();
		}else if(pGPIOx == GPIOC)
		{
			GPIOC_PCLK_EN();
		}else if(pGPIOx == GPIOD)
		{
			GPIOD_PCLK_EN();
		}else if(pGPIOx == GPIOE)
		{
			GPIOE_PCLK_EN();
		}else if(pGPIOx == GPIOF)
		{
			GPIOF_PCLK_EN();
		}
	}else
	{
		if(pGPIOx == GPIOA)
				{
					GPIOA_PCLK_DI();
				}else if(pGPIOx == GPIOB)
				{
					GPIOB_PCLK_DI();
				}else if(pGPIOx == GPIOC)
				{
					GPIOC_PCLK_DI();
				}else if(pGPIOx == GPIOD)
				{
					GPIOD_PCLK_DI();
				}else if(pGPIOx == GPIOE)
				{
					GPIOE_PCLK_DI();
				}else if(pGPIOx == GPIOF)
				{
					GPIOF_PCLK_DI();
				}
	}

}

/*****************************************************************************************/
/*
 * @fn					:-  GPIO Initialisation
 *
 * @brief				:-
 *
 * @param[in]			:-
 * @param[in]			:-
 * @param[in]			:-
 *
 * @return				:-
 *
 * @note				:-
 *
*/
void GPIO_Init(GPIO_Handle_t *pGPIOHandle)
{ //Steps
	uint32_t temp=0;

	// Enable the peripheral clock
	GPIO_PeriClockControl(pGPIOHandle->pGPIOx, Enable);
	//1> configure the mode of GPIO pin
	if(pGPIOHandle -> GPIO_PinConfig.GPIO_PinMode <=GPIO_MODE_ANALOG)
	{
		// Non interrupt mode
		temp = (pGPIOHandle->GPIO_PinConfig.GPIO_PinMode << (2 * pGPIOHandle ->GPIO_PinConfig.GPIO_PinNumber));
		pGPIOHandle->pGPIOx->MODER &= ~(0x3 << pGPIOHandle ->GPIO_PinConfig.GPIO_PinNumber);
		pGPIOHandle->pGPIOx->MODER |= temp;

	}else
	{
		if(pGPIOHandle->GPIO_PinConfig.GPIO_PinMode == GPIO_MODE_IT_FT)
		{
			//1. configure the FTSR
			//set FTSR
			EXTI->FTSR |= (1<< pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
			//Reset RTSR
			EXTI->RTSR &= ~(1<< pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
		}else if(pGPIOHandle->GPIO_PinConfig.GPIO_PinMode == GPIO_MODE_IT_RT)
		{
			//2. configure the RTSR
			//set RTSR
			EXTI->RTSR |= (1<< pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
			//Reset FTSR
			EXTI->FTSR &= ~(1<< pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
		}else if (pGPIOHandle->GPIO_PinConfig.GPIO_PinMode == GPIO_MODE_IT_FRT)
		{
			//3. configure both FTSR and RTSR
			//set FTSR
			EXTI->FTSR |= (1<< pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
			//set RTSR
			EXTI->RTSR |= (1<< pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
		}
		//> Configure the GPIO Port Selection in SYSCFG_EXTICR
		uint8_t temp1 = pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber/4;
		uint8_t temp2 = pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber%4;
		uint8_t portcode = GPIO_BASEADDR_TO_CODE(pGPIOHandle->pGPIOx);
		SYSCFG_PCLK_EN();
		SYSCFG->EXTICR[temp1]=portcode << (temp2 * 4);
		//> Enable the EXTI interrupt delivery using IMR
		EXTI->IMR |= (1<<pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
	}
	temp = 0;
	//2> Configure the speed
	temp = (pGPIOHandle->GPIO_PinConfig.GPIO_PinSpeed << (2 * pGPIOHandle ->GPIO_PinConfig.GPIO_PinNumber));
	pGPIOHandle->pGPIOx->OSPEEDR &= ~(0x3 << pGPIOHandle ->GPIO_PinConfig.GPIO_PinNumber);
	pGPIOHandle->pGPIOx->OSPEEDR |= temp;
	temp = 0;
	//3> Configure the PUPD setting
	temp = (pGPIOHandle->GPIO_PinConfig.GPIO_PinPuPdControl << (2 * pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber));
	pGPIOHandle->pGPIOx->PUPDR &= ~(0x3 << pGPIOHandle ->GPIO_PinConfig.GPIO_PinNumber);
	pGPIOHandle->pGPIOx->PUPDR |= temp;
	temp=0;
	//4> Configure the opt type
	temp = (pGPIOHandle->GPIO_PinConfig.GPIO_PinOpType << (pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber));
	pGPIOHandle->pGPIOx->OTYPER &= ~(0x1 << pGPIOHandle ->GPIO_PinConfig.GPIO_PinNumber);
	pGPIOHandle->pGPIOx->OTYPER |= temp;
	temp=0;
	//5> Configure alt functanality if it is
	if (pGPIOHandle->GPIO_PinConfig.GPIO_PinAltFunMode == GPIO_MODE_ALTFN)
	{
		uint8_t temp1,temp2;
		temp1 = ((pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber) / 8);
		temp2 = ((pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber) % 8);
		pGPIOHandle->pGPIOx->AFR[temp1] &= ~(0xF << (4 * temp2));
		pGPIOHandle->pGPIOx->AFR[temp1] |= (pGPIOHandle->GPIO_PinConfig.GPIO_PinAltFunMode << (4 * temp2));
	}

}

/*****************************************************************************************/
/*
 * @fn					:-  GPIO DeInitialisation
 *
 * @brief				:-
 *
 * @param[in]			:-
 * @param[in]			:-
 * @param[in]			:-
 *
 * @return				:-
 *
 * @note				:-
 *
*/
void GPIO_DeInit(GPIO_RegDef_t *pGPIOx)
{
			if(pGPIOx == GPIOA)
			{
				GPIOA_REG_RESET();
			}else if(pGPIOx == GPIOB)
			{
				GPIOB_REG_RESET();
			}else if(pGPIOx == GPIOC)
			{
				GPIOC_REG_RESET();
			}else if(pGPIOx == GPIOD)
			{
				GPIOD_REG_RESET();
			}else if(pGPIOx == GPIOE)
			{
				GPIOE_REG_RESET();
			}else if(pGPIOx == GPIOF)
			{
				GPIOF_REG_RESET();
			}
}

/*****************************************************************************************/
/*
 * @fn					:- GPIO Read from input
 *
 * @brief				:-
 *
 * @param[in]			:-
 * @param[in]			:-
 * @param[in]			:-
 *
 * @return				:- 0 or 1
 *
 * @note				:-
 *
*/

uint8_t GPIO_ReadFromInputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber)
{
	uint8_t value = 0;
	value = (uint8_t)((pGPIOx->IDR >> PinNumber) & 0x00000001);
	return value;
}

/*****************************************************************************************/
/*
 * @fn					:- Read From Port
 *
 * @brief				:-
 *
 * @param[in]			:-
 * @param[in]			:-
 * @param[in]			:-
 *
 * @return				:-
 *
 * @note				:-
 *
*/
uint16_t GPIO_ReadFromInputPort(GPIO_RegDef_t *pGPIOx)
{
	uint16_t value = 0;
	value = (uint16_t) pGPIOx->IDR;
	return value;

}

/*****************************************************************************************/
/*
 * @fn					:- Writing to Pin
 *
 * @brief				:-
 *
 * @param[in]			:-
 * @param[in]			:-
 * @param[in]			:-
 *
 * @return				:-
 *
 * @note				:-
 *
*/
void GPIO_WriteToOutputPin(GPIO_RegDef_t *pGPIOx , uint8_t PinNumber , uint8_t value)
{
	if(value == GPIO_Pin_Set)
	{
		//write 1 to the output data resistor at the bit field corresponding to the pin
		pGPIOx->ODR |= (1 << PinNumber);
	}else
	{
		// write 0
		pGPIOx->ODR &= ~(1<<PinNumber);
	}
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
 * @return				:-
 *
 * @note				:-
 *
*/
void GPIO_WriteToOutputPort(GPIO_RegDef_t *pGPIOx ,  uint16_t value)
{
	pGPIOx->ODR = value;
}

/*****************************************************************************************/
/*
 * @fn					:- toggling output pin
 *
 * @brief				:-
 *
 * @param[in]			:-
 * @param[in]			:-
 * @param[in]			:-
 *
 * @return				:-
 *
 * @note				:-
 *
*/
void GPIO_ToggleOutputPin(GPIO_RegDef_t *pGPIOx , uint8_t PinNumber)
{
	pGPIOx->ODR = pGPIOx->ODR ^ (1 << PinNumber);
	//can be written as pGPIOx->ODR ^= (1 << PinNumber);
}

/*****************************************************************************************/
/*
 * @fn					:- IRQ Configuration with respect to EXTI
 *
 * @brief				:-
 *
 * @param[in]			:-
 * @param[in]			:-
 * @param[in]			:-
 *
 * @return				:-
 *
 * @note				:-
 *
*/
void GPIO_IRQInterruptConfig(uint8_t IRQNumber,  uint8_t EnorDi)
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
 * @fn					:-GPIO_IRQPriorityConfig
 *
 * @brief				:-
 *
 * @param[in]			:-
 * @param[in]			:-
 * @param[in]			:-
 *
 * @return				:-
 *
 * @note				:-
 *
*/
void GPIO_IRQPriorityConfig(uint8_t IRQNumber,uint32_t IRQPriority)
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
 * @fn					:- GPIO_IRQHandling
 *
 * @brief				:-
 *
 * @param[in]			:-
 * @param[in]			:-
 * @param[in]			:-
 *
 * @return				:-
 *
 * @note				:-
 *
*/
void GPIO_IRQHandling(uint8_t PinNumber)
{
	//clear the  EXTI PR resistor corresponding to the pin number
	if(EXTI-> PR & (1 << PinNumber))
	{
		//clear
		EXTI->PR |= (1 << PinNumber);
	}
}
