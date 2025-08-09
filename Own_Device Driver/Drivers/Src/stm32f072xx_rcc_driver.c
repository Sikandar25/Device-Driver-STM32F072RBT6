/*
 * stm32f072xx_rcc_driver.c
 *
 *  Created on: Aug 6, 2025
 *      Author: Sikandar Mulla
 */

#include "stm32f072xx_rcc_driver.h"

/*****************************************************************************************/
/*
 * @fn					:- RCC peripheral clock 1 Configuration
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

uint32_t RCC_GetPCLK1Value(void)
{
    uint32_t pclk1;
    uint32_t SystemClock = 0;
    uint8_t clkSrc, ahbPrescaler, apb1Prescaler;

    // 1. Get system clock source
    clkSrc = (RCC->CFGR >> 2) & 0x3;

    if (clkSrc == 0)
    {
        SystemClock = 8000000; // HSI
    }
    else if (clkSrc == 1)
    {
        SystemClock = 0; // HSE (if used, fill your HSE value)
    }
    else if (clkSrc == 2)
    {
        SystemClock = 48000000; // PLL (most STM32F072 setups run PLL @ 48MHz)
    }

    // 2. Get AHB prescaler
    uint16_t ahbPrescTable[16] = {2, 2, 2, 2, 2, 2, 2, 2, 2, 4, 8, 16, 64, 128, 256, 512};
    ahbPrescaler = (RCC->CFGR >> 4) & 0xF;
    if (ahbPrescaler < 8)
    {
        ahbPrescaler = 1;
    }
    else
    {
        ahbPrescaler = ahbPrescTable[ahbPrescaler];
    }

    // 3. Get APB1 prescaler
    uint8_t apbPrescTable[8] = {1, 1, 1, 1, 2, 4, 8, 16};
    apb1Prescaler = (RCC->CFGR >> 8) & 0x7;

    apb1Prescaler = apbPrescTable[apb1Prescaler];

    // Final calculation
    pclk1 = (SystemClock / ahbPrescaler) / apb1Prescaler;

    return pclk1;
}


/*****************************************************************************************/
/*
 * @fn					:- RCC p clock 2 Configuration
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

uint32_t RCC_GetPCLK2Value(void);
