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
	HAL_Status = potis_dma_init_start_circular();//potis_dma_init_start();

	while(1) {
		if(HAL_Status != HAL_ERROR){

			ADC_val[0] = potis_dma_get_mean_value(1);//potis_dma_get_value(1);
			ADC_val[1] = potis_dma_get_mean_value(2);//potis_dma_get_value(2);
			ADC_volt[0] = (ADC_val[0] * MAX_VOLT)/MAX_ADC_VALUE;
			ADC_volt[1] = (ADC_val[1] * MAX_VOLT)/MAX_ADC_VALUE;
			uint16_t value_1 = (ADC_volt[0]*1000)/MAX_VOLT;
			uint16_t value_2 = (ADC_volt[1]*1000)/MAX_VOLT;

			my_lcd_draw_digit_at_coord(ADC_volt[0], 10, 10, RED, 2, WHITE);
			my_lcd_draw_baargraph(10, 55, 200, 25, value_1, RED, WHITE);

			my_lcd_draw_digit_at_coord(ADC_volt[1], 10, 100, BLUE, 2, WHITE);
			my_lcd_draw_baargraph(10, 145, 200, 25, value_2, BLUE, WHITE);
			utils_delay_ms(1000);
		}
	}
}
