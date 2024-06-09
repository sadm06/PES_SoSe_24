/**
 *******************************************************************************
 * @file   dot.c
 * @author: abkc67 & sadm06
 * @version: V1.0
 * @date: 29.05.2024
 * @brief This module is used to initialize dot segment of 8-Segment Display.
 ==============================================================================
                    ##### resources used #####
	GPIO: Like described in the port- and pin-map in dot.h (#define ESD_PORT_POSITION*, ESD_PIN_POSITION_1* ...)
  ==============================================================================
                     ##### Usage: #####
    (#) Call 'init_dot' function to initialize the dot segment on first position of 8-Segment Display.
  ==============================================================================
  @endverbatim
 *******************************************************************************
 */
#include <dot/dot.h>
#include "stm32f4xx.h"

/**
 * @brief Initializes dot segment on first position of the 8-Segment Display
 * @param None
 * @rvalue None
 * @Note   Because the pin number of the dot segment and the f-segment are the same,
 * 		   and the D-segment is also configured, in order to prevent the f-segment from being lit,
 * 		   the position 1 pin and the f-segment pin (GPIO_PIN_11) is set to high.
 */
void init_dot(void){

	__HAL_RCC_GPIOD_CLK_ENABLE();
	__HAL_RCC_GPIOE_CLK_ENABLE();


	GPIO_InitTypeDef gpio_init_D;
	GPIO_InitTypeDef gpio_init_E;

	/* Configuration of 1. Position on ESD */
	gpio_init_D.Pin = ESD_PIN_POSITION_1 | ESD_PIN_DOT_SEGMENT;
	gpio_init_D.Mode = GPIO_MODE_OUTPUT_PP;
	gpio_init_D.Pull = GPIO_NOPULL;
	gpio_init_D.Speed = GPIO_SPEED_MEDIUM;

	/* Configuration of dot Segment  */
	gpio_init_E.Pin = ESD_PIN_DOT_SEGMENT;
	gpio_init_E.Mode = GPIO_MODE_AF_PP;
	gpio_init_E.Alternate = GPIO_AF1_TIM1;
	gpio_init_E.Pull = GPIO_NOPULL;
	gpio_init_E.Speed = GPIO_SPEED_MEDIUM;

	HAL_GPIO_Init(ESD_PORT_POSITION, &gpio_init_D);
	HAL_GPIO_Init(ESD_PORT_DOT_SEGMENT, &gpio_init_E);

	HAL_GPIO_WritePin(ESD_PORT_POSITION, ESD_PIN_POSITION_1 | ESD_PIN_DOT_SEGMENT, GPIO_PIN_SET);
}
