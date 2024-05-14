/**
 *******************************************************************************
 * @file   joystick.c
 * @author: abkc67 & sadm06
 * @version: V1.0
 * @date: 22.04.2024
 * @brief This module is used to control the joystick on the Waveshare board.
 ==============================================================================
                    ##### resources used #####
	GPIO: Like described in the port- and pin-map in joystik.h (#define JOYSTICK_PORT_*, JOYSTICK_PIN_*)
  ==============================================================================
                     ##### Usage: #####
    (#) Call 'joystick_init()' function to initialize the module.
    (#) Call 'joystick_read()' to read input from joystick.
    (#) Detect active bits by bitwise-compare result to JOYSTICK_PIN_UP, _LEFT, ...-Defines.
  ==============================================================================
  @endverbatim
 *******************************************************************************
 */


#include <joystick/joystick.h>
#include "stm32f4xx.h"

/**
 * @brief Initializes the joystick
 * @param None
 * @rvalue None
 */
void joystick_init(void){
	/* configuration of clock for GPIO-g*/
	__HAL_RCC_GPIOG_CLK_ENABLE();

	/* configuration of gpio-pins for joystick*/
	GPIO_InitTypeDef gpio_init_joystick;

	/* because the joystick-buttons are low-active, it should be pull-up-resistor activated */
	gpio_init_joystick.Pin = JOYSTICK_PIN_ALL;
	gpio_init_joystick.Mode = GPIO_MODE_INPUT;
	gpio_init_joystick.Pull = GPIO_PULLUP;

	HAL_GPIO_Init(GPIOG, &gpio_init_joystick);
}

/**
 * @brief reads the pins of joystick
 * @param None
 * @rvalue pins that are set by pressing
 *
 * @note because the joystick-buttons are low-active, it should be returned the inverted value
 */
uint16_t joystick_read(void){
	return JOYSTICK_PIN_ALL & (~JOYSTICK_PORT->IDR);
}
