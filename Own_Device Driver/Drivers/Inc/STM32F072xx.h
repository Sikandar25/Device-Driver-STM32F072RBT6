/*
 * STM32F072xx.h
 *
 *  Created on: May 7, 2025
 *      Author: Sikandar Mulla
 */

#ifndef INC_STM32F072XX_H_
#define INC_STM32F072XX_H_

#include<stdio.h>
#include<stdint.h>
#include<stddef.h>


#define __vo  volatile
#define __weak __attribute__((weak))

/****************Processsor specific details*******************/
/*ARM Cortex Mx (M0) Processor NVIC ISERx Resistro Address*/
#define NVIC_ISER0 					((__vo uint32_t*) 0xE000E100)
//#define NVIC_ISER1 				((__vo uint32_t*) 0xE000E104)
//#define NVIC_ISER2 				((__vo uint32_t*) 0xE000E108)
//#define NVIC_ISER3 				((__vo uint32_t*) 0xE000E10C)

/*ARM Cortex Mx (M0) Processor NVIC ISERx Resistro Address*/
#define NVIC_ICER0 					((__vo uint32_t*) 0xE000E180)
//#define NVIC_ISER1 				((__vo uint32_t*) 0xE000E104)
//#define NVIC_ISER2 				((__vo uint32_t*) 0xE000E108)
//#define NVIC_ISER3 				((__vo uint32_t*) 0xE000E10C)

/*ARM Cortex Mx (M0) Processor NVIC ICERx Priority Base Address*/
#define NVIC_PR_BASE_ADDR 			((__vo uint32_t*) 0xE000E400)

/*ARM Cortex Mx (M0) Processor Number of Priority bits implemented in priority registor*/
#define No_PR_BITS_IMPLEMENTED 		2

/* we have to configure the mamory address for all memory
  available in controller  because addresses starts from 0x00000000 which are related to memory those 1st */

#define FLASH_BASEADDRESS			0x00000000U			//rather than writing U at the last we can write (uisnt32_t)
#define SRAM1_BASEADDRESS			0x20000000U
//#define SRAM2_BASEADDRESS			0x22000000U     this controller has no SRAM2 this address is belongs to stm32f072xb
#define ROM							0x1FFFC800U
#define SRAM						SRAM1_BASEADDRESS

/* now we are going to configure peripheral so
the peripheral address starts from APB1/APB 0x40000000 the 1st peripharal is TIM2 */

#define PERIPHERAL_BASEADDR				0x40000000U
#define APB1PERIPHERAL_BASEADDR			PERIPHERAL_BASEADDR
#define APB2PERIPHERAL_BASEADDR			(PERIPHERAL_BASEADDR + 0x00010000)
#define AHB1PERIPHERAL_BASEADDR			0x40020000U
#define AHB2PERIPHERAL_BASEADDR			0x48000000U



/* Base address of peripheral which are hanging on AHB2 bus
 * because all the peripharal are connected to AHB2
 * app peripheral should be define */

#define GPIOA_BASEADDRESS 			(AHB2PERIPHERAL_BASEADDR + 0x0000)
#define GPIOB_BASEADDRESS 			(AHB2PERIPHERAL_BASEADDR + 0x0400)
#define GPIOC_BASEADDRESS 			(AHB2PERIPHERAL_BASEADDR + 0x0800)
#define GPIOD_BASEADDRESS 			(AHB2PERIPHERAL_BASEADDR + 0x0C00)
#define GPIOE_BASEADDRESS 			(AHB2PERIPHERAL_BASEADDR + 0x1000)
#define GPIOF_BASEADDRESS 			(AHB2PERIPHERAL_BASEADDR + 0x1400)

/* Base address of peripheral which are hanging on AHB1 bus
 * because all the peripharal are connected to AHB1
 * app peripheral should be define */

#define RCC_BASEADDRESS				(AHB1PERIPHERAL_BASEADDR + 0x1000)

/* Base address of peripheral which are hanging on APB bus
 * because ALTERNATING FUNCION the peripharal are connected to APB BUS
 * app peripheral should be define */

#define I2C1_BASEADDRESS 			(APB1PERIPHERAL_BASEADDR + 0x5400)
#define I2C2_BASEADDRESS 			(APB1PERIPHERAL_BASEADDR + 0x5800)
#define USART1_BASEADDRESS 			(APB2PERIPHERAL_BASEADDR + 0x3800)
#define USART2_BASEADDRESS 			(APB1PERIPHERAL_BASEADDR + 0x4400)
#define USART3_BASEADDRESS 			(APB1PERIPHERAL_BASEADDR + 0x4800)
#define USART4_BASEADDRESS 			(APB1PERIPHERAL_BASEADDR + 0x4C00)
#define USART5_BASEADDRESS 			(APB1PERIPHERAL_BASEADDR + 0x5000)
#define USART6_BASEADDRESS 			(APB2PERIPHERAL_BASEADDR + 0x1400) //Add the Starting address  0x4001 1400 - 0x4001 17FF
#define USART7_BASEADDRESS 			(APB2PERIPHERAL_BASEADDR + 0x1800)
#define USART8_BASEADDRESS 			(APB2PERIPHERAL_BASEADDR + 0x1C00)
#define SPI1_BASEADDRESS 			(APB2PERIPHERAL_BASEADDR + 0x3000)
#define SPI2_BASEADDRESS 			(APB1PERIPHERAL_BASEADDR + 0x3800)
#define EXTI_BASEADDRESS 			(APB2PERIPHERAL_BASEADDR + 0x0400)
#define SYSCFG_BASEADDRESS 			(APB2PERIPHERAL_BASEADDR + 0x0000)



