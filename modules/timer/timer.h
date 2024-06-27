/**
 *******************************************************************************
 * @file   timer.h
 * @author: abkc67 & sadm06
 * @version: V1.0
 * @date: 29.05.2024
 * @brief This module is used to initialize Timer1 and Timer2 in Normal-Mode or Timer1 in Output-Compare Mode.
 * 		  It has also functions to start Timers, to set prescaler and compare and to get current value of Timer.
 *******************************************************************************
 */

#ifndef TIMER_TIMER_H_
#define TIMER_TIMER_H_

#include "stm32f4xx.h"

/* Definitions for Timer1 and Timer2 */
#define TIMER_1 1
#define TIMER_2 2

/* Function prototypes */
void timer1_init(uint32_t divider, uint16_t period);
void timer2_init(uint32_t divider, uint16_t period);
void timer9_init(uint32_t divider, uint16_t period);
void timer_start(uint8_t timer_num);
void timer_reset(uint8_t timer_num);
void timer1_ocu_init(uint32_t divider,uint16_t period,uint16_t pulse);
void timer9_ocu_init(uint32_t divider,uint16_t period,uint16_t pulse);
void timer9_set_compare(uint32_t compare);
void timer_set_compare(uint8_t timer_num, uint32_t compare);
void timer_set_prescaler(uint8_t timer_num, uint32_t divider);
uint16_t timer_get_value(uint8_t timer_num);


#endif /* TIMER_TIMER_H_ */
