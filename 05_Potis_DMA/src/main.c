/**
  ******************************************************************************
  * @file    	main.c
  * @author		abkc67 & sadm06
  * @version 	V1.0
  * @date		13.05.2024
  * @brief  	abgabe1 - LCD-Aufgaben
  ******************************************************************************
*/


#include <potis_dma/potis_dma.h>
#include <my_lcd/my_lcd.h>
#include <utils/utils.h>
#include "stm32f4xx.h"

#define MAX_VOLT 3300
#define MAX_ADC_VALUE 4095

HAL_StatusTypeDef HAL_Status;
uint32_t ADC_val[2];
uint32_t ADC_volt[2];


int main(void)
{
	HAL_Init();

	/* Initialization of the LCD */
	my_lcd_init();

	/* Initialization and start of the Potis_dma */
	HAL_Status = potis_dma_init_start_circular();
	//HAL_Status = potis_dma_init_start();

	while(1) {
		if(HAL_Status != HAL_ERROR){

			/* gets ADC value/mean ADC value for given voltage dividers (Potis)*/
			ADC_val[0] = potis_dma_get_mean_value(POTI_1);
			//ADC_val[0] = potis_dma_get_value(POTI_1);
			ADC_val[1] = potis_dma_get_mean_value(POTI_2);
			//ADC_val[1] = potis_dma_get_value(POTI_2);

			/* by giving poti_num different from POTI_1 or POTI_2 returns the function ADC_VALUE_ERROR */
			if(ADC_val[0] != ADC_VALUE_ERROR || ADC_val[1] != ADC_VALUE_ERROR ){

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
}
