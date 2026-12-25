/*
 * stm32f407xx_gpio_driver.c
 *
 *  Created on: Dec 22, 2026
 *      Author: amal1
 */

#include "stm32f407xx_gpio_driver.h"


void GPIO_PeriClockControl(GPIO_RegDef_t *pGPIOx, uint8_t EnorDi){
	if(EnorDi == ENABLE){
		if(pGPIOx == GPIOA)GPIOA_PCLK_EN();
		else if(pGPIOx == GPIOB)GPIOB_PCLK_EN();
		else if(pGPIOx == GPIOC)GPIOC_PCLK_EN();
		else if(pGPIOx == GPIOD)GPIOD_PCLK_EN();
		else if(pGPIOx == GPIOE)GPIOE_PCLK_EN();
		else if(pGPIOx == GPIOF)GPIOF_PCLK_EN();
		else if(pGPIOx == GPIOG)GPIOG_PCLK_EN();
		else if(pGPIOx == GPIOH)GPIOH_PCLK_EN();
		else if(pGPIOx == GPIOI)GPIOI_PCLK_EN();
	}
	else{
		if(pGPIOx == GPIOA)GPIOA_PCLK_DI();
		else if(pGPIOx == GPIOB)GPIOB_PCLK_DI();
		else if(pGPIOx == GPIOC)GPIOC_PCLK_DI();
		else if(pGPIOx == GPIOD)GPIOD_PCLK_DI();
		else if(pGPIOx == GPIOE)GPIOE_PCLK_DI();
		else if(pGPIOx == GPIOF)GPIOF_PCLK_DI();
		else if(pGPIOx == GPIOG)GPIOG_PCLK_DI();
		else if(pGPIOx == GPIOH)GPIOH_PCLK_DI();
		else if(pGPIOx == GPIOI)GPIOI_PCLK_DI();
	}
}


