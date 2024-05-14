/**
 *******************************************************************************
 * @file   esd.c
 * @author: abkc67 & sadm06
 * @version: V1.0
 * @date: 18.04.2024
 * @brief This module is for controlling 8-Segment display.
 * @verbatim
  ==============================================================================
                    ##### resources used #####
	GPIO: Port D and PINs 0-1-4-5-6-7-11-12-14-15
		  Port E and PINs 7-11-12
  ==============================================================================
                     ##### Usage: #####
    (#) Call 'esd_init()' function to initialize the module.
    (#) Call 'esd_show_digit(esd_digit_t digit, esd_position_t pos)' function to write given digit on given segment of display.
    (#) digit and position - enumaretes defined in esd.h
  ==============================================================================
  @endverbatim
 *******************************************************************************
 */

#include <esd/esd.h>
#include "stm32f4xx.h"


/**
 * @brief Initializes the 8-Segment Display
 * @param None
 * @rvalue None
 */
void esd_init(void){

	/* Activation of CLK for Port-D and Port-E */
	__HAL_RCC_GPIOD_CLK_ENABLE();
	__HAL_RCC_GPIOE_CLK_ENABLE();


	/* Creating the configuration structure */
	GPIO_InitTypeDef gpio_init_D;
	GPIO_InitTypeDef gpio_init_E;

	/* Configuration of Pins of Port-E (7,11,12) and Port-D (0,1,4,5,6,7,11,12,14,15) to control the 8-Segment Display */
	gpio_init_E.Pin = GPIO_PIN_7 | GPIO_PIN_11 | GPIO_PIN_12;
	gpio_init_E.Mode = GPIO_MODE_OUTPUT_PP;
	gpio_init_E.Pull = GPIO_NOPULL;
	gpio_init_E.Speed = GPIO_SPEED_MEDIUM;

	gpio_init_D.Pin = GPIO_PIN_0 | GPIO_PIN_1 | GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_7 | GPIO_PIN_11 | GPIO_PIN_12 | GPIO_PIN_14 | GPIO_PIN_15;
	gpio_init_D.Mode = GPIO_MODE_OUTPUT_PP;
	gpio_init_D.Pull = GPIO_NOPULL;
	gpio_init_D.Speed = GPIO_SPEED_MEDIUM;


	/* Initialization of Port-D, Port-E */
	HAL_GPIO_Init(GPIOD, &gpio_init_D);
	HAL_GPIO_Init(GPIOE, &gpio_init_E);
}

/**
 * Shows a given digit at a given position.
 * @param	digit	The digit to show
 * @param 	pos		The position on display
 * @rvalue None
 */
void esd_show_digit(esd_digit_t digit, esd_position_t pos){

	if(pos==ESD_POSITION_1){
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_14, GPIO_PIN_SET);
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_0 | GPIO_PIN_1 |GPIO_PIN_15, GPIO_PIN_RESET);
	} else if(pos==ESD_POSITION_2){
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_15, GPIO_PIN_SET);
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_0 | GPIO_PIN_1 |GPIO_PIN_14, GPIO_PIN_RESET);
	} else if(pos==ESD_POSITION_3){
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_0, GPIO_PIN_SET);
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_1 | GPIO_PIN_14 |GPIO_PIN_15, GPIO_PIN_RESET);
	} else if(pos==ESD_POSITION_4){
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_1, GPIO_PIN_SET);
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_0 | GPIO_PIN_14 |GPIO_PIN_15, GPIO_PIN_RESET);
	} else if(pos==ESD_POSITION_ALL){
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_0 | GPIO_PIN_1 | GPIO_PIN_14 | GPIO_PIN_15, GPIO_PIN_SET);
	}

	if(digit==ESD_DIGIT_0){
		HAL_GPIO_WritePin(GPIOE, GPIO_PIN_12, GPIO_PIN_SET);
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_7 | GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_12 | GPIO_PIN_11, GPIO_PIN_RESET);
	} else if(digit==ESD_DIGIT_1){
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_7 | GPIO_PIN_6 | GPIO_PIN_12 | GPIO_PIN_11, GPIO_PIN_SET);
		HAL_GPIO_WritePin(GPIOE, GPIO_PIN_12, GPIO_PIN_SET);
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_4 | GPIO_PIN_5, GPIO_PIN_RESET);
	} else if(digit==ESD_DIGIT_2){
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_5 | GPIO_PIN_11, GPIO_PIN_SET);
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_7 | GPIO_PIN_4 | GPIO_PIN_6 | GPIO_PIN_12, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(GPIOE, GPIO_PIN_12, GPIO_PIN_RESET);
	} else if(digit==ESD_DIGIT_3){
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_12 | GPIO_PIN_11, GPIO_PIN_SET);
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_7 | GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(GPIOE, GPIO_PIN_12, GPIO_PIN_RESET);
	} else if(digit==ESD_DIGIT_4){
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_7 | GPIO_PIN_6 | GPIO_PIN_12, GPIO_PIN_SET);
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_11, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(GPIOE, GPIO_PIN_12, GPIO_PIN_RESET);
	} else if(digit==ESD_DIGIT_5){
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_4 | GPIO_PIN_12, GPIO_PIN_SET);
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_7 | GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_11, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(GPIOE, GPIO_PIN_12, GPIO_PIN_RESET);
	} else if(digit==ESD_DIGIT_6){
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_4, GPIO_PIN_SET);
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_7 | GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_12 | GPIO_PIN_11, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(GPIOE, GPIO_PIN_12, GPIO_PIN_RESET);
	} else if(digit==ESD_DIGIT_7){
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_6 | GPIO_PIN_12 | GPIO_PIN_11, GPIO_PIN_SET);
		HAL_GPIO_WritePin(GPIOE, GPIO_PIN_12, GPIO_PIN_SET);
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_7 | GPIO_PIN_4 | GPIO_PIN_5, GPIO_PIN_RESET);
	} else if(digit==ESD_DIGIT_8){
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_7 | GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_12 | GPIO_PIN_11, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(GPIOE, GPIO_PIN_12, GPIO_PIN_RESET);
	} else if(digit==ESD_DIGIT_9){
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_12, GPIO_PIN_SET);
		HAL_GPIO_WritePin(GPIOD, GPIO_PIN_7 | GPIO_PIN_4 | GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_11, GPIO_PIN_RESET);
		HAL_GPIO_WritePin(GPIOE, GPIO_PIN_12, GPIO_PIN_RESET);
	}


}


