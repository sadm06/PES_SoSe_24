/**
  ******************************************************************************
  * @file    	main.c
  * @author		Florian von Zabiensky
  * @version 	V1.0
  * @date		14.03.2019
  * @brief  	Template using the LCD
  ******************************************************************************
*/

/*
#include <stopwatch/stopwatch.h>
#include <my_lcd/my_lcd.h>
#include "stm32f4xx.h"

TIM_HandleTypeDef htim1;
volatile uint32_t overlap = 0;
int main(void)
{
	HAL_Init();
	timer_init(htim1);
	HAL_TIM_Base_Start_IT(&htim1);

	/* Initialization of the LCD */
	//my_lcd_init();

/*
	while(1) {
		overlap = get_overlap();
		my_lcd_draw_digit_at_line(overlap, 2, BLACK, 4, WHITE);
	}
}
*/