/********************************Peripheral resistors definition structure************************************/

/*rsistore of peripheral are MCU specific
 * so you have o modify them as per MCU
 * Refer reference Manual */
/*GPIO Resistor structure*/
typedef struct
{
	__vo uint32_t MODER;					//address offset 0x00
	__vo uint32_t OTYPER;				//address offset 0x04
	__vo uint32_t OSPEEDR;
	__vo uint32_t PUPDR;
	__vo uint32_t IDR;
	__vo uint32_t ODR;
	__vo uint32_t BSRR;
	__vo uint32_t LCKR;
	__vo uint32_t AFR[2];				//AFR[0] :-AFRL & AFR[1] :-AFRH
//	uint32_t AFRH;
	__vo uint32_t BRR;					// address offset 0x28
}GPIO_RegDef_t;

/*RCC Resistor structure*/
typedef struct
{
	__vo uint32_t CR;					//ADDRESS OFFSET 0x00
	__vo uint32_t CFGR;					//ADDRESS OFFSET 0x04
	__vo uint32_t CIR;
	__vo uint32_t APB2RSTR;
	__vo uint32_t APB1RSTR;
	__vo uint32_t AHBENR;
	__vo uint32_t APB2ENR;
	__vo uint32_t APB1ENR;
	__vo uint32_t BDCR;
	__vo uint32_t CSR;
	__vo uint32_t AHBRSTR;
	__vo uint32_t CFGR2;
	__vo uint32_t CFGR3;
	__vo uint32_t CR2;
}RCC_RegDef_t;

/*Peripheral resistor definition structure for EXTI*/
// GET the list RM EXTI Resistor Map
typedef struct
{
	__vo uint32_t IMR;					//address offset 0x00
	__vo uint32_t EMR;				//address offset 0x04
	__vo uint32_t RTSR;
	__vo uint32_t FTSR;
	__vo uint32_t SWIER;
	__vo uint32_t PR;					//address offset 0x14
}EXTI_RegDef_t;

/*Peripheral resistor definition structure for SYSCONFIG*/
// GET the list RM SYSCONFIG Resistor Map
typedef struct
{
	__vo uint32_t CFGR[2];					//address offset 0x00
	__vo uint32_t EXTICR[4];				//address offset 0x08
	__vo uint32_t RESERVED;
//	__vo uint32_t ;
//	__vo uint32_t SWIER;
//	__vo uint32_t PR;					//address offset 0x14
}SYSCFG_RegDef_t;


/*Peripheral resistor definition structure for SPI*/
// GET the list RM SPI Resistor Map
typedef struct
{
	__vo uint32_t CR1;			/*!< TODO,				Address*/
	__vo uint32_t CR2;			/*!< TODO,				Address*/
	__vo uint32_t SR;			/*!< TODO,				Address*/
	__vo uint32_t DR;			/*!< TODO,				Address*/
	__vo uint32_t CRCPR;			/*!< TODO,				Address*/
	__vo uint32_t RXCRCR;			/*!< TODO,				Address*/
	__vo uint32_t TXCRCR;			/*!< TODO,				Address*/
	__vo uint32_t I2SCFGR;			/*!< TODO,				Address*/
	__vo uint32_t I2SPR;			/*!< TODO,				Address*/
}SPI_RegDef_t;

/*Peripheral resistor definition structure for I2C*/
// GET the list RM I2C Resistor Map
typedef struct
{
	__vo uint32_t CR1;			/*!< TODO,				0x0  Address*/
	__vo uint32_t CR2;			/*!< TODO,				0x4  Address*/
	__vo uint32_t OAR1;			/*!< TODO,				0x8  Address*/
	__vo uint32_t OAR2;			/*!< TODO,				0xc  Address*/
	__vo uint32_t TIMINGR;		/*!< TODO,				0x10 Address*/
	__vo uint32_t TIMEOUTR;		/*!< TODO,				0x14 Address*/
	__vo uint32_t ISR;			/*!< TODO,				0x18 Address*/
	__vo uint32_t ICR;			/*!< TODO,				0x1c Address*/
	__vo uint32_t PECR;			/*!< TODO,				0x20 Address*/
	__vo uint32_t RXDR;			/*!< TODO,				0x24 Address*/
	__vo uint32_t TXDR;			/*!< TODO,				0x28 Address*/
}I2C_RegDef_t;

