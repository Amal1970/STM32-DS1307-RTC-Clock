/*
 * stm32f407xx.h
 *
 *  Created on: Dec 22, 2026
 *      Author: amal1
 */

#ifndef INC_STM32F407XX_H_
#define INC_STM32F407XX_H_

#include <stdint.h>
#include <stddef.h>

#define __vo 	volatile
#define	__weak __attribute__((weak))

// processor specific macros
#define NVIC_ISER0		((__vo uint32_t *)0xE000E100U)
#define NVIC_ISER1		((__vo uint32_t *)0xE000E104U)
#define NVIC_ISER2		((__vo uint32_t *)0xE000E108U)
#define NVIC_ISER3		((__vo uint32_t *)0xE000E10CU)

#define NVIC_ICER0 		((__vo uint32_t *)0xE000E180U)
#define NVIC_ICER1		((__vo uint32_t *)0xE000E184U)
#define NVIC_ICER2  	((__vo uint32_t *)0xE000E188U)
#define NVIC_ICER3		((__vo uint32_t *)0xE000E18CU)

#define NVIC_IPR_BASE_ADDR	((__vo uint32_t *)0xE000E400U)

// Base addresses of Flash and SRAM
#define FLASH_BASEADDR	0x08000000U
#define SRAM1_BASEADDR	0x20000000U
#define SRAM2_BASEADDR	0x2001C000U
#define SRAM_BASEADDR	SRAM1_BASEADDR
#define ROM_BASEADDR	0x1FFF0000U

// AHBx and APBx bus peripheral base addresses
#define PERIPH_BASEADDR			0x40000000U
#define APB1_BASEADDR			PERIPH_BASEADDR
#define APB2_BASEADDR			0x40010000U
#define AHB1_BASEADDR			0x40020000U
#define AHB2_BASEADDR			0x50000000U
#define AHB3_BASEADDR			0xA0000000U

#define I2C1_BASEADDR		(APB1_BASEADDR + 0x5400U)
#define I2C2_BASEADDR		(APB1_BASEADDR + 0x5800U)
#define I2C3_BASEADDR		(APB1_BASEADDR + 0x5C00U)

#define GPIOA_BASEADDR		(AHB1_BASEADDR + 0x0000U)
#define GPIOB_BASEADDR		(AHB1_BASEADDR + 0x0400U)
#define GPIOC_BASEADDR		(AHB1_BASEADDR + 0x0800U)
#define GPIOD_BASEADDR		(AHB1_BASEADDR + 0x0C00U)
#define GPIOE_BASEADDR		(AHB1_BASEADDR + 0x1000U)
#define GPIOF_BASEADDR		(AHB1_BASEADDR + 0x1400U)
#define GPIOG_BASEADDR		(AHB1_BASEADDR + 0x1800U)
#define GPIOH_BASEADDR		(AHB1_BASEADDR + 0x1C00U)
#define GPIOI_BASEADDR		(AHB1_BASEADDR + 0x2000U)

#define SYSCFG_BASEADDR		(APB2_BASEADDR + 0x3800U)
#define EXTI_BASEADDR		(APB2_BASEADDR + 0x3C00U)
#define	RCC_BASEADDR		(AHB1_BASEADDR + 0x3800U)

// peripheral definition structures

// GPIO
typedef struct{
	__vo uint32_t MODER;
	__vo uint32_t OTYPER;
	__vo uint32_t OSPEEDR;
	__vo uint32_t PUPDR;
	__vo uint32_t IDR;
	__vo uint32_t ODR;
	__vo uint32_t BSRR;
	__vo uint32_t LCKR;
	__vo uint32_t AFR[2];
}GPIO_RegDef_t;

// SYSCFG
typedef struct{
	__vo uint32_t MEMRMP;
	__vo uint32_t PMC;
	__vo uint32_t EXTICR[4];
	__vo uint32_t CMPCR;
}SYSCFG_RegDef_t;

// EXTI
typedef struct{
	__vo uint32_t IMR;
	__vo uint32_t EMR;
	__vo uint32_t RTSR;
	__vo uint32_t FTSR;
	__vo uint32_t SWIER;
	__vo uint32_t PR;
}EXTI_RegDef_t;

// RCC
typedef struct{
	__vo uint32_t CR;
	__vo uint32_t PLLCFGR;
	__vo uint32_t CFGR;
	__vo uint32_t CIR;
	__vo uint32_t AHB1RSTR;
	__vo uint32_t AHB2RSTR;
	__vo uint32_t AHB3RSTR;
	uint32_t RESERVED0;
	__vo uint32_t APB1RSTR;
	__vo uint32_t APB2RSTR;
	uint32_t RESERVED1[2];
	__vo uint32_t AHB1ENR;
	__vo uint32_t AHB2ENR;
	__vo uint32_t AHB3ENR;
	uint32_t RESERVED2;
	__vo uint32_t APB1ENR;
	__vo uint32_t APB2ENR;
	uint32_t RESERVED3[2];
	__vo uint32_t AHB1LPENR;
	__vo uint32_t AHB2LPENR;
	__vo uint32_t AHB3LPENR;
	uint32_t RESERVED4;
	__vo uint32_t APB1LPENR;
	__vo uint32_t APB2LPENR;
	uint32_t RESERVED5[2];
	__vo uint32_t BDCR;
	__vo uint32_t CSR;
	uint32_t RESERVED6[2];
	__vo uint32_t SSCGR;
	__vo uint32_t PLLI2SCFGR;
}RCC_RegDef_t;

