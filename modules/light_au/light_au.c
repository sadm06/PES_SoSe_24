/**
 *******************************************************************************
 * @file   light_au.c
 * @author: abkc67 & sadm06
 * @version: V1.0
 * @date: 09.06.2024
 * @brief This module is used to initialize timer 2 with Interrupt and user button to switch on Green-LED..
 * 		  Callback and Enable functions are implemented in stopwatch module.
 ==============================================================================
                    ##### resources used #####
	GPIO: Like described in the port- and pin-map in light_au.h (#define USER_BUTTON_PORT*, GREEN_LED_PORT*...)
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
#include <light_au/light_au.h>

/* global variables*/
TIM_HandleTypeDef htim1_light_au;
volatile int secondsCounter = 0;
volatile uint8_t buttonPressed = 0;
const uint16_t TOTAL_SECONDS = 59;
volatile uint8_t stopped_light_au = 0;

/**
 * @brief Initializes the UserButton on PortA-Pin0.
 * @param None
 * @rvalue None
 */
void user_button_init_light_au(void){
	__HAL_RCC_GPIOA_CLK_ENABLE();

	GPIO_InitTypeDef gpio_init;

	gpio_init.Pin = USER_BUTTON_PIN;
	gpio_init.Mode = GPIO_MODE_INPUT;
	gpio_init.Pull = GPIO_PULLDOWN;
	gpio_init.Speed = GPIO_SPEED_MEDIUM;

	HAL_GPIO_Init(USER_BUTTON_PORT, &gpio_init);
}

/**
 * @brief Initializes the GreenLed on PortG-Pin13.
 * @param None
 * @rvalue None
 */
void green_led_init(void){
	__HAL_RCC_GPIOG_CLK_ENABLE();

	GPIO_InitTypeDef gpio_init;
	/* Configuration of Green and Red LEDs */
	gpio_init.Pin = GREEN_LED_PIN;
	gpio_init.Mode = GPIO_MODE_OUTPUT_PP;
	gpio_init.Pull = GPIO_NOPULL;
	gpio_init.Speed = GPIO_SPEED_MEDIUM;

	HAL_GPIO_Init(GREEN_LED_PORT, &gpio_init);

}

/**
 * @brief Initializes the Timer2 with defined Frequency and Period.
 * @param None
 * @rvalue None
 */
void TIM2_init_IT(void) {
    __HAL_RCC_TIM2_CLK_ENABLE();

    htim1_light_au.Instance = TIM2;
    htim1_light_au.Init.Prescaler = (SystemCoreClock / TIMER_FREQ) - 1;
    htim1_light_au.Init.CounterMode = TIM_COUNTERMODE_UP;
    htim1_light_au.Init.Period = TIMER2_PERIOD - 1;
    htim1_light_au.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    htim1_light_au.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;

    HAL_TIM_Base_Init(&htim1_light_au);

}

/**
 * @brief Starts the Timer2 with Interrupt
 * @param None
 * @rvalue None
 */
void StartTimer(void)
{
    // Timer reset
    __HAL_TIM_SET_COUNTER(&htim1_light_au, 0);
    // Timer start
    HAL_TIM_Base_Start_IT(&htim1_light_au);
}

/**
 * @brief Stops the Timer2 and Interrupt
 * @param None
 * @rvalue None
 */
void StopTimer(void)
{

    HAL_TIM_Base_Stop_IT(&htim1_light_au);
}

/**
 * @brief Gets the current Count-Value of Timer2
 * @param None
 * @rvalue Current Count-Value of Timer2
 */
uint16_t timer_get_value_light_au(void){
	uint16_t time = 0;
	time = __HAL_TIM_GET_COUNTER(&htim1_light_au);
	return time;
}
