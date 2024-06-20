/**
  ******************************************************************************
  * @file    	main.c
  * @author		abkc67 & sadm06
  * @version 	V1.0
  * @date		29.05.2024
  * @brief      abgabe3 / Timer, Dimming_Dot, Delay with Timer, Extra Task (Treppenhausautomaten)
  ******************************************************************************
*/

#include <my_lcd/my_lcd.h>
#include <timer/timer.h>
#include <dot/dot.h>
#include <potis/potis.h>
#include <utils/utils.h>
#include <light_au/light_au.h>
#include "stm32f4xx.h"

/* definitions */
#define DIVIDER 500000
#define PERIOD 10000
#define PULSE 5000
#define ADC_MAX_VAL 4095

volatile uint32_t ADC_val;
volatile uint32_t pulse = 0;
volatile uint32_t counter = 0;
uint16_t time = 0;

/* Function prototype */
uint32_t calculate_period(uint32_t ADC_Value);

int main(void)
{
	HAL_Init();

	/* Initialization of user button, green led and Timer2 with Interrupt (Task: Timer(Extra),8)*/
	user_button_init_light_au();
	green_led_init();
	TIM2_init_IT();

	/* Initialization of the dot-Segment, Timer in OC-Mode and POTIs (Task: Timer,5) */
	/* to prevent the blink effect, 500000 is used as frequency. So that eye can not recognize the blink effect. */
	//init_dot();
	//timer1_ocu_init(DIVIDER,PERIOD,PULSE);
	//potis_init();

	/* Initialization of the LCD */
	my_lcd_init();


	while(1) {


		/* Extra-Task Timer-8: Treppenhausautomaten*/

		time = timer_get_value_light_au();
		my_lcd_draw_digit_at_line(time, 2, BLACK, 2, WHITE);

		my_lcd_draw_digit_at_line(secondsCounter, 4, BLACK, 2, WHITE);
		if (HAL_GPIO_ReadPin(USER_BUTTON_PORT, USER_BUTTON_PIN) == GPIO_PIN_SET && buttonPressed == 0)
		{
		    buttonPressed = 1; // Verhindern mehrfaches Erkennen
		    secondsCounter = 0;
		    stopped_light_au = 0;
		    StartTimer();
		    // Licht einschalten
		    HAL_GPIO_WritePin(GREEN_LED_PORT, GREEN_LED_PIN, GPIO_PIN_SET);
		 }
		 else if (HAL_GPIO_ReadPin(USER_BUTTON_PORT, USER_BUTTON_PIN) == GPIO_PIN_RESET && stopped_light_au == 1)
		 {
		    buttonPressed = 0; // Reset Button State
		 }

		/* sets pulse of dot-Segment to change the brightness (Task: Timer,5) */
		/*
		ADC_val = potis_get_value(POTI_1);
		pulse = calculate_period(ADC_val);
		timer_set_compare(TIMER_1, pulse);
		 */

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
