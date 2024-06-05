/**
 *******************************************************************************
 * @file   timer.c
 * @author: abkc67 & sadm06
 * @version: V1.0
 * @date: 29.05.2024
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

#include <timer/timer.h>
#include "stm32f4xx.h"

static TIM_HandleTypeDef tim1_handle_struct;
static TIM_HandleTypeDef tim2_handle_struct;

void timer1_init(uint32_t divider, uint16_t period){

	__HAL_RCC_TIM1_CLK_ENABLE();

	tim1_handle_struct.Instance = TIM1;
	tim1_handle_struct.Init.Prescaler = (SystemCoreClock / divider) - 1;
	tim1_handle_struct.Init.Period = period - 1;
	tim1_handle_struct.Init.CounterMode = TIM_COUNTERMODE_UP;
	tim1_handle_struct.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
	tim1_handle_struct.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
	tim1_handle_struct.Init.RepetitionCounter = 0;

	HAL_TIM_Base_Init(&tim1_handle_struct);

}

void timer2_init(uint32_t divider, uint16_t period){

	__HAL_RCC_TIM2_CLK_ENABLE();

	tim2_handle_struct.Instance = TIM2;
	tim2_handle_struct.Init.Prescaler = (SystemCoreClock / divider) - 1;
	tim2_handle_struct.Init.Period = period - 1;
	tim2_handle_struct.Init.CounterMode = TIM_COUNTERMODE_UP;
	tim2_handle_struct.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
	tim2_handle_struct.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
	tim2_handle_struct.Init.RepetitionCounter = 0;

	HAL_TIM_Base_Init(&tim2_handle_struct);

}

void timer_start(uint8_t timer_num){

	TIM_HandleTypeDef tim_handle_struct;

	switch(timer_num) {
	case TIMER_1:
		tim_handle_struct = tim1_handle_struct;
		break;
	case TIMER_2:
		tim_handle_struct = tim2_handle_struct;
		break;
	}

	HAL_TIM_Base_Start(&tim_handle_struct);
}

uint16_t timer_get_value(uint8_t timer_num){
	TIM_HandleTypeDef tim_handle_struct;
	uint16_t time = -1;

	switch(timer_num) {
	case TIMER_1:
		tim_handle_struct = tim1_handle_struct;
		break;
	case TIMER_2:
		tim_handle_struct = tim2_handle_struct;
		break;
	}

	time = __HAL_TIM_GET_COUNTER(&tim_handle_struct);
	return time;
}

void timer1_ocu_init(uint32_t divider,uint16_t period,uint16_t pulse){
	timer1_init(divider,period);

	TIM_OC_InitTypeDef tim_oc_handle_struct;

	tim_oc_handle_struct.OCMode = TIM_OCMODE_PWM1;
	tim_oc_handle_struct.Pulse = pulse;
	tim_oc_handle_struct.OCIdleState = TIM_OCIDLESTATE_SET;
	tim_oc_handle_struct.OCPolarity = TIM_OCPOLARITY_HIGH;
	tim_oc_handle_struct.OCNIdleState = TIM_OCNIDLESTATE_RESET;
	tim_oc_handle_struct.OCNPolarity = TIM_OCNPOLARITY_LOW;
	tim_oc_handle_struct.OCFastMode = TIM_OCFAST_DISABLE;

	HAL_TIM_OC_ConfigChannel(&tim1_handle_struct, &tim_oc_handle_struct, TIM_CHANNEL_2);
	HAL_TIM_OC_Start(&tim1_handle_struct, TIM_CHANNEL_2);
}

void timer_set_compare(uint8_t timer_num, uint32_t compare){
	TIM_HandleTypeDef tim_handle_struct;

	switch(timer_num) {
	case TIMER_1:
		tim_handle_struct = tim1_handle_struct;
		break;
	case TIMER_2:
		tim_handle_struct = tim2_handle_struct;
		break;
	}
	__HAL_TIM_SET_COMPARE(&tim_handle_struct, TIM_CHANNEL_2, compare);
}

void timer_set_prescaler(uint8_t timer_num, uint32_t divider){
	TIM_HandleTypeDef tim_handle_struct;

	switch(timer_num) {
	case TIMER_1:
		tim_handle_struct = tim1_handle_struct;
		break;
	case TIMER_2:
		tim_handle_struct = tim2_handle_struct;
		break;
	}
	__HAL_TIM_SET_PRESCALER(&tim_handle_struct, (SystemCoreClock/divider)-1);
}


