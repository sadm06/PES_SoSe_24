/**
 *******************************************************************************
 * @file   potis.c
 * @author: abkc67 & sadm06
 * @version: V1.0
 * @date: 09.05.2024
 * @brief This module is used to initialize the two voltage dividers (Potis) and two ADCs
 * 		  to get the Analog-Value of voltage dividers (Potis).
 ==============================================================================
                    ##### resources used #####
	GPIO: Like described in the port- and pin-map in potis.h (#define POTIS_PORT*, POTI_PIN_1* ...)
  ==============================================================================
                     ##### Usage: #####
    (#) Call 'potis_init()' function to initialize the voltage dividers (Potis) and ADCs.
    (#) Call 'potis_get_value(uint8_t poti_num)' to get the ADC_val for
    	the given voltage dividers (Potis).
    (#) It is used not in ContinuousMode, starts&stops ADC by each call.
  ==============================================================================
  @endverbatim
 *******************************************************************************
 */

#include <potis/potis.h>
#include "stm32f4xx.h"

/* definition of Handle Structure for ADCs */
static ADC_HandleTypeDef ADC1_handle_structure;
static ADC_HandleTypeDef ADC2_handle_structure;

/**
 * @brief Initializes the voltage dividers (Potis) & ADCs
 * @param None
 * @rvalue None
 */
void potis_init(void){

	__HAL_RCC_GPIOA_CLK_ENABLE();

	__HAL_RCC_ADC1_CLK_ENABLE();
	__HAL_RCC_ADC2_CLK_ENABLE();

	/* Configuration of voltage dividers (Potis) */
	GPIO_InitTypeDef gpio_init_potis;

	gpio_init_potis.Pin = POTI_PIN_1 | POTI_PIN_2;
	gpio_init_potis.Mode = GPIO_MODE_ANALOG;
	gpio_init_potis.Pull = GPIO_NOPULL;

	HAL_GPIO_Init(POTIS_PORT, &gpio_init_potis);

	/* Configuration of ADC1 */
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

	/* Configuration of ADC2 */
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

/**
 * @brief gets the ADC_value for given voltage dividers (Potis)
 * @param poti_num Number of voltage dividers (Potis) (POTI_1-POTI_2)
 * @rvalue ADC_val The ADC_value for voltage dividers (Potis)
 *
 * @note It is for non-continuousMode implemented.
 *       Starts and Stops ADC by each call.
 * @note If poti_num is given different from POTI_1 or POTI_2 returns ADC_VALUE_ERROR
 */
uint32_t potis_get_value(uint8_t poti_num){

	ADC_HandleTypeDef hadc;
	int poti_index;
	uint32_t ADC_val = 0;

	switch(poti_num) {
	case POTI_1:
		hadc = ADC1_handle_structure;
		break;
	case POTI_2:
		hadc = ADC2_handle_structure;
		break;
	default:
		return ADC_VALUE_ERROR;
	}

	HAL_ADC_Start(&hadc);
	if(HAL_ADC_PollForConversion(&hadc, 1000) != HAL_TIMEOUT){
		ADC_val = HAL_ADC_GetValue(&hadc);
	} else {
		return ADC_VALUE_ERROR;
	}
	HAL_ADC_Stop(&hadc);
	return ADC_val;
}

