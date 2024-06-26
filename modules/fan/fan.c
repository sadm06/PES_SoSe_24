/*
 * fan.c
 *
 *  Created on: Jun 20, 2024
 *      Author: duman
 */

#include <fan/fan.h>
#include <timer/timer.h>
#include "stm32f4xx.h"

volatile uint32_t counter_value = 0;
volatile int fan_tacho_firsIT = 0;
volatile uint32_t fan_rpm = 0;
volatile float fan_controller_setpoint = 0.0;
volatile float integral = 0.0;
volatile float Ta = 0.01;
volatile float control_signal = 0.0;
void fan_pwm_port_init(void){
	__HAL_RCC_GPIOE_CLK_ENABLE();

	GPIO_InitTypeDef gpio_init_E;

	gpio_init_E.Pin = FAN_PWM_PIN;
	gpio_init_E.Mode = GPIO_MODE_AF_OD;
	gpio_init_E.Alternate = GPIO_AF3_TIM9;
	gpio_init_E.Pull = GPIO_NOPULL;
	gpio_init_E.Speed = GPIO_SPEED_MEDIUM;

	HAL_GPIO_Init(FAN_PWM_TACHO_PORT, &gpio_init_E);
}

void fan_tacho_port_init(void){
	__HAL_RCC_GPIOE_CLK_ENABLE();

	GPIO_InitTypeDef gpio_init_E;

	gpio_init_E.Pin = FAN_TACHO_PIN;
	gpio_init_E.Mode = GPIO_MODE_IT_FALLING;
	gpio_init_E.Pull = GPIO_PULLUP;
	gpio_init_E.Speed = GPIO_SPEED_MEDIUM;

	HAL_GPIO_Init(FAN_PWM_TACHO_PORT, &gpio_init_E);
}

void fan_tacho_EXTI_init(void) {
	HAL_NVIC_SetPriority(EXTI9_5_IRQn, 1, 0);
	HAL_NVIC_EnableIRQ(EXTI9_5_IRQn);
}

float fan_rpm_calculate(uint16_t counter_value, uint16_t timer_period){
	float fan_rpm = 0.0;
	fan_rpm = (60.0/(2.0*((float)counter_value/(float)timer_period)));
	//if(fan_rpm > MAX_RPM) fan_rpm = (float)MAX_RPM;
	//if(fan_rpm < MIN_RPM) fan_rpm = (float)MIN_RPM;
	return fan_rpm;
}

void PI_Controller(float measured_rpm){

		float error = fan_controller_setpoint - measured_rpm;


	    // Begrenzen des Fehlers, um abruptes Schwingen zu verhindern
	    if (error > 100.0) error = 100.0;
	    if (error < -100.0) error = -100.0;

	    integral += error * Ta;

	    // Begrenzen des Integrals, um Windup zu vermeiden
	    if (integral > (MAX_PWM - MIN_PWM) / Ki) integral = (MAX_PWM - MIN_PWM) / Ki;
	    if (integral < 0) integral = 0;

		control_signal = Kp*error + Ki*integral;

	    if (control_signal > MAX_PWM){
	    	control_signal = MAX_PWM;
	    	integral = integral - error;
	    } else if (control_signal < MIN_PWM) {
	    	control_signal = MIN_PWM;
	    	integral = integral - error;
	    }

	    // PWM-Duty-Cycle aktualisieren (Konvertierung in PWM-Wert)
	    uint32_t pwm_value = (uint32_t) (99.0-control_signal);
	    // PWM-Duty-Cycle aktualisieren
	    timer9_set_compare(pwm_value);

}

float calculate_setpoint(uint32_t ADC_Value){
	float setpoint = 0.0;

	if(ADC_Value == 0){
		setpoint = 500.0;
	} else if(ADC_Value >= 4093){
		setpoint = 3000.0;
	} else {
		setpoint = (float)ADC_Value*((float)(MAX_RPM-MIN_RPM)/(float)(ADC_MAX_VAL+1))+500.0;
	}

	return setpoint;
}
