/**
  ******************************************************************************
  * @file    	main.c
  * @author		abkc67 & sadm06
  * @version 	V1.0
  * @date		29.05.2024
  * @brief
  ******************************************************************************
*/

#include <my_lcd/my_lcd.h>
#include <timer/timer.h>
#include <dot/dot.h>
#include <potis/potis.h>
#include <utils/utils.h>
#include "stm32f4xx.h"

#define DIVIDER 500000
#define PERIOD 10000
#define PULSE 5000
#define ADC_MAX_VAL 4095

volatile uint32_t ADC_val;
volatile uint32_t pulse = 0;
volatile uint32_t counter = 0;

uint32_t calculate_period(uint32_t ADC_Value){
	uint32_t pulse = 0;

	pulse = (ADC_Value/(ADC_MAX_VAL/100))*100;

	return pulse;
}

int main(void)
{
	HAL_Init();

	//uint16_t brightness = 0;
	init_dot();
	timer1_ocu_init(DIVIDER,PERIOD,PULSE);
	potis_init();

	/* Initialization of the LCD */
	my_lcd_init();
	/* Draw text to LCD */


	while(1) {

		//ADC_val = potis_get_value(POTI_1);
		//pulse = calculate_period(ADC_val);
		//timer_set_compare(TIMER_1, pulse);
		my_lcd_draw_digit_at_line(counter, 2, BLACK, 4, WHITE);
		utils_delay_ms(10000);
		counter++;


	}
}