/*Peripheral resistor definition structure for USART*/
// GET the list RM USART Resistor Map
typedef struct
{
	__vo uint32_t CR1 ;			/*!< TODO,				0x0  Address*/
	__vo uint32_t CR2;			/*!< TODO,				0x4  Address*/
	__vo uint32_t CR3;			/*!< TODO,				0x8  Address*/
	__vo uint32_t BRR;			/*!< TODO,				0xc  Address*/
	__vo uint32_t GTPR;			/*!< TODO,				0x10 Address*/
	__vo uint32_t RTOR;			/*!< TODO,				0x14 Address*/
	__vo uint32_t RQR;			/*!< TODO,				0x18 Address*/
	__vo uint32_t ISR;			/*!< TODO,				0x1c Address*/
	__vo uint32_t ICR;			/*!< TODO,				0x20 Address*/
	__vo uint32_t RDR;			/*!< TODO,				0x24 Address*/
	__vo uint32_t TDR;			/*!< TODO,				0x28 Address*/
}USART_RegDef_t;

/*Peripheral definition*/

#define GPIOA ((GPIO_RegDef_t*) GPIOA_BASEADDRESS)
#define GPIOB ((GPIO_RegDef_t*) GPIOB_BASEADDRESS)
#define GPIOC ((GPIO_RegDef_t*) GPIOC_BASEADDRESS)
#define GPIOD ((GPIO_RegDef_t*) GPIOD_BASEADDRESS)
#define GPIOE ((GPIO_RegDef_t*) GPIOE_BASEADDRESS)
#define GPIOF ((GPIO_RegDef_t*) GPIOF_BASEADDRESS)

/* RCC definition*/
#define RCC  ((RCC_RegDef_t*) RCC_BASEADDRESS)

/* EXTI definition*/
#define EXTI ((EXTI_RegDef_t*) EXTI_BASEADDRESS)

/* SYSCFG definition*/
#define SYSCFG ((SYSCFG_RegDef_t*) SYSCFG_BASEADDRESS)

/* SPI Peripheral definition*/
#define SPI1 ((SPI_RegDef_t*) SPI1_BASEADDRESS)
#define SPI2 ((SPI_RegDef_t*) SPI2_BASEADDRESS)

/* I2C Peripheral definition*/
#define I2C1 ((I2C_RegDef_t*) I2C1_BASEADDRESS)
#define I2C2 ((I2C_RegDef_t*) I2C2_BASEADDRESS)

/* USART Peripheral definition*/
#define USART1 ((USART_RegDef_t*) USART1_BASEADDRESS)
#define USART2 ((USART_RegDef_t*) USART2_BASEADDRESS)
#define USART3 ((USART_RegDef_t*) USART3_BASEADDRESS)
#define USART4 ((USART_RegDef_t*) USART4_BASEADDRESS)
#define USART5 ((USART_RegDef_t*) USART5_BASEADDRESS)
#define USART6 ((USART_RegDef_t*) USART6_BASEADDRESS)
#define USART7 ((USART_RegDef_t*) USART7_BASEADDRESS)
#define USART8 ((USART_RegDef_t*) USART8_BASEADDRESS)

/*Clock Enable Macro*/

#define GPIOA_PCLK_EN()	(RCC->AHBENR |= (1 << 17))
#define GPIOB_PCLK_EN()	(RCC->AHBENR |= (1 << 18))
#define GPIOC_PCLK_EN()	(RCC->AHBENR |= (1 << 19))
#define GPIOD_PCLK_EN()	(RCC->AHBENR |= (1 << 20))
#define GPIOE_PCLK_EN()	(RCC->AHBENR |= (1 << 21))
#define GPIOF_PCLK_EN()	(RCC->AHBENR |= (1 << 22))

/* Clock enable macro for I2Cx Peripheral */

#define I2C1_PCLK_EN()  (RCC ->APB1ENR |= (1 << 21))
#define I2C2_PCLK_EN()  (RCC ->APB1ENR |= (1 << 22))

/* Clock enable macro for SPIx Peripheral */

#define SPI1_PCLK_EN()  (RCC ->APB2ENR |= (1 << 12))
#define SPI2_PCLK_EN()  (RCC ->APB1ENR |= (1 << 14))

/* Clock enable macro for USARTx Peripheral */

