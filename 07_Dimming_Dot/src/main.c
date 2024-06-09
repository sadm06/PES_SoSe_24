/**
  ******************************************************************************
  * @file    	main.c
  * @author		abkc67 & sadm06
  * @version 	V1.0
  * @date		29.05.2024
  * @brief      Timer, Dimming_Dot, Delay with Timer
  ******************************************************************************
*/

#include <my_lcd/my_lcd.h>
#include <timer/timer.h>
#include <dot/dot.h>
#include <potis/potis.h>
#include <utils/utils.h>
#include "stm32f4xx.h"

/* definitions */
#define DIVIDER 500000
#define PERIOD 10000
#define PULSE 5000
#define ADC_MAX_VAL 4095

volatile uint32_t ADC_val;
volatile uint32_t pulse = 0;
volatile uint32_t counter = 0;

/* Function prototype */
uint32_t calculate_period(uint32_t ADC_Value);

int main(void)
{
	HAL_Init();

	/* Initialization of the dot-Segment, Timer in OC-Mode and POTIs (Task: Timer,5) */
	/* to prevent the blink effect, 500000 is used as frequency. So that eye can not recognize the blink effect. */
	init_dot();
	timer1_ocu_init(DIVIDER,PERIOD,PULSE);
	potis_init();

	/* Initialization of the LCD */
	my_lcd_init();


	while(1) {

		/* sets pulse of dot-Segment to change the brightness (Task: Timer,5) */
		ADC_val = potis_get_value(POTI_1);
		pulse = calculate_period(ADC_val);
		timer_set_compare(TIMER_1, pulse);


		/* new utils_delay_ms() function with timer (from 1ms to 6,5s) (Task: Timer,7) */
		//my_lcd_draw_digit_at_line(counter, 2, BLACK, 4, WHITE);
		//utils_delay_ms(1000);
		//counter++;

	}
}

/**
 * @brief Calculates the compare/pulse according to ADC_Value of Poti.
 * @param ADC_Value The Value from the Poti
 * @rvalue pulse Calculated pulse Value
 */

uint32_t calculate_period(uint32_t ADC_Value){
	uint32_t pulse = 0;

	pulse = (ADC_Value/(ADC_MAX_VAL/100))*100;

	return pulse;
}
