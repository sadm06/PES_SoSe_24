/**
  ******************************************************************************
  * @file    	main.c
  * @author		abkc67 & sadm06
  * @version 	V1.0
  * @date		23.04.2024
  * @brief  	abgabe1 - LCD-Aufgaben
  ******************************************************************************
*/



#include <my_lcd/my_lcd.h>
#include <utils/utils.h>
#include <stdbool.h>

#include "stm32f4xx.h"

/*  Variable declaration for the counter value */
volatile int counter = 1000;

/* declaration of check flags for display clear and cross*/
volatile bool clr_flag = true;
volatile bool cross_change = false;

/* Variable declaration for the bar indicator and cross-position */
volatile uint16_t value = 100;
volatile uint16_t x = 10;
volatile uint16_t y = 10;


int main(void)
{
	HAL_Init();

	/* Initialization of the LCD */
	my_lcd_init();


	while(1) {

		/* Counter & Counter with Bar */

//		if(counter<10 && clr_flag) {
//			clr_flag = false;
//			my_lcd_clear_screen();
//		}
//
//		//my_lcd_draw_digit_at_line(counter,2, BLACK, 8, WHITE);
//		/* drawing bar indicator */
//		my_lcd_draw_baargraph(10, 35, 220, 25, value, BLACK, RED );
//		value -=100;
//		/* count down at given position */
//		my_lcd_draw_digit_at_coord(counter,110,120, BLACK, 5, WHITE);
//		counter--;
//		utils_delay_ms(1000);
//		/* stop by end of count down*/
//		if(counter<1) break;


		/* Draw a Cross - 100X100 */
		/* draw pixel at a given position*/
		my_lcd_draw_cross(120, 160, 100, RED);

	}
}
