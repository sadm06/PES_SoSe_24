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

/*  Variable declaration for the position and digit on ESD */
volatile int position = ESD_POSITION_1;
volatile int digit = ESD_DIGIT_0;

int main(void)
{
	HAL_Init();

	/* Initialization of the ESD */
	esd_init();
	/* Initialization of the joystick */
	joystick_init();

	while(1) {

		utils_delay_ms(250);

		/* initial value (0) on first position of ESD */
		esd_show_digit(digit,position);

		/* Read pins from joystick and increment or decrement digits and position accordingly on ESD  */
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

		/* if the joystick is pressed and the current value is greater than 0, then the counter starts */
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
