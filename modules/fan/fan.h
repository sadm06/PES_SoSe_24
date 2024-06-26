/**
 *******************************************************************************
 * @file   fan.h
 * @author: abkc67 & sadm06
 * @version: V1.0
 * @date: 22.06.2024
 * @brief This module is used to initialize Fan PWM-Input and Tacho-Output.
 * 		  It has also functions to calculate the Fan-RPM, to calculate Setpoint
 * 		  for Fan-Controlling and function of PI_Controller.
 *******************************************************************************
 */

#ifndef FAN_FAN_H_
#define FAN_FAN_H_

#include "stm32f4xx.h"

/* Definitions for Fan - Port and Pins */
#define FAN_PWM_TACHO_PORT GPIOE
#define FAN_PWM_PIN GPIO_PIN_5
#define FAN_TACHO_PIN GPIO_PIN_6

/* Fan RPM-Limits */
#define MIN_RPM 500
#define MAX_RPM 3000

/* PWM Limits for Fan-Controling */
#define MIN_PWM 13.0
#define MAX_PWM 99.0

/* Fan-Controling P-Term and I-Term  */
#define Kp 0.60 //0.8
#define Ki 17.0 //28.0

/* Others */
#define ADC_MAX_VAL 4095

/* Fan and Controlling Variables (Global) */
extern volatile uint32_t counter_value;
extern volatile int fan_tacho_firsIT;
extern volatile uint32_t fan_rpm;

extern volatile float fan_controller_setpoint;
extern volatile float Ta;
extern volatile float integral;
extern volatile float control_signal;

/* Function prototypes */
void fan_pwm_port_init(void);
void fan_tacho_port_init(void);
float fan_rpm_calculate(uint16_t counter_value, uint16_t timer_period);
void PI_Controller(float measured_rpm);
float calculate_setpoint(uint32_t ADC_Value);

#endif /* FAN_FAN_H_ */
