/**
 *******************************************************************************
 * @file   stopwatch.c
 * @author: abkc67 & sadm06
 * @version: V1.0
 * @date: 03.06.2024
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
/*
#include "stm32f4xx.h"

static volatile uint32_t overlap = 0;
static TIM_HandleTypeDef tim_handle_struct;


void timer_init(TIM_HandleTypeDef htim){

	__HAL_RCC_TIM1_CLK_ENABLE();

	htim.Instance = TIM1;
	htim.Init.Prescaler = (SystemCoreClock / 10000) - 1;
	htim.Init.Period = 100 - 1;
	htim.Init.CounterMode = TIM_COUNTERMODE_UP;
	htim.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
	htim.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
	htim.Init.RepetitionCounter = 0;

	HAL_TIM_Base_Init(&htim);
}

void HAL_TIM_Base_MspInit(TIM_HandleTypeDef *htim){
    if (htim->Instance == TIM1) {
        // Timer 1 NVIC Konfiguration
        HAL_NVIC_SetPriority(TIM1_UP_TIM10_IRQn, 0, 0);
        HAL_NVIC_EnableIRQ(TIM1_UP_TIM10_IRQn);
    }
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim){
    if (htim->Instance == TIM1) {
    	overlap++;
    }

}

uint32_t get_overlap(){
	return overlap;
}
*/