#define USART1_PCLK_EN()  (RCC ->APB2ENR |= (1 << 14))
#define USART2_PCLK_EN()  (RCC ->APB1ENR |= (1 << 17))
#define USART3_PCLK_EN()  (RCC ->APB1ENR |= (1 << 18))
#define USART4_PCLK_EN()  (RCC ->APB1ENR |= (1 << 19))
#define USART5_PCLK_EN()  (RCC ->APB1ENR |= (1 << 20))
#define USART6_PCLK_EN()  (RCC ->APB2ENR |= (1 << 5))
#define USART7_PCLK_EN()  (RCC ->APB2ENR |= (1 << 6))
#define USART8_PCLK_EN()  (RCC ->APB2ENR |= (1 << 7))

/* Clock enable macro for SYS Config Peripheral */

#define SYSCFG_PCLK_EN()  (RCC->APB2ENR |= (1 << 0))

/* Clock enable macro for Interrupt Peripheral */
//#define EXTI_SYScf_EN()  (RCC ->APB2ENR |= (1 << 0))				// Not Configured Yet Please Modify Afterwards

/*Clock Disable Macro*/

#define GPIOA_PCLK_DI()	(RCC->AHBENR &= ~(1 << 0))
#define GPIOB_PCLK_DI()	(RCC->AHBENR &= ~(1 << 1))
#define GPIOC_PCLK_DI()	(RCC->AHBENR &= ~(1 << 2))
#define GPIOD_PCLK_DI()	(RCC->AHBENR &= ~(1 << 3))
#define GPIOE_PCLK_DI()	(RCC->AHBENR &= ~(1 << 4))
#define GPIOF_PCLK_DI()	(RCC->AHBENR &= ~(1 << 5))

/* Clock Disabe macro for I2Cx Peripheral */

#define I2C1_PCLK_DI()  (RCC ->APB1ENR &= ~(1 << 21))
#define I2C2_PCLK_DI()  (RCC ->APB1ENR &= ~(1 << 22))

/* Clock Disable macro for SPIx Peripheral */

#define SPI1_PCLK_DI()  (RCC ->APB2ENR &= ~(1 << 12))
#define SPI2_PCLK_DI()  (RCC ->APB1ENR &= ~(1 << 14))

/* Clock Disable macro for USARTx Peripheral */

#define USART1_PCLK_DI()  (RCC ->APB2ENR &= ~(1 << 14))
#define USART2_PCLK_DI()  (RCC ->APB1ENR &= ~(1 << 17))
#define USART3_PCLK_DI()  (RCC ->APB1ENR &= ~(1 << 18))
#define USART4_PCLK_DI()  (RCC ->APB1ENR &= ~(1 << 19))
#define USART5_PCLK_DI()  (RCC ->APB1ENR &= ~(1 << 20))
#define USART6_PCLK_DI()  (RCC ->APB2ENR &= ~(1 << 5))
#define USART7_PCLK_DI()  (RCC ->APB2ENR &= ~(1 << 6))
#define USART8_PCLK_DI()  (RCC ->APB2ENR &= ~(1 << 7))

/* Clock enable macro for Interrupt Peripheral */


/*Macros to Reset GPIOx Peripheral*/
#define GPIOA_REG_RESET()		do{(RCC->AHBRSTR |= (1<<17)); (RCC->AHBRSTR &= ~(1<<17));}while(0)
#define GPIOB_REG_RESET()		do{(RCC->AHBRSTR |= (1<<18)); (RCC->AHBRSTR &= ~(1<<18));}while(0)
#define GPIOC_REG_RESET()		do{(RCC->AHBRSTR |= (1<<19)); (RCC->AHBRSTR &= ~(1<<19));}while(0)
#define GPIOD_REG_RESET()		do{(RCC->AHBRSTR |= (1<<20)); (RCC->AHBRSTR &= ~(1<<20));}while(0)
#define GPIOE_REG_RESET()		do{(RCC->AHBRSTR |= (1<<21)); (RCC->AHBRSTR &= ~(1<<21));}while(0)
#define GPIOF_REG_RESET()		do{(RCC->AHBRSTR |= (1<<22)); (RCC->AHBRSTR &= ~(1<<22));}while(0)

/*Macros to Reset SPIx Peripheral*/
#define SPI1_REG_RESET()		do{(RCC->APB2RSTR |= (1<<12)); (RCC->AHBRSTR &= ~(1<<12));}while(0)
#define SPI2_REG_RESET()		do{(RCC->APB1RSTR |= (1<<14)); (RCC->AHBRSTR &= ~(1<<14));}while(0)

/*Macros to Reset I2Cx Peripheral*/
#define I2C1_REG_RESET()		do{(RCC->APB1RSTR |= (1<<21)); (RCC->AHBRSTR &= ~(1<<21));}while(0)
#define I2C2_REG_RESET()		do{(RCC->APB1RSTR |= (1<<22)); (RCC->AHBRSTR &= ~(1<<22));}while(0)

