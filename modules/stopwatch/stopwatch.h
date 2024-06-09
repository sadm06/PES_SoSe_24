/**
 *******************************************************************************
 * @file   stopwatch.h
 * @author: abkc67 & sadm06
 * @version: V1.0
 * @date: 03.06.2024
 * @brief This module is used to initialize timer 1 with update Interrupt and user button with external interrupt.
 * 		  It also defines the callback functions.
 *******************************************************************************
 */

#ifndef STOPWATCH_STOPWATCH_H_
#define STOPWATCH_STOPWATCH_H_

#include "stm32f4xx.h"

/* definitions */
#define TIMER_FREQ 10000
#define TIMER_PERIOD 10000
#define USER_BUTTON_PORT GPIOA
#define USER_BUTTON_PIN GPIO_PIN_0

/* extern variables */
extern TIM_HandleTypeDef htim1;
extern volatile uint32_t overlap;
extern volatile uint32_t sec;
extern volatile uint32_t min;
extern volatile int started;
extern volatile int stopped;
extern volatile int round_cnt;
extern volatile int rounds[5][3];
extern volatile int i;

/* Function prototypes for TIMER-Interrupt */
void TIM1_init_IT(void);
void HAL_TIM_Base_MspInit(TIM_HandleTypeDef *htim);
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim);

/* Function prototypes for EXTI-UserButton */
void user_button_init(void);
void user_button_EXTI_init(void);
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin);


#endif /* STOPWATCH_STOPWATCH_H_ */
