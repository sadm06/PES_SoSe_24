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
#include "stm32f4xx.h"

#define MIN_DIVIDER 10000
#define MAX_DIVIDER 100000
#define ADC_MAX_VAL 4095
#define PERIOD 10000
#define PULSE 5000

volatile uint32_t ADC_val;
volatile uint32_t divider;

uint32_t calculate_prescaler(uint32_t ADC_Value){
	uint32_t divider = 0;
	if(ADC_Value == 0){
		divider = MIN_DIVIDER;
	} else if(ADC_Value == 4095){
		divider = MAX_DIVIDER;
	} else {
		divider = (((MAX_DIVIDER-MIN_DIVIDER)/(ADC_MAX_VAL+1))*ADC_Value)+MIN_DIVIDER;
	}

	return divider;
}

int main(void)
{
	HAL_Init();
	init_dot();
	timer1_ocu_init(MIN_DIVIDER,PERIOD,PULSE);
	potis_init();

	/* Initialization of the LCD */
	my_lcd_init();

	timer1_init(MIN_DIVIDER,PERIOD);
	timer_start(TIMER_1);
	timer2_init(20000,PERIOD);
	timer_start(TIMER_2);

	/* Draw text to LCD */

	while(1) {

		uint16_t time1 = timer_get_value(TIMER_1);
		my_lcd_draw_digit_at_line(time1, 2, BLACK, 2, WHITE);


		uint16_t time2 = timer_get_value(TIMER_2);
		my_lcd_draw_digit_at_line(time2, 6, BLACK, 2, WHITE);

		//HAL_Delay(500);
		/*
		ADC_val = potis_get_value(POTI_1);
		if(ADC_val < ADC_VALUE_ERROR){
			divider = calculate_prescaler(ADC_val);
			timer_set_prescaler(TIMER_1,divider);

		}*/
	}
}