/*Macros to Reset USARTx Peripheral*/
#define USART1_REG_RESET()		do{(RCC->APB2RSTR |= (1<<14)); (RCC->AHBRSTR &= ~(1<<21));}while(0)
#define USART2_REG_RESET()		do{(RCC->APB1RSTR |= (1<<17)); (RCC->AHBRSTR &= ~(1<<22));}while(0)
#define USART3_REG_RESET()		do{(RCC->APB1RSTR |= (1<<18)); (RCC->AHBRSTR &= ~(1<<21));}while(0)
#define USART4_REG_RESET()		do{(RCC->APB1RSTR |= (1<<19)); (RCC->AHBRSTR &= ~(1<<22));}while(0)
#define USART5_REG_RESET()		do{(RCC->APB1RSTR |= (1<<20)); (RCC->AHBRSTR &= ~(1<<21));}while(0)
#define USART6_REG_RESET()		do{(RCC->APB2RSTR |= (1<<5));  (RCC->AHBRSTR &= ~(1<<22));}while(0)
#define USART7_REG_RESET()		do{(RCC->APB2RSTR |= (1<<6));  (RCC->AHBRSTR &= ~(1<<21));}while(0)
#define USART8_REG_RESET()		do{(RCC->APB2RSTR |= (1<<7));  (RCC->AHBRSTR &= ~(1<<22));}while(0)

/*Return port code for given GPIOx base address*/
#define GPIO_BASEADDR_TO_CODE(x)	(	(x == GPIOA) ? 0 : \
										(x == GPIOB) ? 1 : \
										(x == GPIOC) ? 2 : \
										(x == GPIOD) ? 3 : \
										(x == GPIOE) ? 4 : \
										(x == GPIOF) ? 5 : 0    )

/*IRQ (Interrupt Request) Number of STM32F072xx MCU For GPIO
 * Note:- Update these macros with valid values according to yur MCU
 * TODO:- follow RM and IRQ for different EXTI*/
#define IRQ_NO_EXTI0_1		5
#define IRQ_NO_EXTI2_3		6
#define IRQ_NO_EXTI4_15		7

/*Macros for all the possible priority levels*/
#define NVIC_IRQ_PRIO		0
#define NVIC_IRQ_PRI1 		1
#define NVIC_IRQ_PRI2 		2
#define NVIC_IRQ_PRI3 		3
#define NVIC_IRQ_PRI4 		4
#define NVIC_IRQ_PRI5 		5
#define NVIC_IRQ_PRI6 		6

/*Some Generic Macros */

#define Enable 				1
#define Disable 			0
#define Set		 			Enable
#define Reset   			Disable
#define GPIO_Pin_Set		Set
#define GPIO_Pin_ReSet		Reset
#define FLAG_SET			Set
#define FLAG_RESET			Reset

/***********************************************************************************
 	 	 BIT POSITION DEFINNITION FOR SPI PERIPHERAL
 ***********************************************************************************/
/*
 * BIT POSITION DEFINNITION FOR CR1 Reg.
 */
#define SPI_CR1_CPHA		0					//SPI_CPHA
#define SPI_CR1_CPOL		1					//SPI_CPOL
#define SPI_CR1_MODE		2					//MODE_Master_Slave
#define SPI_CR1_BR			3					//BR_Baud_Rate
#define SPI_CR1_SPE			6
#define SPI_CR1_LSBFIRST	7
#define SPI_CR1_SSI			8
#define SPI_CR1_SSM			9
#define SPI_CR1_RXONLY		10					//Receive Only For Simplex
#define SPI_CR1_DFF			11					//CRC_DFF_16bit or 8bit
#define SPI_CR1_CRCNEXT		12
#define SPI_CR1_CRCEN		13
#define SPI_CR1_BIDIOE		14
#define SPI_CR1_BIDIMODE	15					//BIDI_For full Duplex

/*
 * BIT POSITION DEFINNITION FOR CR2 Reg
 */
#define SPI_CR2_RXDMAEN		0
#define SPI_CR2_TXDMAEN		1
#define SPI_CR2_SSOE		2
#define SPI_CR2_FRF			4
#define SPI_CR2_ERRIE		5
#define SPI_CR2_RXNEIE		6
#define SPI_CR2_TXEIE		7

/*
 * BIT POSITION DEFINNITION FOR SR Reg
 */
#define SPI_SR_RXNE			0
#define SPI_SR_TXE			1
#define SPI_SR_CHSIDE		2
#define SPI_SR_UDR			3
#define SPI_SR_CRCERR		4
#define SPI_SR_MODF			5
#define SPI_SR_OVR			6
#define SPI_SR_BSY			7
#define SPI_SR_FRE			8

/*
 * IRQ (Interrupt Request) Number of STM32F072xx MCU For SPI
 * Note:- Update these macros with valid values according to yur MCU
 * TODO:- follow RM and IRQ for different SPI
 */
#define IRQ_NO_SPI2  			(26)
//#define IRQ_NO_SPI1
//#define IRQ_

/***********************************************************************************
 	 	 BIT POSITION DEFINNITION FOR I2C PERIPHERAL
 ***********************************************************************************/
