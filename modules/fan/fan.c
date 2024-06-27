/**
 *******************************************************************************
 * @file   fan.c
 * @author: abkc67 & sadm06
 * @version: V1.0
 * @date: 22.06.2024
 * @brief This module is used to initialize Fan PWM-Input and Tacho-Output.
 * 		  It has also functions to calculate the Fan-RPM, to calculate Setpoint
 * 		  for Fan-Controlling and function of PI_Controller.
 ==============================================================================
                    ##### resources used #####
  GPIO: Like described in the port- and pin-map in fan.h (#define FAN_PWM_TACHO_PORT GPIOE ...)
  ==============================================================================
                     ##### Usage: #####
    (#) Call functions of 'fan_pwm_port_init(void)' and 'fan_tacho_port_init(void)'
    	to initialize the Port for PWM-Input and Tacho-Output of Fan.
    (#) Call 'fan_rpm_calculate(uint16_t counter_value, uint16_t timer_period)' to calculate the RPM of Fan.
    (#) Call 'PI_Controller(float measured_rpm)' control the RPM of fan.
    	Compare PWM1 Mode with given period and divider for prescaler calculation and with compare value for pulse.
	(#) Call 'calculate_setpoint(uint32_t ADC_Value)' to calculate the should-value of RPM.
  ==============================================================================
  @endverbatim
 *******************************************************************************
 */

#include <fan/fan.h>
#include <timer/timer.h>
#include "stm32f4xx.h"

/* Fan and Controlling Variables (Global) */
volatile uint32_t counter_value = 0;
volatile int fan_tacho_firsIT = 0;

volatile uint32_t fan_rpm = 0;

volatile float fan_controller_setpoint = 0.0;
volatile float integral = 0.0;
volatile float Ta = 0.01;
volatile float control_signal = 0.0;

/**
 * @brief Initializes the Port-E Pin-5 for the PWM-Input of Fan.
 * @param None
 * @rvalue None
 */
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

/**
 * @brief Initializes the Port-E Pin-6 for the Tacho-Output of Fan.
 * @param None
 * @rvalue None
 */
void fan_tacho_port_init(void){
	__HAL_RCC_GPIOE_CLK_ENABLE();

	GPIO_InitTypeDef gpio_init_E;

	gpio_init_E.Pin = FAN_TACHO_PIN;
	gpio_init_E.Mode = GPIO_MODE_IT_FALLING;
	gpio_init_E.Pull = GPIO_PULLUP;
	gpio_init_E.Speed = GPIO_SPEED_MEDIUM;

	HAL_GPIO_Init(FAN_PWM_TACHO_PORT, &gpio_init_E);
}

/**
 * @brief Calculates the RPM of Fan, with given Value of Counter and Timer-Period.
 *		  It is called in Interrupt-Handler of Tacho-Output.
 * @param counter_value The Timer Value between two Tacho-Impulses
 * @param timer_period The Timer Period
 * @rvalue fan_rpm Calculated RPM-Value of Fan
 */
float fan_rpm_calculate(uint16_t counter_value, uint16_t timer_period){
	float fan_rpm = 0.0;
	fan_rpm = (60.0/(2.0*((float)counter_value/(float)timer_period)));
	if(fan_rpm > MAX_RPM) fan_rpm = (float)MAX_RPM;
	if(fan_rpm < MIN_RPM) fan_rpm = (float)MIN_RPM;
	return fan_rpm;
}

/**
 * @brief  Function to controll the Fan-RPM. It calculates the error between is and should
 * 		   value of RPM and calculates Proportional-Integral value of Controlling-Signal.
 * @param  measured_rpm Actual RPM of Fan
 * @rvalue None
 * @Note   To Avoid Overshooting of Error, that can cause a high control signal, is Error-Limiting used.
 * 	       To Avoid uncontrolled growing Integral is Integral-Limitin implemented.
 * 	       These Limiting-Steps are both for Stabilizing the Controlling.
 */
void PI_Controller(float measured_rpm){

		float error = fan_controller_setpoint - measured_rpm;

	    // Error-Limiting
	    //if (error > 100.0) error = 100.0;
	    //if (error < -100.0) error = -100.0;

	    integral += error * Ta;

	    // Integral-Limiting
	    if (integral > (MAX_PWM - MIN_PWM) / Ki) integral = (MAX_PWM - MIN_PWM) / Ki;
	    if (integral < 0) integral = 0;

		control_signal = Kp*error + Ki * integral;

	    if (control_signal > MAX_PWM){
	    	control_signal = MAX_PWM;
	    	integral = integral - error;
	    } else if (control_signal < MIN_PWM) {
	    	control_signal = MIN_PWM;
	    	integral = integral - error;
	    }

	    // PWM-Duty-Cycle update(control_signal convert in PWM)
	    uint32_t pwm_value = (uint32_t) (99.0-control_signal);

	    // PWM-Duty-Cycle update
	    timer9_set_compare(pwm_value);

}

/**
 * @brief  Calculates the Setpoint, with given ADC-Value, which is get from Voltage-Divider.
 *		   It is used as Should-Value of Fan-Controlling.
 * @param  ADC_Value ADC-Value from Voltage-Divider
 * @rvalue setpoint Should-Value of Fan-Controlling
 * @Note   The Setpoint is calculated for the RPM between 500-3000
 */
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
