/*
 * my_lcd.c
 *
 *  Created on: Apr 23, 2024
 *      Author: anujc
 */



#include <lcd/lcd.h>
#include <my_lcd/my_lcd.h>
#include <stdio.h>


void my_lcd_init(void) {

	lcd_init();

}

void my_lcd_draw_digit_at_line(uint16_t digit, size_t num_digit, uint8_t line, uint16_t color, uint16_t size, uint16_t background_color){


	char buff[64];
	snprintf(buff, num_digit, "%d", digit);
	lcd_draw_text_at_line(buff, line, color, size, background_color);

}

void my_lcd_clear_screen(){
	lcd_fill_screen(WHITE);
}

