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
#define MIN_RPM 500
#define MAX_RPM 3000
#define ADC_MAX_VAL 4095
#define Kp 0.6 //0.8
#define Ki 20.0 //28.0
#define MIN_PWM 13.0  // Anfangswerte für PWM-Grenzen
#define MAX_PWM 99.0

extern volatile uint32_t counter_value;
extern volatile int fan_tacho_firsIT;
extern volatile uint32_t fan_rpm;
extern volatile float fan_controller_setpoint;
extern volatile float Ta;
extern volatile float integral;
extern volatile float control_signal;

void fan_pwm_port_init(void);
void fan_tacho_port_init(void);
void fan_tacho_EXTI_init(void);
float fan_rpm_calculate(uint16_t counter_value, uint16_t timer_period);
void PI_Controller(float measured_rpm);
float calculate_setpoint(uint32_t ADC_Value);

#endif /* FAN_FAN_H_ */
