/**
  ******************************************************************************
  * @file    	main.c
  * @author		Florian von Zabiensky
  * @version 	V1.0
  * @date		14.03.2019
  * @brief  	Template using the LCD
  ******************************************************************************
*/


#include <my_lcd/my_lcd.h>
#include <utils/utils.h>

#include "stm32f4xx.h"

volatile int counter = 10;
int num_digit;

int main(void)
{
	HAL_Init();

	/* Initialization of the LCD */
	my_lcd_init();

	/* Draw text to LCD */

	while(1) {

		if(counter<10) num_digit=2;
		if(counter>9 && counter<100) num_digit=3;
		my_lcd_clear_screen();
		my_lcd_draw_digit_at_line(counter,num_digit,4, BLACK, 2, WHITE);
		counter--;
		utils_delay_ms(1000);

		if(counter<0) break;
	}
}
