/**
  ******************************************************************************
  * @file    	main.c
  * @author		abkc67 & sadm06
  * @version 	V1.0
  * @date		22.04.2024
  * @brief  	abgabe1 - joystick-ESD
  ******************************************************************************
*/


#include <esd/esd.h>
#include <joystick/joystick.h>
#include <utils/utils.h>
#include "stm32f4xx.h"

volatile int position = ESD_POSITION_1;
volatile int digit = ESD_DIGIT_0;

int main(void)
{
	HAL_Init();
	esd_init();
	joystick_init();

	while(1) {

		utils_delay_ms(250);
		esd_show_digit(digit,position);
		if(joystick_read()==JOYSTICK_PIN_UP){
			digit++;
			if(digit == 10){
				digit = ESD_DIGIT_0;
			}
			continue;
		}
		if(joystick_read()==JOYSTICK_PIN_DOWN){
			digit--;
			if(digit < 0){
				digit = ESD_DIGIT_9;
			}
			continue;
		}
		if(joystick_read()==JOYSTICK_PIN_RIGHT){
			position++;
			if(position == 4){
				position = ESD_POSITION_1;
			}
			continue;
		}
		if(joystick_read()==JOYSTICK_PIN_LEFT){
			position--;
			if(position < 0){
				position = ESD_POSITION_4;
			}
			continue;
		}

		if(joystick_read()==JOYSTICK_PIN_PRESS){
			if(digit > 0){
				int dg = digit;
				for(int i = digit; i>=0; i--){
					esd_show_digit(digit,position);
					digit--;
					utils_delay_ms(1000);
				}
				digit = dg;
				continue;
			} else {
				continue;
			}
		}
	}
}
