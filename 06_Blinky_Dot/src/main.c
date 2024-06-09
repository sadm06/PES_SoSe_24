/**
  ******************************************************************************
  * @file    	main.c
  * @author		abkc67 & sadm06
  * @version 	V1.0
  * @date		29.05.2024
  * @brief		abgabe3 - Timer, Blinky_Dot
  ******************************************************************************
*/


#include <my_lcd/my_lcd.h>
#include <timer/timer.h>
#include <dot/dot.h>
#include <potis/potis.h>
#include "stm32f4xx.h"

/* definitions */
#define MIN_DIVIDER 10000
#define MAX_DIVIDER 100000
#define ADC_MAX_VAL 4095
#define PERIOD 10000
#define PULSE 5000

volatile uint32_t ADC_val;
volatile uint32_t divider;

/* Function prototype */
uint32_t calculate_prescaler(uint32_t ADC_Value);

int main(void)
{
	HAL_Init();

	/* Initialization of the dot-Segment, Timer in OC-Mode and POTIs (Task: Timer,3)*/
	init_dot();
	timer1_ocu_init(MIN_DIVIDER,PERIOD,PULSE);
	potis_init();

	/* Initialization of the LCD */
	my_lcd_init();

	/* Initialization of the Timer1 and Timer2 in normal mode and Start of them */
	// timer1_init(MIN_DIVIDER,PERIOD);
	// timer2_init(MIN_DIVIDER,PERIOD);
	// timer_start(TIMER_1);
	// timer_start(TIMER_2);


	while(1) {

		/* gets the value from timer1 and timer2 and shows these on display (Task: Timer,2) */
		/* HAL_Delay is to see the speed of both timer better */

		//uint16_t time1 = timer_get_value(TIMER_1);
		//my_lcd_draw_digit_at_line(time1, 2, BLACK, 2, WHITE);

		//uint16_t time2 = timer_get_value(TIMER_2);
		//my_lcd_draw_digit_at_line(time2, 6, BLACK, 2, WHITE);

		//HAL_Delay(500);


		/* setting of Blink Frequency of dot-Segment between (1Hz-10Hz) (Task: Timer,4) */
		ADC_val = potis_get_value(POTI_1);
		if(ADC_val < ADC_VALUE_ERROR){
			divider = calculate_prescaler(ADC_val);
			timer_set_prescaler(TIMER_1,divider);

		}
	}
}

/**
 * @brief Calculates the Divider according to ADC_Value of Poti for the calculation of Prescaler.
 * @param ADC_Value The Value from the Poti
 * @rvalue divider Calculated divider Value
 */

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
