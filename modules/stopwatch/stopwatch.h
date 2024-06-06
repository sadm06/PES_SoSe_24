/**
 *******************************************************************************
 * @file   stopwatch.h
 * @author: abkc67 & sadm06
 * @version: V1.0
 * @date: 03.06.2024
 * @brief This module is used to initialize the two voltage dividers (Potis,
 *        two ADCs and DMA2 for the ADCs to get the Analog-Value of voltage dividers (Potis)
 *        by using DMA-Controllers.
 *******************************************************************************
 */

#ifndef STOPWATCH_STOPWATCH_H_
#define STOPWATCH_STOPWATCH_H_

#include "stm32f4xx.h"

void HAL_TIM_Base_MspInit(TIM_HandleTypeDef *htim);
void timer_init(TIM_HandleTypeDef htim);
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim);
uint32_t get_overlap();

#endif /* STOPWATCH_STOPWATCH_H_ */
