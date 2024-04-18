/**
 * @file   esd.c
 * @author: abkc67 & sadm06
 * @version: 1.0
 * @date: 18.04.2024
 *
 * This module is for controlling 8-Segment display.
 */

#include <esd/esd.h>
#include "stm32f4xx.h"

void esd_init(void){
	/* Initialization of controller-pins */

	GPIO_InitTypeDef gpio_init_D;
	GPIO_InitTypeDef gpio_init_E;

	/* Ports configuration*/
	gpio_init_E.Pin = GPIO_PIN_7 | GPIO_PIN_11 | GPIO_PIN_12;
	gpio_init_E.Mode = GPIO_MODE_OUTPUT_PP;
	gpio_init_E.Pull = GPIO_NOPULL;
	gpio_init_E.Speed = GPIO_SPEED_MEDIUM;

	gpio_init_D.Pin = GPIO_PIN_0 | GPIO_PIN_1 | GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_7 | GPIO_PIN_11 | GPIO_PIN_12 | GPIO_PIN_14 | GPIO_PIN_15;
	gpio_init_D.Mode = GPIO_MODE_OUTPUT_PP;
	gpio_init_D.Pull = GPIO_NOPULL;
	gpio_init_D.Speed = GPIO_SPEED_MEDIUM;
}