// I2C
typedef struct{
	__vo uint32_t CR1;
	__vo uint32_t CR2;
	__vo uint32_t OAR1;
	__vo uint32_t OAR2;
	__vo uint32_t DR;
	__vo uint32_t SR1;
	__vo uint32_t SR2;
	__vo uint32_t CCR;
	__vo uint32_t TRISE;
	__vo uint32_t FLTR;
}I2C_RegDef_t;

// peripheral definitions

#define GPIOA			((GPIO_RegDef_t *)GPIOA_BASEADDR)
#define GPIOB			((GPIO_RegDef_t *)GPIOB_BASEADDR)
#define GPIOC			((GPIO_RegDef_t *)GPIOC_BASEADDR)
#define GPIOD			((GPIO_RegDef_t *)GPIOD_BASEADDR)
#define GPIOE			((GPIO_RegDef_t *)GPIOE_BASEADDR)
#define GPIOF			((GPIO_RegDef_t *)GPIOF_BASEADDR)
#define GPIOG			((GPIO_RegDef_t *)GPIOG_BASEADDR)
#define GPIOH			((GPIO_RegDef_t *)GPIOH_BASEADDR)
#define GPIOI			((GPIO_RegDef_t *)GPIOI_BASEADDR)

#define I2C1			((I2C_RegDef_t *)I2C1_BASEADDR)
#define I2C2			((I2C_RegDef_t *)I2C2_BASEADDR)
#define I2C3			((I2C_RegDef_t *)I2C3_BASEADDR)

#define SYSCFG			((SYSCFG_RegDef_t *)SYSCFG_BASEADDR)
#define EXTI			((EXTI_RegDef_t *)EXTI_BASEADDR)
#define RCC				((RCC_RegDef_t *)RCC_BASEADDR)

// clock enable macros
#define GPIOA_PCLK_EN()		(RCC->AHB1ENR |= (1U << 0))
#define GPIOB_PCLK_EN()		(RCC->AHB1ENR |= (1U << 1))
#define GPIOC_PCLK_EN()		(RCC->AHB1ENR |= (1U << 2))
#define GPIOD_PCLK_EN()		(RCC->AHB1ENR |= (1U << 3))
#define GPIOE_PCLK_EN()		(RCC->AHB1ENR |= (1U << 4))
#define GPIOF_PCLK_EN()		(RCC->AHB1ENR |= (1U << 5))
#define GPIOG_PCLK_EN()		(RCC->AHB1ENR |= (1U << 6))
#define GPIOH_PCLK_EN()		(RCC->AHB1ENR |= (1U << 7))
#define GPIOI_PCLK_EN()		(RCC->AHB1ENR |= (1U << 8))

#define SYSCFG_PCLK_EN()	(RCC->APB2ENR |= (1U << 14))

#define I2C1_PCLK_EN() 		(RCC->APB1ENR |= (1U << 21))
#define I2C2_PCLK_EN() 		(RCC->APB1ENR |= (1U << 22))
#define I2C3_PCLK_EN() 		(RCC->APB1ENR |= (1U << 23))

// clock disable
#define GPIOA_PCLK_DI()		(RCC->AHB1ENR &= ~(1U << 0))
#define GPIOB_PCLK_DI()		(RCC->AHB1ENR &= ~(1U << 1))
#define GPIOC_PCLK_DI()		(RCC->AHB1ENR &= ~(1U << 2))
#define GPIOD_PCLK_DI()		(RCC->AHB1ENR &= ~(1U << 3))
#define GPIOE_PCLK_DI()		(RCC->AHB1ENR &= ~(1U << 4))
#define GPIOF_PCLK_DI()		(RCC->AHB1ENR &= ~(1U << 5))
#define GPIOG_PCLK_DI()		(RCC->AHB1ENR &= ~(1U << 6))
#define GPIOH_PCLK_DI()		(RCC->AHB1ENR &= ~(1U << 7))
#define GPIOI_PCLK_DI()		(RCC->AHB1ENR &= ~(1U << 8))

#define I2C1_PCLK_DI() 		(RCC->APB1ENR &= ~(1U << 21))
#define I2C2_PCLK_DI() 		(RCC->APB1ENR &= ~(1U << 22))
#define I2C3_PCLK_DI() 		(RCC->APB1ENR &= ~(1U << 23))

#define SYSCFG_PCLK_DI()	(RCC->APB2ENR &= ~(1U << 14))

