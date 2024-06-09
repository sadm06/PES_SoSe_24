/**
  ******************************************************************************
  * @file    	main.c
  * @author		abkc67 & sadm06
  * @version 	V1.0
  * @date		05.06.2024
  * @brief      abgabe3 - NVIC
  ******************************************************************************
*/

#include "stm32f4xx_hal.h"
#include <my_lcd/my_lcd.h>
#include <lcd/lcd.h>
#include <stopwatch/stopwatch.h>


int main(void) {
    HAL_Init();

    /* initialises user button and external interrupt of user button */
    user_button_init();
    user_button_EXTI_init();

    /* LCD initialization */
    my_lcd_init();
    lcd_init();

    while (1) {
    	/* gets current value of timer */
    	if (started == 1 && stopped == 0){
        	overlap = __HAL_TIM_GET_COUNTER(&htim1)/100;
    	}
    	/* timer */
    	my_lcd_draw_digit_at_coord(min, 30, 20, BLACK, 2, WHITE);
    	my_lcd_draw_digit_at_coord(sec, 80, 20, BLACK, 2, WHITE);
    	my_lcd_draw_digit_at_coord(overlap, 125, 20, BLACK, 1, WHITE);

    	lcd_draw_text_at_coord("-------------------------", 0, 35, BLACK, 2, WHITE);

    	/* if button pressed, shows on display*/
    	if(round_cnt == 1){
    		round_cnt = 0;
        	my_lcd_draw_digit_at_coord(rounds[i-1][0], 30, (i+1)*40, BLACK, 2, WHITE);
        	my_lcd_draw_digit_at_coord(rounds[i-1][1], 80, (i+1)*40, BLACK, 2, WHITE);
        	my_lcd_draw_digit_at_coord(rounds[i-1][2], 125, (i+1)*40, BLACK, 1, WHITE);
    	}
    }
}
