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
#include "stm32f4xx.h"
#define TIMER_FREQ 2500000
#define PERIOD_T9 100
#define PULSE 50


int main(void)
{
	HAL_Init();

	fan_pwm_port_init();
	timer9_ocu_init(TIMER_FREQ,PERIOD_T9,PULSE);
	fan_tacho_port_init();
	fan_tacho_EXTI_init();


	/* Initialization of the LCD */
	my_lcd_init();

	/* Draw text to LCD */


	while(1) {
		my_lcd_draw_digit_at_line(counter_tacho, 2, BLACK, 4, WHITE);
	}
}
