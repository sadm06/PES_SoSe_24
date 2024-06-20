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
#define TIMER9_FREQ 25000000
#define PERIOD_T9 1000
#define PULSE 500
#define DELAY 1000

int main(void)
{
	HAL_Init();

	fan_pwm_port_init();
	timer9_ocu_init(TIMER9_FREQ,PERIOD_T9,PULSE);
	HAL_Delay(DELAY);
	fan_tacho_port_init();
	fan_tacho_EXTI_init();


	/* Initialization of the LCD */
	my_lcd_init();

	/* Draw text to LCD */


	while(1) {
		my_lcd_draw_digit_at_line(fan_rpm, 2, BLACK, 4, WHITE);
	}
}
