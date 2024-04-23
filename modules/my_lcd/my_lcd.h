/*
 * my_lcd.h
 *
 *  Created on: Apr 23, 2024
 *      Author: anujc
 */

#ifndef MY_LCD_MY_LCD_H_
#define MY_LCD_MY_LCD_H_

#include <lcd/lcd.h>
#include <stdio.h>
#include <stdint.h>



void my_lcd_init(void);
void my_lcd_draw_digit_at_line(uint16_t digit, size_t num_digit, uint8_t line, uint16_t color, uint16_t size, uint16_t background_color);
void my_lcd_draw_digit_at_coord(uint16_t digit, uint16_t x, uint16_t y, uint16_t color, uint16_t size, uint16_t background_color);
void my_lcd_clear_screen();



#endif /* MY_LCD_MY_LCD_H_ */
