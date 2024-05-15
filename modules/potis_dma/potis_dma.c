/**
 *******************************************************************************
 * @file   potis.c
 * @author: abkc67 & sadm06
 * @version: V1.0
 * @date: 13.05.2024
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

#include <potis_dma/potis_dma.h>
#include "stm32f4xx.h"

#define SAMPLES_COUNT 100

static uint32_t ADC_val[2];
static uint32_t ADC_buffer[SAMPLES_COUNT*2];
static DMA_HandleTypeDef DMA_handle_structure_ADC1;
static DMA_HandleTypeDef DMA_handle_structure_ADC2;
static ADC_HandleTypeDef ADC1_handle_structure;
static ADC_HandleTypeDef ADC2_handle_structure;


static void dma2_init(void){

	__HAL_RCC_DMA2_CLK_ENABLE();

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

static void potis_dma_init(void){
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

uint32_t potis_dma_get_value(uint8_t poti_num){
	switch(poti_num) {
	case 1:
		return ADC_val[0];
	case 2:
		return ADC_val[1];
	}
}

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


uint32_t potis_dma_get_mean_value(uint8_t poti_num){
	uint32_t sum = 0;
	int start_index = (poti_num == 1) ? 0 : 100;
    for (int i = start_index; i < start_index + SAMPLES_COUNT; i++) {
        sum += ADC_buffer[i];
    }
    return sum / SAMPLES_COUNT;

}

