/*
 * ds1307.c
 *
 *  Created on: Aug 6, 2025
 *      Author: Sikandar Mulla
 */
#include <stdio.h>
#include <string.h>
#include "ds1307.h"

I2C_Handle_t g_DS1307i2cHandle;

/******************************HELPER FUNCTION PROTOTYPE***********************************/
static void DS1307_I2C_PinConfig(void);
static void DS1307_I2C_Config(void);
static void DS1307_Write(uint8_t value, uint8_t reg_address);
static uint8_t DS1307_Read (uint8_t reg_address);
static uint8_t bcd_to_binary(uint8_t value);
static uint8_t binary_to_bcd(uint8_t value);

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
 * @return				:- If it return 1 : CH = 1(Init failed) ::::   If it return 0 : CH = 0(Init Successed)
 *
 * @note				:-none
 *
*/
uint8_t DS1307_init(void)
{
	//1. Init the i2c pins
	DS1307_I2C_PinConfig();
	//2. Initialization the i2c peripheral
	DS1307_I2C_Config();
	//3. Enable the i2C peripheral
	I2C_PeriClockControl(DS1307_I2C, Enable);
	//4. Make clock halt = 0
	DS1307_Write(0x00, DS1307_ADDR_SEC);
	//5. Read back clock halt bit
	uint8_t clock_state = DS1307_Read (DS1307_ADDR_SEC);
	return ((clock_state >> 7) & 0x1);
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
void DS1307_Set_Current_Time(RTC_time_t *rtc_time)
{
	uint8_t seconds, hrs;
	seconds  = binary_to_bcd(rtc_time->seconds);
	seconds &= ~(1 << 7);
	DS1307_Write(seconds, DS1307_ADDR_SEC);
	DS1307_Write(binary_to_bcd(rtc_time->minutes), DS1307_ADDR_MIN);
	hrs = binary_to_bcd(rtc_time ->hours);
	if(rtc_time->time_format == TIME_FORMAT_24HRS)
	{
		hrs &= ~(1 << 6);
	}else
	{
		hrs |= (1 << 6);
		hrs = (rtc_time->time_format == TIME_FORMAT_12HRS_PM) ? hrs | (1 << 5) : hrs & ~(1 << 5);
	}
	DS1307_Write(hrs, DS1307_ADDR_HRS);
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
void DS1307_Get_Current_Time(RTC_time_t *rtc_time)
{
	uint8_t seconds,hrs;

	seconds = DS1307_Read(DS1307_ADDR_SEC);

	seconds &= ~( 1 << 7);

	rtc_time->seconds = bcd_to_binary(seconds);
	rtc_time->minutes = bcd_to_binary(DS1307_Read(DS1307_ADDR_MIN));

	hrs = DS1307_Read(DS1307_ADDR_HRS);
	if(hrs & ( 1 << 6)){
		//12 hr format
		rtc_time->time_format =  !((hrs & ( 1 << 5)) == 0) ;
		hrs &= ~(0x3 << 5);//Clear 6 and 5
	}else{
		//24 hr format
		rtc_time->time_format = TIME_FORMAT_24HRS;
	}

	rtc_time->hours = bcd_to_binary(hrs);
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
void DS1307_Set_Current_Date(RTC_date_t *rtc_date)
{
	DS1307_Write(binary_to_bcd(rtc_date->date),DS1307_ADDR_DATE);

	DS1307_Write(binary_to_bcd(rtc_date->month),DS1307_ADDR_MONTH);

	DS1307_Write(binary_to_bcd(rtc_date->year),DS1307_ADDR_YEAR);

	DS1307_Write(binary_to_bcd(rtc_date->day),DS1307_ADDR_DAY);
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
void DS1307_Get_Current_Date(RTC_date_t *rtc_date)
{
	rtc_date->day =  bcd_to_binary(DS1307_Read(DS1307_ADDR_DAY));
	rtc_date->date = bcd_to_binary(DS1307_Read(DS1307_ADDR_DATE));
	rtc_date->month = bcd_to_binary(DS1307_Read(DS1307_ADDR_MONTH));
	rtc_date->year = bcd_to_binary(DS1307_Read(DS1307_ADDR_YEAR));
}

/*****************************************************************************************/
/**********************************HELPER FUNCTION****************************************/
/*****************************************************************************************/
static void DS1307_I2C_PinConfig()
{
	GPIO_Handle_t i2c_sda ,i2c_scl;
	memset(&i2c_sda,0,sizeof(i2c_sda));
	memset(&i2c_scl,0,sizeof(i2c_scl));
	/*
	 * I2C1_SCL ==> PB6
	 * I2C1_SDA ==> PB7
	 */
	//SDA Config
	i2c_sda.pGPIOx								= DS1307_I2C_GPIO_PORT;
	i2c_sda.GPIO_PinConfig.GPIO_PinAltFunMode	= 4;
	i2c_sda.GPIO_PinConfig.GPIO_PinMode			= GPIO_MODE_ALTFN;
	i2c_sda.GPIO_PinConfig.GPIO_PinNumber		= DS1307_I2C_SDA_PIN;
	i2c_sda.GPIO_PinConfig.GPIO_PinOpType		= GPIO_OP_TYPE_OD;
	i2c_sda.GPIO_PinConfig.GPIO_PinPuPdControl	= DS1307_I2C_PUPD;
	i2c_sda.GPIO_PinConfig.GPIO_PinSpeed		= GPIO_HIGH_SPEED;

	GPIO_Init(&i2c_sda);

	//SCL Config
	i2c_scl.pGPIOx								= DS1307_I2C_GPIO_PORT;
	i2c_scl.GPIO_PinConfig.GPIO_PinAltFunMode	= 4;
	i2c_scl.GPIO_PinConfig.GPIO_PinMode			= GPIO_MODE_ALTFN;
	i2c_scl.GPIO_PinConfig.GPIO_PinNumber		= DS1307_I2C_SCL_PIN;
	i2c_scl.GPIO_PinConfig.GPIO_PinOpType		= GPIO_OP_TYPE_OD;
	i2c_scl.GPIO_PinConfig.GPIO_PinPuPdControl	= DS1307_I2C_PUPD;
	i2c_scl.GPIO_PinConfig.GPIO_PinSpeed		= GPIO_HIGH_SPEED;

	GPIO_Init(&i2c_scl);
}
/*****************************************************************************************/
static void DS1307_I2C_Config(void)
{
	g_DS1307i2cHandle.pI2Cx							= DS1307_I2C;
	g_DS1307i2cHandle.I2C_Config.I2C_ACKControl		= I2C_ACK_ENABLE;
	g_DS1307i2cHandle.I2C_Config.I2C_SCLSpeed		= DS1307_I2C_SPEED;
	I2C_Init(&g_DS1307i2cHandle);
}
/*****************************************************************************************/
static void DS1307_Write(uint8_t value, uint8_t reg_address)
{
	uint8_t tx[2];
	tx[0] = reg_address;
	tx[1] = value;
	I2C_MasterSendData(&g_DS1307i2cHandle, tx, 2, DS1307_I2C_ADDRESS, 0);
}
/*****************************************************************************************/
static uint8_t DS1307_Read (uint8_t reg_address)
{
	uint8_t Data;
	I2C_MasterSendData(&g_DS1307i2cHandle, &reg_address, 1, DS1307_I2C_ADDRESS, 0);
	I2C_MasterReceiveData(&g_DS1307i2cHandle, &Data, 1, DS1307_I2C_ADDRESS, 0);

	return Data;
}
/*****************************************************************************************/
static uint8_t bcd_to_binary(uint8_t value)
{
	uint8_t m , n;
	uint8_t bcd;
	bcd = value;
	if(value >= 10)
	{
		m = value /10;
		n = value % 10;
		bcd = (m << 4) | n ;
	}
	return bcd;
}
/*****************************************************************************************/
static uint8_t binary_to_bcd(uint8_t value)
{
	uint8_t m , n;
	m = (uint8_t) ((value >> 4 ) * 10);
	n =  value & (uint8_t)0x0F;
	return (m+n);
}
/*****************************************************************************************/






















