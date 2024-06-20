/*
 * fan.c
 *
 *  Created on: Jun 20, 2024
 *      Author: duman
 */

#include <fan/fan.h>
#include "stm32f4xx.h"

volatile uint16_t counter_tacho = 0;
volatile int fan_tacho_firsIT = 0;
volatile uint16_t fan_rpm = 0;

void fan_pwm_port_init(void){
	__HAL_RCC_GPIOE_CLK_ENABLE();

	GPIO_InitTypeDef gpio_init_E;

	gpio_init_E.Pin = FAN_PWM_PIN;
	gpio_init_E.Mode = GPIO_MODE_AF_OD;
	gpio_init_E.Alternate = GPIO_AF3_TIM9;
	gpio_init_E.Pull = GPIO_NOPULL;
	gpio_init_E.Speed = GPIO_SPEED_MEDIUM;

	HAL_GPIO_Init(FAN_PWM_TACHO_PORT, &gpio_init_E);
}

void fan_tacho_port_init(void){
	__HAL_RCC_GPIOE_CLK_ENABLE();

	GPIO_InitTypeDef gpio_init_E;

	gpio_init_E.Pin = FAN_TACHO_PIN;
	gpio_init_E.Mode = GPIO_MODE_IT_FALLING;
	gpio_init_E.Pull = GPIO_PULLUP;
	gpio_init_E.Speed = GPIO_SPEED_MEDIUM;

	HAL_GPIO_Init(FAN_PWM_TACHO_PORT, &gpio_init_E);
}

void fan_tacho_EXTI_init(void) {
	HAL_NVIC_SetPriority(EXTI9_5_IRQn, 1, 0);
	HAL_NVIC_EnableIRQ(EXTI9_5_IRQn);
}

void fan_calculate_rpm(uint16_t value){
	double t = value/PERIOD;
	double rpm = 60/(2*t);
	fan_rpm = (uint16_t)rpm;
}
