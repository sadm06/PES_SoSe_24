/**
 *******************************************************************************
 * @file   timer.h
 * @author: abkc67 & sadm06
 * @version: V1.0
 * @date: 29.05.2024
 * @brief This module is used to initialize the two voltage dividers (Potis,
 *        two ADCs and DMA2 for the ADCs to get the Analog-Value of voltage dividers (Potis)
 *        by using DMA-Controllers.
 *******************************************************************************
 */

#ifndef TIMER_TIMER_H_
#define TIMER_TIMER_H_

#include "stm32f4xx.h"

#define TIMER_1 1
#define TIMER_2 2

/* Function prototypes */
void timer1_init(uint32_t divider, uint16_t period);
void timer2_init(uint32_t divider, uint16_t period);
void timer_start(uint8_t timer_num);
void timer1_ocu_init(uint32_t divider,uint16_t period,uint16_t pulse);
void timer_set_compare(uint8_t timer_num, uint32_t compare);
void timer_set_prescaler(uint8_t timer_num, uint32_t divider);
uint16_t timer_get_value(uint8_t timer_num);


#endif /* TIMER_TIMER_H_ */
