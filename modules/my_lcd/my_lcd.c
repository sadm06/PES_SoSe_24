/**
 *******************************************************************************
 * @file   my_lcd.h
 * @author: abkc67 & sadm06
 * @version: 1.0
 * @date: 23.04.2024
 * @brief This module is an interfact to the lcd library.
  ==============================================================================
                    ##### resources used #####

  ==============================================================================
                     ##### Usage: #####
    (#) Call 'my_lcd_init()' function to initialize the module.
    (#) Call 'my_lcd_draw_digit_at_line(...)' to show given digit on LCD in given line.
    (#) Call 'my_lcd_draw_digit_at_coord(...)' to show given digit on LCD at given position.
    (#) Call 'my_lcd_draw_baargraph(...)' to draw a rectangle given digit on LCD at given position.
    (#) Call 'my_lcd_clear_screen()' to clear LCD.
    (#) Call 'my_lcd_draw_cross(...)' to draw a cross on LCD
  ==============================================================================
  @endverbatim
 *******************************************************************************
 */


#include <lcd/lcd.h>
#include <my_lcd/my_lcd.h>
#include <stdio.h>


/**
 * @brief Initializes the LCD
 * @param None
 * @rvalue None
 */
void my_lcd_init(void) {
	lcd_init();
}

/**
 * @brief 	Draws a number as text at a given line.
 * @param	number		The number to draw
 * @param 	num_digit 	The number of digits
 * @param 	line		The line on the screen
 * @param	color		The text color
 * @param	size		The text size
 * @param	background_color	The background color
 * @rvalue 	None
 * @note				In the function, the required size is determined by snprintf,
 * 						so that only buffers of the required size are created.
 */
void my_lcd_draw_digit_at_line(uint32_t number, uint8_t line, uint16_t color, uint16_t size, uint16_t background_color){
	int required_size = snprintf(NULL, 0, "%lu", number);
	char buff[required_size+1];
	sprintf(buff, "%5lu", number);
	lcd_draw_text_at_line(buff, line, color, size, background_color);
}

/**
 * @brief 	Draws a number as text at a given position.
 * @param	number		The number to draw
 * @param 	num_digit 	The number of digits
 * @param 	x			The x coordinate on the screen
 * @param	y			The y coordinate on the screen
 * @param	color		The text color
 * @param	size		The text size
 * @param	background_color	The background color
 * @rvalue None
 * @note				In the function, the required size is determined by snprintf,
 * 						so that only buffers of the required size are created.
 */
void my_lcd_draw_digit_at_coord(uint16_t number, uint16_t x, uint16_t y, uint16_t color, uint16_t size, uint16_t background_color){
	int required_size = snprintf(NULL, 0, "%d", number);
	char buff[required_size+1];
	sprintf(buff, "%4d", number);
	lcd_draw_text_at_coord(buff, x, y, color, size, background_color);
}

/**
 * @brief 			Draws a horizontal rectangle to the screen.
 * @param x			The x coordinate of the left-down corner
 * @param y			The y coordinate of the left-down corner
 * @param width		The width of the rectangle
 * @param height	The height of the rectangle
 * @param value		The proportion of rectangle filled with color (1-1000)
 * @param color		The color of the rectangle
 * @param bgcolor	The color with which the other part of the rectangle is filled
 * @rvalue None
 * @note 			If the width is smaller than the height, these are swapped.
 * 					If the upper left corner is smaller than 0, it is taken as 0
 */
void my_lcd_draw_baargraph(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint16_t value, uint16_t color, uint16_t bgcolor ){
	uint16_t w_h;
	if(width<height){
		w_h = height;
		height = width;
		width = w_h;
	}
	uint16_t y_1 = y-height;
	if((y-height)<0) y_1 = 0;
	uint16_t width_1 = (uint16_t)width*value/1000;
	uint16_t width_2 = width-width_1;
	uint16_t x_2 = x + width_1;

	ILI9341_Draw_Filled_Rectangle_Coord(x, y_1, x_2, y, color);
	ILI9341_Draw_Filled_Rectangle_Coord(x_2, y_1, x_2+width_2, y, bgcolor);
}

/**
 * @brief Fills the screen with a WHITE color. So clears all.
 * @param None
 * @rvalue None
 */
void my_lcd_clear_screen(void){
	lcd_fill_screen(WHITE);
}



/**
 * @brief 			Draws a horizontal line and vertical line to show the cross.
 * @param center_x  The center coordinate of cross on x axis
 * @param center_y  The center coordinate of cross on y axis
 * @param size	    The size of cross in pixel
 * @param color		The color of the cross
 * @rvalue          None
 * @note            center_x and center_y must be at least half of the size
 */

void my_lcd_draw_cross(uint16_t center_x, uint16_t center_y, uint16_t size, uint16_t color) {

	//  horizontal line
    for (int i = center_x - size / 2; i <= center_x + size / 2; i++) {
        lcd_draw_pixel(i, center_y, color);
    }

    //  vertical line
    for (int j = center_y - size / 2; j <= center_y + size / 2; j++) {
        lcd_draw_pixel(center_x, j, color);
    }
}


