/**
  ******************************************************************************
  * @file    	main.c
  * @author		abkc67 & sadm06
  * @version 	V1.0
  * @date		18.04.2024
  * @brief  	abgabe1 - ESD-Counter
  ******************************************************************************
*/



#include <esd/esd.h>
#include <utils/utils.h>
#include "stm32f4xx.h"


int main(void)
{
	HAL_Init();

	/* Initialization of the ESD */
	esd_init();

	while(1) {
		/* Countdown from the first position to the last position */
		for(int i = ESD_POSITION_1; i<=ESD_POSITION_4; i++){
			for(int j = ESD_DIGIT_9; j>=ESD_DIGIT_0; j--){
				esd_show_digit(j,i);
				utils_delay_ms(1000);
			}
		}
		/* Countdown at all positions */
		for(int k = ESD_DIGIT_9; k>=ESD_DIGIT_0; k--){
			esd_show_digit(k,ESD_POSITION_ALL);
			utils_delay_ms(1000);
		}
	}
}
