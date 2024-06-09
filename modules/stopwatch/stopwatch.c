/**
 *******************************************************************************
 * @file   stopwatch.c
 * @author: abkc67 & sadm06
 * @version: V1.0
 * @date: 03.06.2024
 * @brief This module is used to initialize timer 1 with update Interrupt and user button with external interrupt.
 * 		  It also defines the callback functions.
 ==============================================================================
                    ##### resources used #####
	GPIO: Like described in the port- and pin-map in stopwatch.h (#define USER_BUTTON_PORT*...)
  ==============================================================================
                     ##### Usage: #####
    (#) Call 'TIM1_init_IT(void)' function to initialize the Timer1 and to start with Interrupt.
    (#) It calls the 'HAL_TIM_Base_MspInit(TIM_HandleTypeDef *htim)'
    	and 'HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)'
    	automatically to initialize, to enable timer update interrupt and to handle the interrupts.
    (#) Call 'user_button_init(void)' to initialize user button with
    	external interrupt of rising edge.
    (#) Call 'user_button_EXTI_init(void)' to initialize and to enable
    	external interrupt of user button.
    (#) It calls the 'HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)'
    	automatically to initialize and to handle external interrupt on GPIO_PIN of button.
  ==============================================================================
  @endverbatim
 *******************************************************************************
 */

#include "stm32f4xx.h"
#include <stopwatch/stopwatch.h>
#include <light_au/light_au.h> // Additional task - automatic light of staircase

/* global variables*/
TIM_HandleTypeDef htim1;
volatile uint32_t overlap = 0;
volatile uint32_t sec = 0;
volatile uint32_t min = 0;
volatile int started = 0;
volatile int stopped = 0;
volatile int round_cnt = 0;
volatile int rounds[5][3];
volatile int i = 0;

/**
 * @brief Initializes the Timer1 with defined Frequency and Period.
 * 		  It starts the Timer1 with Interrupt.
 * @param None
 * @rvalue None
 */
void TIM1_init_IT(void) {
    __HAL_RCC_TIM1_CLK_ENABLE();

    htim1.Instance = TIM1;
    htim1.Init.Prescaler = (SystemCoreClock / TIMER_FREQ) - 1;
    htim1.Init.CounterMode = TIM_COUNTERMODE_UP;
    htim1.Init.Period = TIMER_PERIOD - 1;
    htim1.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    htim1.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;

    HAL_TIM_Base_Init(&htim1);
    HAL_TIM_Base_Start_IT(&htim1);
}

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
 * @brief Initializes the External Interrupt for UserButton on PA0.
 * @param None
 * @rvalue None
 */
void user_button_EXTI_init(void) {
	HAL_NVIC_SetPriority(EXTI0_IRQn, 0, 0);
	HAL_NVIC_EnableIRQ(EXTI0_IRQn );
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
	}
}

/**
 * @brief Initializes the UserButton on PortA-Pin0.
 * @param None
 * @rvalue None
 */
void user_button_init(void){
	__HAL_RCC_GPIOA_CLK_ENABLE();

	GPIO_InitTypeDef gpio_init_A;

	gpio_init_A.Pin = USER_BUTTON_PIN;
	gpio_init_A.Mode = GPIO_MODE_IT_RISING ;
	gpio_init_A.Pull = GPIO_NOPULL;
	gpio_init_A.Speed = GPIO_SPEED_MEDIUM;

	HAL_GPIO_Init(USER_BUTTON_PORT, &gpio_init_A);
}
