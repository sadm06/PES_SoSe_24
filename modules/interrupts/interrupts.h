/*
 * interrupts.h
 *
 *  Created on: Jun 20, 2024
 *      Author: duman
 */

#ifndef INTERRUPTS_INTERRUPTS_H_
#define INTERRUPTS_INTERRUPTS_H_

#include "stm32f4xx.h"

void HAL_TIM_Base_MspInit(TIM_HandleTypeDef *htim);
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim);
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin);

#endif /* INTERRUPTS_INTERRUPTS_H_ */
