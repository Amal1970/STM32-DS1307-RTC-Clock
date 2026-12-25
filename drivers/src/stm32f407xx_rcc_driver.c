/*
 * stm32f407xx_rcc_driver.c
 *
 *  Created on: Dec 23, 2026
 *      Author: amal1
 */


#include "stm32f407xx_rcc_driver.h"

uint16_t AHB_Prescaler[8] = {2,4,8,16,64,128,256,512};
uint8_t APB1_Prescaler[4] = {2, 4, 8, 16};

uint32_t RCC_GetPCLK1Value(void){
	// we need the APB1 value

	// first check for the CLOCK source
	uint8_t temp, apb1p = 1,ahbp = 1,clk_src;
	uint32_t PCLK1Value, SystemClockFreq;

	clk_src = (RCC->CFGR >> 2)&0x3;

	if(clk_src == 0){
		SystemClockFreq = 16000000;
	}
	else if(clk_src == 1){
		SystemClockFreq = 8000000;
	}

	// lets not consider the PLL right now

	// we got the system clock frequency now
	temp = ((RCC->CFGR >>4) & 0xFU);
	if(temp>=8){
		ahbp = AHB_Prescaler[temp - 8];
	}

	temp = ((RCC->CFGR >> 10) & 0x7U);
	if(temp >= 4){
		apb1p = APB1_Prescaler[temp - 4];
	}

	PCLK1Value = (SystemClockFreq/ahbp)/apb1p;

	return PCLK1Value;

}

uint32_t RCC_GetPCLK2Value(void){
	// we need the APB1 value

	// first check for the CLOCK source
	uint8_t temp, apb2p = 1,ahbp = 1,clk_src;
	uint32_t PCLK2Value, SystemClockFreq;

	clk_src = (RCC->CFGR >> 2)&0x3;

	if(clk_src == 0){
		SystemClockFreq = 16000000;
	}
	else if(clk_src == 1){
		SystemClockFreq = 8000000;
	}

	// lets not consider the PLL right now

	// we got the system clock frequency now
	temp = ((RCC->CFGR >>4) & 0xFU);
	if(temp>=8){
		ahbp = AHB_Prescaler[temp - 8];
	}

	temp = ((RCC->CFGR >> 13) & 0x7U);
	if(temp >= 4){
		apb2p = APB1_Prescaler[temp - 4];
	}

	PCLK2Value = (SystemClockFreq/ahbp)/apb2p;

	return PCLK2Value;

}
