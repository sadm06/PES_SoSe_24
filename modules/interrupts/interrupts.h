/**
 *******************************************************************************
 * @file   interrupts.h
 * @author: abkc67 & sadm06
 * @version: V1.0
 * @date: 18.06.2024
 * @brief This module is used to initialize Timer Interrupts
 * 		  and to define the Timer and EXTI Callbacks.
 *******************************************************************************
 */

#ifndef INTERRUPTS_INTERRUPTS_H_
#define INTERRUPTS_INTERRUPTS_H_

#include "stm32f4xx.h"

void HAL_TIM_Base_MspInit(TIM_HandleTypeDef *htim);
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim);
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin);
void fan_tacho_EXTI_init(void);

#endif /* INTERRUPTS_INTERRUPTS_H_ */
