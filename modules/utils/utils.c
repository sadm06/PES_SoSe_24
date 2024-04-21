/**
 * @file   utils.h
 * @author: abkc67 & sadm06
 * @version: 1.0
 * @date: 21.04.2024
 *
 * This module is for general functions for different tasks.
 */

#include <utils/utils.h>
#include "stm32f4xx.h"

void utils_delay_ms(uint32_t t) {
	HAL_Init();
	HAL_Delay(t);
}

void utils_gpio_port_write(GPIO_TypeDef* GPIOx, uint16_t pattern){
	GPIOx->ODR = pattern;
}

uint32_t utils_gpio_port_read(GPIO_TypeDef* GPIOx){
	uint16_t pattern;
	pattern = GPIOx->IDR;
	return pattern;
}