/*
 * BIT POSITION DEFINNITION FOR CR1 Reg.
 */
#define I2C_CR1_PE				0					//I2C_PE
#define I2C_CR1_TXIE			1					//I2C_TXIE
#define I2C_CR1_RXIE			2					//I2C_RXIE
#define I2C_CR1_ADDRIE			3					//Address match interrupt enable (slave only)
#define I2C_CR1_NACKIE			4					//Not acknowledge received interrupt enable
#define I2C_CR1_STOPIE			5					//Stop Detection interrupt Enable
#define I2C_CR1_TCIE			6					//Transfer complete Enable
#define I2C_CR1_ERRIE			7					//ERR Interrupt Enable
#define I2C_CR1_DNF0			8					//Digital noise filter
#define I2C_CR1_DNF1			9
#define I2C_CR1_DNF2			10
#define I2C_CR1_DNF3			11					// till this bit digital noise filter
#define I2C_CR1_ANFOFF			12					// Analog noise filter off
#define I2C_CR1_TXDMAEN			14					//DMA Transmission Request Enable
#define I2C_CR1_RXDMAEN			15					//DMA Reception Request Enable
#define I2C_CR1_SBC				16					//Slave byte Control
#define I2C_CR1_NOSTRETCH		17					//Clock stretching Disable
#define I2C_CR1_WUPEN			18					//Wake up from Stop Mode
#define I2C_CR1_GCEN			19					//General Call Enable
#define I2C_CR1_SMBHEN			20					//
#define I2C_CR1_SMBDEN			21					//
#define I2C_CR1_ALERTEN			22					//SMBus Alert  Enable
#define I2C_CR1_PECEN			23					//PEC Enable

/*
 * BIT POSITION DEFINNITION FOR CR2 Reg
 */
#define I2C_CR2_SADD0			0
#define I2C_CR2_SADD1			1
#define I2C_CR2_SADD2			2
#define I2C_CR2_SADD3			3
#define I2C_CR2_SADD4			4
#define I2C_CR2_SADD5			5
#define I2C_CR2_SADD6			6
#define I2C_CR2_SADD7			7
#define I2C_CR2_SADD8			8
#define I2C_CR2_SADD9			9
#define I2C_CR2_RD_WRN			10
#define I2C_CR2_ADD10			11
#define I2C_CR2_HEAD01R			12
#define I2C_CR2_START			13
#define I2C_CR2_STOP			14
#define I2C_CR2_NACK			15
#define I2C_CR2_NBYTES0			16
#define I2C_CR2_NBYTES1			17
#define I2C_CR2_NBYTES2			18
#define I2C_CR2_NBYTES3			19
#define I2C_CR2_NBYTES4			20
#define I2C_CR2_NBYTES5			21
#define I2C_CR2_NBYTES6			22
#define I2C_CR2_NBYTES7			23
#define I2C_CR2_RELOAD			24
#define I2C_CR2_AUTOEND			25
#define I2C_CR2_PECBYTE			26

/*
 * BIT POSITION DEFINNITION FOR TIMINGR Reg
 */
#define I2C_TIMINGR_SCLL0			0
#define I2C_TIMINGR_SCLL1			1
#define I2C_TIMINGR_SCLL2			2
#define I2C_TIMINGR_SCLL3			3
#define I2C_TIMINGR_SCLL4			4
#define I2C_TIMINGR_SCLL5			5
#define I2C_TIMINGR_SCLL6			6
#define I2C_TIMINGR_SCLL7			7
#define I2C_TIMINGR_SCLH0			8
#define I2C_TIMINGR_SCLH1			9
#define I2C_TIMINGR_SCLH2			10
#define I2C_TIMINGR_SCLH3			11
#define I2C_TIMINGR_SCLH4			12
#define I2C_TIMINGR_SCLH5			13
#define I2C_TIMINGR_SCLH6			14
#define I2C_TIMINGR_SCLH7			15
#define I2C_TIMINGR_SDADEL0			16
#define I2C_TIMINGR_SDADEL1			17
#define I2C_TIMINGR_SDADEL2			18
#define I2C_TIMINGR_SDADEL3			19
#define I2C_TIMINGR_SCLSDA0			20
#define I2C_TIMINGR_SCLSDA1			21
#define I2C_TIMINGR_SCLSDA2			22
#define I2C_TIMINGR_SCLSDA3			23
#define I2C_TIMINGR_PRESC0			28
#define I2C_TIMINGR_PRESC1			29
#define I2C_TIMINGR_PRESC2			30
#define I2C_TIMINGR_PRESC3			31

/*
 * BIT POSITION DEFINNITION FOR TIMEOUTR Reg
 */