#define GPIOA_REG_RESET()               do{ (RCC->AHB1RSTR |= (1U << 0)); (RCC->AHB1RSTR &= ~(1U << 0)); }while(0)
#define GPIOB_REG_RESET()               do{ (RCC->AHB1RSTR |= (1U << 1)); (RCC->AHB1RSTR &= ~(1U << 1)); }while(0)
#define GPIOC_REG_RESET()               do{ (RCC->AHB1RSTR |= (1U << 2)); (RCC->AHB1RSTR &= ~(1U << 2)); }while(0)
#define GPIOD_REG_RESET()               do{ (RCC->AHB1RSTR |= (1U << 3)); (RCC->AHB1RSTR &= ~(1U << 3)); }while(0)
#define GPIOE_REG_RESET()               do{ (RCC->AHB1RSTR |= (1U << 4)); (RCC->AHB1RSTR &= ~(1U << 4)); }while(0)
#define GPIOF_REG_RESET()               do{ (RCC->AHB1RSTR |= (1U << 5)); (RCC->AHB1RSTR &= ~(1U << 5)); }while(0)
#define GPIOG_REG_RESET()               do{ (RCC->AHB1RSTR |= (1U << 6)); (RCC->AHB1RSTR &= ~(1U << 6)); }while(0)
#define GPIOH_REG_RESET()               do{ (RCC->AHB1RSTR |= (1U << 7)); (RCC->AHB1RSTR &= ~(1U << 7)); }while(0)
#define GPIOI_REG_RESET()               do{ (RCC->AHB1RSTR |= (1U << 8)); (RCC->AHB1RSTR &= ~(1U << 8)); }while(0)

#define	GPIO_BASEADDR_TO_CODE(x) 	((x==GPIOA)?0:\
							  	  	(x==GPIOB)?1:\
							  	  	(x==GPIOC)?2:\
							        (x==GPIOD)?3:\
							        (x==GPIOE)?4:\
							        (x==GPIOF)?5:\
							        (x==GPIOG)?6:\
							        (x==GPIOH)?7:\
							        (x==GPIOI)?8:0)

// IRQ Macros
#define IRQ_NO_EXTI0	6
#define IRQ_NO_EXTI1	7
#define IRQ_NO_EXTI2	8
#define IRQ_NO_EXTI3	9
#define IRQ_NO_EXTI4	10
#define IRQ_NO_EXTI9_5	23
#define IRQ_NO_EXTI15_10 40

#define IRQ_NO_I2C1_EV	31
#define IRQ_NO_I2C1_ER	32
#define IRQ_NO_I2C2_EV	33
#define IRQ_NO_I2C2_ER	34
#define IRQ_NO_I2C3_EV	72
#define IRQ_NO_I2C3_ER	73

#define ENABLE  1
#define DISABLE 0
#define SET     ENABLE
#define RESET   DISABLE
#define GPIO_PIN_SET	SET
#define GPIO_PIN_RESET	RESET
#define FLAG_SET		SET
#define FLAG_RESET		RESET

// I2C Register Map

// I2C_CR1

#define I2C_CR1_PE						0
#define I2C_CR1_NOSTRETCH  				7
#define I2C_CR1_START 					8
#define I2C_CR1_STOP  				 	9
#define I2C_CR1_ACK 				 	10
#define I2C_CR1_SWRST  				 	15

// I2C_CR2

#define I2C_CR2_FREQ				 	0
#define I2C_CR2_ITERREN				 	8
#define I2C_CR2_ITEVTEN				 	9
#define I2C_CR2_ITBUFEN 			    10

// I2C_OAR1

#define I2C_OAR1_ADD0    				 0
#define I2C_OAR1_ADD71 				 	 1
#define I2C_OAR1_ADD98  			 	 8
#define I2C_OAR1_ADDMODE   			 	15

// I2C_SR1

#define I2C_SR1_SB 					 	0
#define I2C_SR1_ADDR 				 	1
#define I2C_SR1_BTF 					2
#define I2C_SR1_ADD10 					3
#define I2C_SR1_STOPF 					4
#define I2C_SR1_RXNE 					6
#define I2C_SR1_TXE 					7
#define I2C_SR1_BERR 					8
#define I2C_SR1_ARLO 					9
#define I2C_SR1_AF 					 	10
#define I2C_SR1_OVR 					11
#define I2C_SR1_TIMEOUT 				14

// I2C_SR2

#define I2C_SR2_MSL						0
#define I2C_SR2_BUSY 					1
#define I2C_SR2_TRA 					2
#define I2C_SR2_GENCALL 				4
#define I2C_SR2_DUALF 					7

// I2C_CCR

#define I2C_CCR_CCR 					 0
#define I2C_CCR_DUTY 					14
#define I2C_CCR_FS  				 	15


#include "stm32f407xx_gpio_driver.h"
#include "stm32f407xx_i2c_driver.h"
#include "stm32f407xx_rcc_driver.h"

#endif /* INC_STM32F407XX_H_ */
