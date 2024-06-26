/*
 * interrupts.c
 *
 *  Created on: Jun 20, 2024
 *      Author: duman
 */

#include "stm32f4xx.h"
#include <interrupts/interrupts.h>
#include <timer/timer.h>
#include <stopwatch/stopwatch.h>
#include <light_au/light_au.h>
#include <fan/fan.h>
#include <median/median.h>

#define TIMER1_FREQ 50000//10000
#define PERIOD_T1 50000//10000
/**
 * @brief Initializes the Timer1 Update Interrupt and enables it.
 * 		  It is called automatically.
 * @param &htim Pointer of Timer Handle Structure
 * @rvalue None
 * @Note  For the additional task (Treppenhaus Automat), it enables the Interrupt for Timer2.
 * 		  For the global variables header data of light_au is included.
 */

void HAL_TIM_Base_MspInit(TIM_HandleTypeDef *htim) {
    if (htim->Instance == TIM1) {
        HAL_NVIC_SetPriority(TIM1_UP_TIM10_IRQn, 1, 0);
        HAL_NVIC_EnableIRQ(TIM1_UP_TIM10_IRQn);
    } else if(htim->Instance == TIM2){
        HAL_NVIC_SetPriority(TIM2_IRQn, 1, 1);
        HAL_NVIC_EnableIRQ(TIM2_IRQn);
    }
}

/**
 * @brief Callback function to handle interrupt request. Timer runs with frequency of 10 kHz.
 * 		  It counts to 10000 in a second. Each update of timer increments the second variable.
 * 		  Handler calculates also minutes.
 * @param &htim Pointer of Timer Handle Structure
 * @rvalue None
 * @Note  For the additional task (Treppenhaus Automat), it defines the Interrupt-Handler for Timer2.
 * 		  For the global variables header data of light_au is included.
 * 		  Timer runs on a frequency of 10 kHz. It counts up to 5000 in a second. After each update,
 * 		  the counter value is incremented. When the value of counter is >= 59, LED will be off and
 * 		  Timer will stop, until new press of UserButton. stopped_light_au prevents the reset of counter
 * 		  value until timer stops.
 */

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim) {
    if (htim->Instance == TIM1) {
    	if(sec == 60){
    		min++;
    		sec = 0;
    	} else {
    		sec++;
    	}
    } else if (htim->Instance == TIM2){
	    secondsCounter++;
	    if (secondsCounter >= TOTAL_SECONDS)
	    {
	        // Light off after 59s
	        HAL_GPIO_WritePin(GREEN_LED_PORT, GREEN_LED_PIN, GPIO_PIN_RESET);
	        // Timer stops
	        StopTimer();
	        stopped_light_au = 1;
	    }
	}
}

/**
 * @brief Callback function to handle the interrupt request.
 * 		  If the timer is not yet started, it initialises the timer.
 * 		  If started, get timer value and store minute, second and timer value in array.
 * 		  These are shown on the display as a stopwatch.
 * 		  When 5 lap values have been stored, the index of the array
 * 		   is reset and the values from the first are stored.
 * @param GPIO_Pin GPIO_Pin of button
 * @rvalue None
 */
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin){
	switch(GPIO_Pin){
	case GPIO_PIN_0:
		if(started == 0 && stopped == 0){
			started = 1;
			TIM1_init_IT();
		} else if (started == 1 && stopped == 0){
			if(i == 5){
				i = 0;
			}
			round_cnt = 1;
			rounds[i][2] = __HAL_TIM_GET_COUNTER(&htim1)/100;
			rounds[i][0] = min;
			rounds[i][1] = sec;
			i++;
		}
		break;
	case GPIO_PIN_6:
		if(fan_tacho_firsIT == 0){
			timer1_init(TIMER1_FREQ,PERIOD_T1);
			timer_start(TIMER_1);
			fan_tacho_firsIT = 1;
		} else {
			counter_value = timer_get_value(TIMER_1);
			fan_rpm = (uint32_t)fan_rpm_calculate(counter_value, PERIOD_T1);
			fan_rpm = median_get_median(fan_rpm);
			timer_stop(TIMER_1);
			fan_tacho_firsIT = 0;
		}



	}
}