void GPIO_Init(GPIO_Handle_t *pGPIOHandle){

	// enable the clock
	GPIO_PeriClockControl(pGPIOHandle->pGPIOx,ENABLE);

	uint32_t tempreg = 0;

	// mode
	if(pGPIOHandle->GPIO_PinConfig.GPIO_PinMode <= GPIO_MODE_ANALOG){
		tempreg = (pGPIOHandle->GPIO_PinConfig.GPIO_PinMode << (2 * pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber));
		pGPIOHandle->pGPIOx->MODER &= ~(3 << (2 * pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber));
		pGPIOHandle->pGPIOx->MODER |= tempreg;
	}
	else{
		// interrupt mode
		if(pGPIOHandle->GPIO_PinConfig.GPIO_PinMode == GPIO_MODE_IT_FT){
			EXTI->FTSR |= (1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
			// disable the corresponding RTSR
			EXTI->RTSR &= ~(1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
		}
		else if(pGPIOHandle->GPIO_PinConfig.GPIO_PinMode == GPIO_MODE_IT_RT){
			EXTI->RTSR |= (1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
			EXTI->FTSR &= ~(1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
		}
		else{
			EXTI->FTSR |= (1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
			EXTI->RTSR |= (1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
		}

		// enable the SYSCFG clock
		SYSCFG_PCLK_EN();
		uint8_t pos = pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber % 4;
		uint8_t x = pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber /4;
		uint8_t port_code = GPIO_BASEADDR_TO_CODE(pGPIOHandle->pGPIOx);
		SYSCFG->EXTICR[x] &= ~(0xF << (4*pos));
		SYSCFG->EXTICR[x] |= (port_code << (4*pos));

		// enable the interrupt
		EXTI->IMR |= (1 << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
	}

	// output type
	tempreg = (pGPIOHandle->GPIO_PinConfig.GPIO_PinOPType << pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber);
	pGPIOHandle->pGPIOx->OTYPER &= ~(1 << (pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber));
	pGPIOHandle->pGPIOx->OTYPER |= tempreg;

	// pin speed
	tempreg = (pGPIOHandle->GPIO_PinConfig.GPIO_PinSpeed << (2 * pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber));
	pGPIOHandle->pGPIOx->OSPEEDR &= ~(3 << (2 * pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber));
	pGPIOHandle->pGPIOx->OSPEEDR |= tempreg;

	// pull up pull down
	tempreg = (pGPIOHandle->GPIO_PinConfig.GPIO_PinPuPdControl << (2 * pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber));
	pGPIOHandle->pGPIOx->PUPDR &= ~(3 << (2 * pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber));
	pGPIOHandle->pGPIOx->PUPDR |= tempreg;

	if(pGPIOHandle->GPIO_PinConfig.GPIO_PinMode == GPIO_MODE_ALTFN){
		// configure the value into AFR
		uint8_t x= pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber / 8;
		uint8_t pos = pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber % 8;
		pGPIOHandle->pGPIOx->AFR[x] &= ~(0xF << pos*4);
		pGPIOHandle->pGPIOx->AFR[x] |= (pGPIOHandle->GPIO_PinConfig.GPIO_PinAltFunMode << 4*pos);
	}

}


void GPIO_DeInit(GPIO_RegDef_t *pGPIOx){
	if(pGPIOx == GPIOA)GPIOA_REG_RESET();
	else if(pGPIOx == GPIOB)GPIOB_REG_RESET();
	else if(pGPIOx == GPIOC)GPIOC_REG_RESET();
	else if(pGPIOx == GPIOD)GPIOD_REG_RESET();
	else if(pGPIOx == GPIOE)GPIOE_REG_RESET();
	else if(pGPIOx == GPIOF)GPIOF_REG_RESET();
	else if(pGPIOx == GPIOG)GPIOG_REG_RESET();
	else if(pGPIOx == GPIOH)GPIOH_REG_RESET();
	else if(pGPIOx == GPIOI)GPIOI_REG_RESET();

}


uint8_t GPIO_ReadFromInputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber){
	return ((pGPIOx->IDR >> PinNumber)&0x1u);

}

uint32_t GPIO_ReadFromInputPort(GPIO_RegDef_t *pGPIOx){
	return (pGPIOx->IDR);
}

void GPIO_WriteToOutputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber, uint8_t value){
	if(value == GPIO_PIN_SET){
		pGPIOx->ODR |= (1 << PinNumber);
	}
	else{
		pGPIOx->ODR &= ~( 1<< PinNumber);
	}
}

void GPIO_WriteToOutputPort(GPIO_RegDef_t *pGPIOx, uint16_t value){
	pGPIOx->ODR = value;
}

void GPIO_ToggleOutputPin(GPIO_RegDef_t *pGPIOx, uint8_t PinNumber){
	pGPIOx->ODR ^= (1 << PinNumber);
}


void GPIO_IRQInterruptConfig(uint8_t IRQNumber, uint8_t EnorDi){
	if(EnorDi == ENABLE){
		if(IRQNumber < 32){
			*NVIC_ISER0 |= (1 << IRQNumber);
		}
		else if(IRQNumber>=32 && IRQNumber<64){
			*NVIC_ISER1 |= (1 << IRQNumber%32);
		}
	}
	else{
		if(IRQNumber < 32){
			*NVIC_ICER0 |= (1 << IRQNumber);
		}
		else if(IRQNumber>=32 && IRQNumber<64){
			*NVIC_ICER1 |= (1 << IRQNumber%32);
		}
	}
}

void GPIO_IRQPriorityConfig(uint8_t IRQNumber,uint32_t IRQPriority){
	uint8_t x = IRQNumber/4;
	uint8_t pos = IRQNumber%4;

	uint8_t shift_amount = (8*pos) + 4;
	*(NVIC_IPR_BASE_ADDR+x) &= ~(0xFU << shift_amount );
	*(NVIC_IPR_BASE_ADDR+x) |= ((IRQPriority&0xFU) << shift_amount);

}

void GPIO_IRQHandling(uint8_t PinNumber){
	if(EXTI->PR & (1U<<PinNumber)){
		EXTI->PR = (1U<<PinNumber);
	}
}
