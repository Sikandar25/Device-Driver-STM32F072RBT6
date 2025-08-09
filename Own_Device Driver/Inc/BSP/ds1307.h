/*
 * ds1307.h
 *
 *  Created on: Aug 6, 2025
 *      Author: Sikandar Mulla
 */



#ifndef BSP_DS1307_H_
#define BSP_DS1307_H_

#include<stdio.h>
#include<stdint.h>
#include<stddef.h>

#include "stm32f072xx.h"

/* Application Configuration Items */
#define DS1307_I2C 							I2C1
#define DS1307_I2C_GPIO_PORT				GPIOB
#define DS1307_I2C_SDA_PIN					GPIO_PIN_7
#define DS1307_I2C_SCL_PIN					GPIO_PIN_6
#define DS1307_I2C_SPEED					I2C_SCL_SPEED_SM
#define DS1307_I2C_PUPD						GPIO_PIN_PU		// No Internal pullups


/*Register address*/
#define DS1307_ADDR_SEC						0x00
#define DS1307_ADDR_MIN						0x01
#define DS1307_ADDR_HRS						0x02
#define DS1307_ADDR_DAY						0x03
#define DS1307_ADDR_DATE					0x04
#define DS1307_ADDR_MONTH					0x05
#define DS1307_ADDR_YEAR					0x06


#define TIME_FORMAT_12HRS_AM				0
#define TIME_FORMAT_12HRS_PM				1
#define TIME_FORMAT_24HRS					2

#define DS1307_I2C_ADDRESS					0X68

#define SUNDAY								1;
#define	MONDAY								2;
#define TUESDAY								3;
#define WEDNESDAY							4;
#define THURSDAY							5;
#define FRIDAY								6;
#define SATURDAY							7;

/*Usaeful Structure*/
typedef struct
{
	uint8_t date;
	uint8_t month;
	uint8_t year;
	uint8_t day;
}RTC_date_t;

typedef struct
{
	uint8_t seconds;
	uint8_t minutes;
	uint8_t hours;
	uint8_t time_format;
}RTC_time_t;

//functional prototypes which are exposed to application
/* Function Prototypes*/

uint8_t DS1307_init(void);
void DS1307_Set_Current_Time(RTC_time_t *);
void DS1307_Get_Current_Time(RTC_time_t *);

void DS1307_Set_Current_Date(RTC_date_t *rtc_date);
void DS1307_Get_Current_Date(RTC_date_t *rtc_date);














#endif /* BSP_DS1307_H_ */
