/**
  ******************************************************************************
  * @file    	main.c
  * @author		Florian von Zabiensky
  * @version 	V1.0
  * @date		14.03.2019
  * @brief  	Template using the LCD
  ******************************************************************************
*/


#include <esd/esd.h>
#include <utils/utils.h>
#include "stm32f4xx.h"


int main(void)
{
	esd_init();

	while(1) {
		for(int i = ESD_POSITION_1; i<=ESD_POSITION_4; i++){
			for(int j = ESD_DIGIT_9; j>=ESD_DIGIT_0; j--){
				esd_show_digit(j,i);
				utils_delay_ms(1000);
			}
		}
		for(int k = ESD_DIGIT_9; k>=ESD_DIGIT_0; k--){
			esd_show_digit(k,ESD_POSITION_ALL);
			utils_delay_ms(1000);
		}
	}
}
