/**
  ******************************************************************************
  * @file    	main.c
  * @author		abkc67 & sadm06
  * @version 	V1.0
  * @date		10.05.2024
  * @brief  	abgabe1 - LCD-Aufgaben
  ******************************************************************************
*/


#include <potis/potis.h>
#include <my_lcd/my_lcd.h>
#include <utils/utils.h>
#include "stm32f4xx.h"

/* definitions */
#define MAX_VOLT 3300
#define MAX_ADC_VALUE 4095

/* arrays for ADC value and calculated voltage */
volatile uint32_t ADC_val[2];
volatile uint32_t ADC_volt[2];

int main(void)
{
	/* Initialization of the HAL-Driver */
	HAL_Init();

	/* Initialization of the voltage dividers (Potis) and ADCs */
	potis_init();

	/* Initialization of the LCD */
	my_lcd_init();


	while(1) {
		/* gets ADC value for given voltage dividers (Potis)*/
		ADC_val[0] = potis_get_value(POTI_1);
		ADC_val[1] = potis_get_value(POTI_2);

		/* by HAL_Timeout return the function ADC_VALUE_ERROR */
		if(ADC_val[0] < ADC_VALUE_ERROR || ADC_val[1] < ADC_VALUE_ERROR ){

			/* calculates the voltage from ADC value */
			ADC_volt[0] = (ADC_val[0] * MAX_VOLT)/MAX_ADC_VALUE;
			ADC_volt[1] = (ADC_val[1] * MAX_VOLT)/MAX_ADC_VALUE;

			/* calculates the value for bargraph (1-1000) */
			uint16_t value_1 = (ADC_volt[0]*1000)/MAX_VOLT;
			uint16_t value_2 = (ADC_volt[1]*1000)/MAX_VOLT;

			/* shows voltage and bargraph on LCD */
			my_lcd_draw_digit_at_coord(ADC_volt[0], 10, 10, RED, 2, WHITE);
			my_lcd_draw_baargraph(10, 55, 200, 25, value_1, RED, WHITE);

			my_lcd_draw_digit_at_coord(ADC_volt[1], 10, 100, BLUE, 2, WHITE);
			my_lcd_draw_baargraph(10, 145, 200, 25, value_2, BLUE, WHITE);

		}
	}
}
