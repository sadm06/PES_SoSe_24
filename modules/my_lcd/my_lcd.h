/**
 *******************************************************************************
 * @file   my_lcd.h
 * @author: abkc67 & sadm06
 * @version: 1.0
 * @date: 23.04.2024
 * @brief This module is an interfact to the lcd library.
 *******************************************************************************
 */


#ifndef MY_LCD_MY_LCD_H_
#define MY_LCD_MY_LCD_H_

#include <lcd/lcd.h>
#include <stdio.h>
#include <stdint.h>


/* Function prototypes */
void my_lcd_init(void);
void my_lcd_draw_digit_at_line(uint32_t number, uint8_t line, uint16_t color, uint16_t size, uint16_t background_color);
void my_lcd_draw_digit_at_coord(uint16_t number, uint16_t x, uint16_t y, uint16_t color, uint16_t size, uint16_t background_color);
void my_lcd_draw_baargraph(uint16_t X, uint16_t Y, uint16_t width, uint16_t height, uint16_t value, uint16_t color, uint16_t bgcolor );
void my_lcd_clear_screen(void);
void my_lcd_draw_cross(uint16_t center_x, uint16_t center_y, uint16_t size, uint16_t color);


#endif /* MY_LCD_MY_LCD_H_ */
