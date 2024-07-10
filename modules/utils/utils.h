/**
 *******************************************************************************
 * @file   utils.h
 * @author: abkc67 & sadm06
 * @version: V1.0
 * @date: 21.04.2024
 * @brief This module is for general functions for different tasks.
 *******************************************************************************
 */

#ifndef UTILS_UTILS_H_
#define UTILS_UTILS_H_

#include "stm32f4xx.h"
#include <stdint.h>

/* Function prototypes */
void utils_delay_ms(uint32_t t);
void utils_delay_us(uint32_t us);
void DWT_Init(void);
void utils_gpio_port_write(GPIO_TypeDef* GPIOx, uint16_t pattern);
uint16_t utils_gpio_port_read(GPIO_TypeDef* GPIOx);

#endif /* UTILS_UTILS_H_ */
