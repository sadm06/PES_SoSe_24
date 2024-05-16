/**
 *******************************************************************************
 * @file   potis_dma.c
 * @author: abkc67 & sadm06
 * @version: V1.0
 * @date: 13.05.2024
 * @brief This module is used to initialize the two voltage dividers (Potis,
 *        two ADCs and DMA2 for the ADCs to get the Analog-Value of voltage dividers (Potis)
 *        by using DMA-Controllers.
 ==============================================================================
                    ##### resources used #####
	GPIO: Like described in the port- and pin-map in potis_dma.h (#define POTIS_PORT*, POTI_PIN_1* ...)
  ==============================================================================
                     ##### Usage: #####
    (#) Call 'potis_init_dma_start()' function to initialize the voltage dividers (Potis),ADCs and DMA
        and to start the Conversion with DMA-Controller.
        DMA-Controller saves only one ADC_val per voltage divider(Poti) in function given array.
    (#) Call 'potis_init_dma_start_circular()' function to initialize the voltage dividers (Potis),ADCs and DMA
        and to start the Conversion with DMA-Controller in ring buffer.
        DMA-Controller saves 100 ADC_val per voltage divider(Poti) in function given array.
    (#) Call 'potis_dma_get_value(uint8_t poti_num)' to get the ADC_val for
    	the given voltage divider (Poti) from the Array.
    (#) Call 'potis_dma_get_mean_value(uint8_t poti_num)' to get the mean of 100 ADC_val for
    	the given voltage divider (Poti) from the Array.
    (#) It is used in ContinuousMode.
  ==============================================================================
  @endverbatim
 *******************************************************************************
 */

#include <potis_dma/potis_dma.h>
#include "stm32f4xx.h"

/* definition */
#define SAMPLES_COUNT 100

/* array and buffer for ADC values */
static uint32_t ADC_val[2];
static uint32_t ADC_buffer[SAMPLES_COUNT*2];

/* definition of Handle Structure for ADCs and DMA */
static DMA_HandleTypeDef DMA_handle_structure_ADC1;
static DMA_HandleTypeDef DMA_handle_structure_ADC2;
static ADC_HandleTypeDef ADC1_handle_structure;
static ADC_HandleTypeDef ADC2_handle_structure;

/**
 * @brief Initializes the DMA2 for ADC1 and ADC2
 * @param None
 * @rvalue None
 */
static void dma2_init(void){

	__HAL_RCC_DMA2_CLK_ENABLE();

	/* Configuration of DMA for ADC1 */
	DMA_handle_structure_ADC1.Instance = DMA2_Stream0;
	DMA_handle_structure_ADC1.Init.Channel = DMA_CHANNEL_0;
	DMA_handle_structure_ADC1.Init.Direction = DMA_PERIPH_TO_MEMORY;
	DMA_handle_structure_ADC1.Init.PeriphInc = DMA_PINC_DISABLE;
	DMA_handle_structure_ADC1.Init.MemInc = DMA_MINC_ENABLE; //DMA_MINC_DISABLE;
	DMA_handle_structure_ADC1.Init.PeriphDataAlignment = DMA_PDATAALIGN_WORD;
	DMA_handle_structure_ADC1.Init.MemDataAlignment = DMA_MDATAALIGN_WORD;
	DMA_handle_structure_ADC1.Init.Mode = DMA_CIRCULAR;
	DMA_handle_structure_ADC1.Init.Priority = DMA_PRIORITY_HIGH;
	DMA_handle_structure_ADC1.Init.FIFOMode = DMA_FIFOMODE_DISABLE;

	HAL_DMA_Init(&DMA_handle_structure_ADC1);

	/* Configuration of DMA for ADC2 */
	DMA_handle_structure_ADC2.Instance = DMA2_Stream2;
	DMA_handle_structure_ADC2.Init.Channel = DMA_CHANNEL_1;
	DMA_handle_structure_ADC2.Init.Direction = DMA_PERIPH_TO_MEMORY;
	DMA_handle_structure_ADC2.Init.PeriphInc = DMA_PINC_DISABLE;
	DMA_handle_structure_ADC2.Init.MemInc = DMA_MINC_ENABLE; //DMA_MINC_DISABLE;
	DMA_handle_structure_ADC2.Init.PeriphDataAlignment = DMA_PDATAALIGN_WORD;
	DMA_handle_structure_ADC2.Init.MemDataAlignment = DMA_MDATAALIGN_WORD;
	DMA_handle_structure_ADC2.Init.Mode = DMA_CIRCULAR;
	DMA_handle_structure_ADC2.Init.Priority = DMA_PRIORITY_HIGH;
	DMA_handle_structure_ADC2.Init.FIFOMode = DMA_FIFOMODE_DISABLE;

	HAL_DMA_Init(&DMA_handle_structure_ADC2);
}

/**
 * @brief Initializes the voltage dividers (Potis) and ADC1 and ADC2
 * 		  with corresponding DMA-Handle Structure
 * @param None
 * @rvalue None
 */