#define I2C_TIMEOUTR_TIMOUTA0	 		0
#define I2C_TIMEOUTR_TIMOUTA1			1
#define I2C_TIMEOUTR_TIMOUTA2			2
#define I2C_TIMEOUTR_TIMOUTA3			3
#define I2C_TIMEOUTR_TIMOUTA4			4
#define I2C_TIMEOUTR_TIMOUTA5			5
#define I2C_TIMEOUTR_TIMOUTA6			6
#define I2C_TIMEOUTR_TIMOUTA7			7
#define I2C_TIMEOUTR_TIMOUTA8			8
#define I2C_TIMEOUTR_TIMOUTA9			9
#define I2C_TIMEOUTR_TIMOUTA10			10
#define I2C_TIMEOUTR_TIMOUTA11			11
#define I2C_TIMEOUTR_TIDLE				12
#define I2C_TIMEOUTR_TIMEOUTEN			15
#define I2C_TIMEOUTR_TIMEOUTB0			16
#define I2C_TIMEOUTR_TIMEOUTB1			17
#define I2C_TIMEOUTR_TIMEOUTB2			18
#define I2C_TIMEOUTR_TIMEOUTB3			19
#define I2C_TIMEOUTR_TIMEOUTB4			20
#define I2C_TIMEOUTR_TIMEOUTB5			21
#define I2C_TIMEOUTR_TIMEOUTB6			22
#define I2C_TIMEOUTR_TIMEOUTB7			23
#define I2C_TIMEOUTR_TIMEOUTB8			24
#define I2C_TIMEOUTR_TIMEOUTB9			25
#define I2C_TIMEOUTR_TIMEOUTB10			26
#define I2C_TIMEOUTR_TIMEOUTB11			27
#define I2C_TIMEOUTR_TEXTEN				31

/*
 * BIT POSITION DEFINNITION FOR ISR Reg
 */
#define I2C_ISR_TXE				0
#define I2C_ISR_TXIS			1
#define I2C_ISR_RXNE			2
#define I2C_ISR_ADDR			3
#define I2C_ISR_NACKF			4
#define I2C_ISR_STOPF			5
#define I2C_ISR_TC				6
#define I2C_ISR_TCR				7
#define I2C_ISR_BERR			8
#define I2C_ISR_ARLO			9
#define I2C_ISR_OVR				10
#define I2C_ISR_PECERR			11
#define I2C_ISR_TIMEOUT			12
#define I2C_ISR_ALERT			13
#define I2C_ISR_BUSY			14
#define I2C_ISR_DIR				15
#define I2C_ISR_ADDCODE0		17
#define I2C_ISR_ADDCODE1		18
#define I2C_ISR_ADDCODE2		19
#define I2C_ISR_ADDCODE3		20
#define I2C_ISR_ADDCODE4		21
#define I2C_ISR_ADDCODE5		22
#define I2C_ISR_ADDCODE6		23

/*
 * BIT POSITION DEFINNITION FOR ICR Reg
 */
#define I2C_ICR_ADDRCF			3
#define I2C_ICR_NACKCF			4
#define I2C_ICR_STOPCF			5
#define I2C_ICR_BERRCF			8
#define I2C_ICR_ARLOCF			9
#define I2C_ICR_OVRCF			10
#define I2C_ICR_PECCF			11
#define I2C_ICR_TIMOUTCF		12
#define I2C_ICR_ALERTCF			13


/*
 * IRQ (Interrupt Request) Number of STM32F072xx MCU For I2C
 * Note:- Update these macros with valid values according to yur MCU
 * TODO:- follow RM and IRQ for different I2C
 */
#define IRQ_NO_I2C1_EV     31
#define IRQ_NO_I2C1_ER     32
#define IRQ_NO_I2C2_EV_ER     33
//#define IRQ_NO_I2C2_ER     34
//#define IRQ_

/***********************************************************************************
 	 	 BIT POSITION DEFINNITION FOR I2C PERIPHERAL
 ***********************************************************************************/
/*
 * BIT POSITION DEFINNITION FOR CR1 Reg.
 */
#define USART_CR1_UE						0
#define USART_CR1_UESM						1
#define USART_CR1_RE						2
#define USART_CR1_TE						3
#define USART_CR1_IDLEIE					4
#define USART_CR1_RXNEIE					5
#define USART_CR1_TCIE						6
#define USART_CR1_TXEIE						7
#define USART_CR1_PEIE						8
#define USART_CR1_PS						9
#define USART_CR1_PCE						10
#define USART_CR1_WAKE						11
#define USART_CR1_M							12
#define USART_CR1_MME						13
#define USART_CR1_CMIE						14
#define USART_CR1_OVER8						15
#define USART_CR1_DEDT0						16
#define USART_CR1_DEDT1						17
#define USART_CR1_DEDT2						18
#define USART_CR1_DEDT3						19
#define USART_CR1_DEDT4						20
#define USART_CR1_DEAT0						21
#define USART_CR1_DEAT1						22
#define USART_CR1_DEAT2						23
#define USART_CR1_DEAT3						24
#define USART_CR1_DEAT4						25
#define USART_CR1_RTOIE						26
#define USART_CR1_EOBIE						27
#define USART_CR1_M1						28

