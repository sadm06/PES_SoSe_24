/**
 *******************************************************************************
 * @file   potis.c
 * @author: abkc67 & sadm06
 * @version: V1.0
 * @date: 09.05.2024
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

#include <potis/potis.h>
#include "stm32f4xx.h"

static ADC_HandleTypeDef ADC1_handle_structure;
static ADC_HandleTypeDef ADC2_handle_structure;


void potis_init(void){
	__HAL_RCC_GPIOA_CLK_ENABLE();
	__HAL_RCC_ADC1_CLK_ENABLE();
	__HAL_RCC_ADC2_CLK_ENABLE();

	GPIO_InitTypeDef gpio_init_potis;

	gpio_init_potis.Pin = POTI_PIN_1 | POTI_PIN_2;
	gpio_init_potis.Mode = GPIO_MODE_ANALOG;
	gpio_init_potis.Pull = GPIO_NOPULL;

	HAL_GPIO_Init(POTIS_PORT, &gpio_init_potis);

	ADC1_handle_structure.Instance = ADC1;

	ADC1_handle_structure.Init.ClockPrescaler = ADC_CLOCK_SYNC_PCLK_DIV4;
	ADC1_handle_structure.Init.Resolution = ADC_RESOLUTION_12B;
	ADC1_handle_structure.Init.DataAlign = ADC_DATAALIGN_RIGHT;
	ADC1_handle_structure.Init.ScanConvMode = DISABLE;
	ADC1_handle_structure.Init.EOCSelection = ADC_EOC_SINGLE_CONV;
	ADC1_handle_structure.Init.ContinuousConvMode = DISABLE;
	ADC1_handle_structure.Init.NbrOfConversion = 1;
	ADC1_handle_structure.Init.ExternalTrigConv = ADC_SOFTWARE_START;

	HAL_ADC_Init(&ADC1_handle_structure);

	ADC_ChannelConfTypeDef ADC1_channel_structure;

	ADC1_channel_structure.Channel = ADC_CHANNEL_PIN_6;
	ADC1_channel_structure.Rank = 1;
	ADC1_channel_structure.SamplingTime = ADC_SAMPLETIME_84CYCLES;

	HAL_ADC_ConfigChannel(&ADC1_handle_structure, &ADC1_channel_structure);

	ADC2_handle_structure.Instance = ADC2;

	ADC2_handle_structure.Init.ClockPrescaler = ADC_CLOCK_SYNC_PCLK_DIV4;
	ADC2_handle_structure.Init.Resolution = ADC_RESOLUTION_12B;
	ADC2_handle_structure.Init.DataAlign = ADC_DATAALIGN_RIGHT;
	ADC2_handle_structure.Init.ScanConvMode = DISABLE;
	ADC2_handle_structure.Init.EOCSelection = ADC_EOC_SINGLE_CONV;
	ADC2_handle_structure.Init.ContinuousConvMode = DISABLE;
	ADC2_handle_structure.Init.NbrOfConversion = 1;
	ADC2_handle_structure.Init.ExternalTrigConv = ADC_SOFTWARE_START;

	HAL_ADC_Init(&ADC2_handle_structure);

	ADC_ChannelConfTypeDef ADC2_channel_structure;

	ADC2_channel_structure.Channel = ADC_CHANNEL_PIN_7;
	ADC2_channel_structure.Rank = 1;
	ADC2_channel_structure.SamplingTime = ADC_SAMPLETIME_84CYCLES;

	HAL_ADC_ConfigChannel(&ADC2_handle_structure, &ADC2_channel_structure);

}

uint32_t potis_get_value(uint8_t poti_num){

	ADC_HandleTypeDef hadc;

	switch(poti_num) {
	case 1:
		hadc = ADC1_handle_structure;
		break;
	case 2:
		hadc = ADC2_handle_structure;
		break;
	default:
		return ERROR;
	}

	HAL_ADC_Start(&hadc);
	HAL_StatusTypeDef ret = HAL_ADC_PollForConversion(&hadc, 1000);
	if(ret != HAL_TIMEOUT){
		uint32_t ADC_val = HAL_ADC_GetValue(&hadc);
		HAL_ADC_Stop(&hadc);
		return ADC_val;
	} else {
		return ERROR;
	}

}