static void potis_dma_init(void){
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
	ADC1_handle_structure.Init.ContinuousConvMode = ENABLE;
	ADC1_handle_structure.Init.NbrOfConversion = 1;
	ADC1_handle_structure.Init.ExternalTrigConv = ADC_SOFTWARE_START;

	ADC1_handle_structure.DMA_Handle = &DMA_handle_structure_ADC1;
	ADC1_handle_structure.Init.DMAContinuousRequests = ENABLE;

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
	ADC2_handle_structure.Init.ContinuousConvMode = ENABLE;
	ADC2_handle_structure.Init.NbrOfConversion = 1;
	ADC2_handle_structure.Init.ExternalTrigConv = ADC_SOFTWARE_START;

	ADC2_handle_structure.DMA_Handle = &DMA_handle_structure_ADC2;
	ADC2_handle_structure.Init.DMAContinuousRequests = ENABLE;

	HAL_ADC_Init(&ADC2_handle_structure);

	ADC_ChannelConfTypeDef ADC2_channel_structure;

	ADC2_channel_structure.Channel = ADC_CHANNEL_PIN_7;
	ADC2_channel_structure.Rank = 1;
	ADC2_channel_structure.SamplingTime = ADC_SAMPLETIME_84CYCLES;

	HAL_ADC_ConfigChannel(&ADC2_handle_structure, &ADC2_channel_structure);

}

/**
 * @brief Initializes DMA, the voltage dividers (Potis) and ADC1 and ADC2
 * 		  with corresponding DMA-Handle Structure and starts the ADCs with given
 * 		  Memory.
 * @param None
 * @rvalue HAL_OK or HAL_ERROR
 */
HAL_StatusTypeDef potis_dma_init_start(){

	HAL_StatusTypeDef HAL_Status_ADC1;
	HAL_StatusTypeDef HAL_Status_ADC2;
	dma2_init();
	potis_dma_init();
	HAL_Status_ADC1 = HAL_ADC_Start_DMA(&ADC1_handle_structure, &ADC_val[0], 1);
	HAL_Status_ADC2 = HAL_ADC_Start_DMA(&ADC2_handle_structure, &ADC_val[1], 1);
	if(HAL_Status_ADC1 != HAL_OK || HAL_Status_ADC2 != HAL_OK){
		return HAL_ERROR;
	} else {
		return HAL_OK;
	}
}

/**
 * @brief Gets the ADC_val for corresponding the voltage divider (Poti)
 * @param poti_num Number of voltage dividers (Potis) (POTI_1-POTI_2)
 * @rvalue ADC_val Value of ADC for given voltage divider (Poti)
 * @note if poti_num is given different from POTI_1 or POTI_2 returns ADC_VALUE_ERROR
 */
uint32_t potis_dma_get_value(uint8_t poti_num){
	switch(poti_num) {
	case POTI_1:
		return ADC_val[0];
	case POTI_2:
		return ADC_val[1];
	default:
		return ADC_VALUE_ERROR;
	}
}

/**
 * @brief Initializes DMA, the voltage dividers (Potis) and ADC1 and ADC2
 * 		  with corresponding DMA-Handle Structure and starts the ADCs with given
 * 		  Memory with Ring Buffer.
 * @param None
 * @rvalue HAL_OK or HAL_ERROR
 */
HAL_StatusTypeDef potis_dma_init_start_circular(){

	HAL_StatusTypeDef HAL_Status_ADC1;
	HAL_StatusTypeDef HAL_Status_ADC2;
	dma2_init();
	potis_dma_init();
	HAL_Status_ADC1 = HAL_ADC_Start_DMA(&ADC1_handle_structure, &ADC_buffer[0], SAMPLES_COUNT);
	HAL_Status_ADC2 = HAL_ADC_Start_DMA(&ADC2_handle_structure, &ADC_buffer[SAMPLES_COUNT], SAMPLES_COUNT);
	if(HAL_Status_ADC1 != HAL_OK || HAL_Status_ADC2 != HAL_OK){
		return HAL_ERROR;
	} else {
		return HAL_OK;
	}
}

/**
 * @brief Gets mean of the 100 ADC_val for corresponding the voltage divider (Poti)
 * @param poti_num Number of voltage dividers (Potis) (POTI_1-POTI_2)
 * @rvalue ADC_val Value of ADC for given voltage divider (Poti)
 * @note if poti_num is given different from POTI_1 or POTI_2 returns ADC_VALUE_ERROR
 */
uint32_t potis_dma_get_mean_value(uint8_t poti_num){
	if(poti_num != POTI_1 || POTI_2) return ADC_VALUE_ERROR;

	uint32_t sum = 0;
	int start_index = (poti_num == POTI_1) ? 0 : 100;
    for (int i = start_index; i < start_index + SAMPLES_COUNT; i++) {
        sum += ADC_buffer[i];
    }
    return sum / SAMPLES_COUNT;

}

