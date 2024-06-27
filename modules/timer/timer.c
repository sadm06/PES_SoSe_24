/**
 *******************************************************************************
 * @file   timer.c
 * @author: abkc67 & sadm06
 * @version: V1.0
 * @date: 29.05.2024
 * @brief This module is used to initialize Timer1 and Timer2 in Normal-Mode or Timer1 in Output-Compare Mode.
 * 		  It has also functions to start Timers, to set prescaler and compare and to get current value of Timer.
 ==============================================================================
                    ##### resources used #####
  ==============================================================================
                     ##### Usage: #####
    (#) Call 'timer1_init(uint32_t divider, uint16_t period) or timer2_init(uint32_t divider, uint16_t period)'
    	functions to initialize the Timer1 or Timer2 with the given period and divider for prescaler calculation.
    (#) Call 'timer_start(uint8_t timer_num)' to start the given Timer.
    (#) Call 'timer_get_value(uint8_t timer_num)' to get the current value of given Timer.
    (#) Call 'timer1_ocu_init(uint32_t divider,uint16_t period,uint16_t pulse)' to initialize the Timer1 in Output-Value
    	Compare PWM1 Mode with given period and divider for prescaler calculation and with compare value for pulse.
	(#) Call 'timer_set_compare(uint8_t timer_num, uint32_t compare)' to update
		the compare value of given timer in OC-Mode.
	(#) Call 'timer_set_prescaler(uint8_t timer_num, uint32_t divider)' to update
		the divider of given timer for the prescaler calculation.
  ==============================================================================
  @endverbatim
 *******************************************************************************
 */

#include <timer/timer.h>
#include "stm32f4xx.h"

/* definition of Handle Structure for Timer1 and Timer2 */
static TIM_HandleTypeDef tim1_handle_struct;
static TIM_HandleTypeDef tim2_handle_struct;
static TIM_HandleTypeDef tim9_handle_struct;

/**
 * @brief Initializes the Timer1 with given divider for Prescaler Calculation and given period
 * @param divider Divider for Prescaler Calculation / Frequenz of Timer (10000 for 10 kHz)
 * @parame period Maximum value, to which Timer1 counts
 * @rvalue None
 */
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

/**
 * @brief Initializes the Timer2 with given divider for Prescaler Calculation and given period
 * @param divider Divider for Prescaler Calculation / Frequenz of Timer (10000 for 10 kHz)
 * @param period Maximum value, to which Timer2 counts
 * @rvalue None
 */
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

void timer9_init(uint32_t divider, uint16_t period){

	__HAL_RCC_TIM9_CLK_ENABLE();

	tim9_handle_struct.Instance = TIM9;
	tim9_handle_struct.Init.Prescaler = (SystemCoreClock / divider) - 1;
	tim9_handle_struct.Init.Period = period - 1;
	tim9_handle_struct.Init.CounterMode = TIM_COUNTERMODE_UP;
	tim9_handle_struct.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
	tim9_handle_struct.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
	tim9_handle_struct.Init.RepetitionCounter = 0;

	HAL_TIM_Base_Init(&tim9_handle_struct);

}

/**
 * @brief Starts the given Timer
 * @param timer_num The number of Timer to start
 * @rvalue None
 */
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

/**
 * @brief Resets the given Timer
 * @param timer_num The number of Timer to start
 * @rvalue None
 */
void timer_reset(uint8_t timer_num){
	TIM_HandleTypeDef tim_handle_struct;

	switch(timer_num) {
	case TIMER_1:
		tim_handle_struct = tim1_handle_struct;
		break;
	case TIMER_2:
		tim_handle_struct = tim2_handle_struct;
		break;
	}

	__HAL_TIM_SET_COUNTER(&tim_handle_struct, 0);
	//HAL_TIM_Base_Stop(&tim_handle_struct);

}
/**
 * @brief Gets the current Count-Value of Timer
 * @param timer_num The number of Timer, whose Count-Value will be given
 * @rvalue Current Count-Value of given Timer
 */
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

/**
 * @brief Initializes the Timer1 in Output Compare Mode with given divider for Prescaler Calculation
 * and given period and given Pulse for PWM1.
 * It creates PWM Signal for dot-Segment.
 * @param divider Divider for Prescaler Calculation / Frequenz of Timer (10000 for 10 kHz)
 * @param period Maximum value, to which Timer1 counts
 * @param pulse Value, on which Timer creates a PWM Signal
 * @rvalue None
 */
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

void timer9_ocu_init(uint32_t divider,uint16_t period,uint16_t pulse){
	timer9_init(divider,period);

	TIM_OC_InitTypeDef tim_oc_handle_struct;

	tim_oc_handle_struct.OCMode = TIM_OCMODE_PWM1;
	tim_oc_handle_struct.Pulse = pulse;
	tim_oc_handle_struct.OCIdleState = TIM_OCIDLESTATE_SET;
	tim_oc_handle_struct.OCPolarity = TIM_OCPOLARITY_LOW;
	tim_oc_handle_struct.OCNIdleState = TIM_OCNIDLESTATE_RESET;
	tim_oc_handle_struct.OCNPolarity = TIM_OCNPOLARITY_HIGH;
	tim_oc_handle_struct.OCFastMode = TIM_OCFAST_DISABLE;

	HAL_TIM_OC_ConfigChannel(&tim9_handle_struct, &tim_oc_handle_struct, TIM_CHANNEL_1);
	HAL_TIM_OC_Start(&tim9_handle_struct, TIM_CHANNEL_1);
}

void timer9_set_compare(uint32_t compare){
	__HAL_TIM_SET_COMPARE(&tim9_handle_struct, TIM_CHANNEL_1, compare);
}

/**
 * @brief Updates on the flight the Compare Value (Pulse) of given Timer.
 * @param timer_num Number of Timer, whose Compare-Value will be updated
 * @param compare New compare value, on which Timer creates PWM Signal
 * @rvalue None
 */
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

/**
 * @brief Updates on the flight the Divider Value of Prescaler for given Timer.
 * @param timer_num Number of Timer, whose Compare-Value will be updated
 * @param divider New divider Value for Prescaler Calculation / Frequenz of Timer (10000 for 10 kHz)
 * @rvalue None
 */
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


