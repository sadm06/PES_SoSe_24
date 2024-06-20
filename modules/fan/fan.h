/*
 * fan.h
 *
 *  Created on: Jun 20, 2024
 *      Author: duman
 */

#ifndef FAN_FAN_H_
#define FAN_FAN_H_

#include "stm32f4xx.h"

#define FAN_PWM_TACHO_PORT GPIOE
#define FAN_PWM_PIN GPIO_PIN_5
#define FAN_TACHO_PIN GPIO_PIN_6

extern volatile uint32_t counter_value;
extern volatile int fan_tacho_firsIT;
extern volatile uint32_t fan_rpm;

void fan_pwm_port_init(void);
void fan_tacho_port_init(void);
void fan_tacho_EXTI_init(void);


#endif /* FAN_FAN_H_ */
