/**
  ******************************************************************************
  * @file    	main.c
  * @author		Florian von Zabiensky
  * @version 	V1.0
  * @date		14.03.2019
  * @brief  	Template using the LCD
  ******************************************************************************
*/


#include <fan/fan.h>
#include <timer/timer.h>
#include <my_lcd/my_lcd.h>
#include <potis/potis.h>
#include <potis_dma/potis_dma.h>
#include "stm32f4xx.h"
#define TIMER9_FREQ 2500000
#define PERIOD_T9 100
#define PULSE 99
#define DELAY 1000

volatile uint32_t ADC_val;
uint32_t last_time = 0;
uint32_t current_time = 0;

int main(void)
{
	HAL_Init();

	fan_pwm_port_init();
	timer9_ocu_init(TIMER9_FREQ,PERIOD_T9,PULSE);
	HAL_Delay(DELAY);
	fan_tacho_port_init();
	fan_tacho_EXTI_init();
	potis_dma_init_start_circular();

	/* Initialization of the LCD */
	my_lcd_init();

	/* Draw text to LCD */

	last_time = HAL_GetTick();
	while(1) {

		my_lcd_draw_digit_at_line((uint32_t)Ta, 2, BLACK, 2, WHITE);

		ADC_val = potis_dma_get_mean_value(POTI_1);
		fan_controller_setpoint = calculate_setpoint(ADC_val);
		my_lcd_draw_digit_at_line((uint32_t)integral, 4, BLACK, 2, WHITE);
		my_lcd_draw_digit_at_line((uint32_t)control_signal, 6, BLACK, 2, WHITE);
		my_lcd_draw_digit_at_line((uint32_t)fan_controller_setpoint, 8, BLACK, 2, WHITE);
		my_lcd_draw_digit_at_line(fan_rpm, 10, BLACK, 2, WHITE);
		current_time = HAL_GetTick();
		Ta = (float)(current_time - last_time) / 1000.0;
		last_time = current_time;

		PI_Controller((float)fan_rpm);
		HAL_Delay(100);
	}
}