/*
 * BIT POSITION DEFINNITION FOR CR2 Reg
 */
#define USART_CR2_ADDM7						4
#define USART_CR2_LBDL						5
#define USART_CR2_LBDIE						6
#define USART_CR2_LBCL						8
#define USART_CR2_CPHA						9
#define USART_CR2_CPOL						10
#define USART_CR2_CLKEN						11
#define USART_CR2_STOP0						12
#define USART_CR2_STOP1						13
#define USART_CR2_LINEN						14
#define USART_CR2_SWAP						15
#define USART_CR2_RXINV						16
#define USART_CR2_TXINV						17
#define USART_CR2_DATAINV					18
#define USART_CR2_MSBFIRST					19
#define USART_CR2_ABREN						20
#define USART_CR2_ABRMOD0					21
#define USART_CR2_ABRMOD1					22
#define USART_CR2_RTOEN						23
#define USART_CR2_ADD0						24
#define USART_CR2_ADD1						25
#define USART_CR2_ADD2						26
#define USART_CR2_ADD3						27
#define USART_CR2_ADD4						28
#define USART_CR2_ADD5						29
#define USART_CR2_ADD6						30
#define USART_CR2_ADD7						31

/*
 * BIT POSITION DEFINNITION FOR CR3 Reg
 */
#define USART_CR3_EIE						0
#define USART_CR3_IREN 						1
#define USART_CR3_IRLP						2
#define USART_CR3_HDSEL						3
#define USART_CR3_NACK						4
#define USART_CR3_SCEN						5
#define USART_CR3_DMAR						6
#define USART_CR3_DMAT						7
#define USART_CR3_RTSE						8
#define USART_CR3_CTSE						9
#define USART_CR3_CTSIE						10
#define USART_CR3_ONEBIT					11
#define USART_CR3_OVRDIS					12
#define USART_CR3_DDRE 						13
#define USART_CR3_DEM						14
#define USART_CR3_DEP						15
#define USART_CR3_SCARCNT0					17
#define USART_CR3_SCARCNT1					18
#define USART_CR3_SCARCNT2					19
#define USART_CR3_WUS0						20
#define USART_CR3_WUS1						21
#define USART_CR3_WUFIE						22

/*
 * BIT POSITION DEFINNITION FOR ISR Reg
 */
#define USART_ISR_PE						0
#define USART_ISR_FE						1
#define USART_ISR_NF						2
#define USART_ISR_ORE						3
#define USART_ISR_IDLE						4
#define USART_ISR_RXNE						5
#define USART_ISR_TC 						6
#define USART_ISR_TXE						7
#define USART_ISR_LBDF						8
#define USART_ISR_CTSIF						9
#define USART_ISR_CTS 						10
#define USART_ISR_RTOF						11
#define USART_ISR_EOBF						12
#define USART_ISR_ABRE						14
#define USART_ISR_ABRF						15
#define USART_ISR_BUSY						16
#define USART_ISR_CMF						17
#define USART_ISR_SBKF						18
#define USART_ISR_RWU						19
#define USART_ISR_WUF						20
#define USART_ISR_TEACK						21
#define USART_ISR_REACK						22

/*
 * BIT POSITION DEFINNITION FOR ICE Reg
 */
#define USART_ICR_PECF						0
#define USART_ICR_FECF						1
#define USART_ICR_NCF						2
#define USART_ICR_ORECF						3
#define USART_ICR_IDLECF					4
#define USART_ICR_TCCF						6
#define USART_ICR_LBDCF						8
#define USART_ICR_CTSCF						9
#define USART_ICR_RTOCF						11
#define USART_ICR_EOBCF						12
#define USART_ICR_CMCF						17
#define USART_ICR_WUCF						20

/*
 * IRQ (Interrupt Request) Number of STM32F072xx MCU For USART
 * Note:- Update these macros with valid values according to your MCU
 * TODO:- follow RM and IRQ for different USART
 */
// IRQ numbers for USARTs in STM32F072xx (vector table index -16 = IRQ number)
#define IRQ_NO_USART1     					27    // USART1 global interrupt
#define IRQ_NO_USART2     					28    // USART2 global interrupt
#define IRQ_NO_USART3_4   					29    // Shared IRQ: USART3 and USART4
#define IRQ_NO_USART5_8   					30    // Shared IRQ: USART5 to USART8

/***************************************************************************************************************/
/************************************ Including Header Driver Files ********************************************/
/***************************************************************************************************************/

#include "stm32f072xx_gpio_gpio_driver.h"
#include "stm32f072xx_spi_driver.h"
#include "stm32f072xx_i2c_driver.h"
#include "stm32f072xx_usart_driver.h"
#include "stm32f072xx_rcc_driver.h"


#endif /* INC_STM32F072XX_H_ */
