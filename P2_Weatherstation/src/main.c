/**
  ******************************************************************************
  * @file    	main.c
  * @author		abkc67 & sadm06
  * @version 	V1.0
  * @date		05.07.2024
  * @brief      Project-2 / Weather Station
  ******************************************************************************
*/

#include <env_sensor/env_sensor.h>
#include <my_lcd/my_lcd.h>
#include "stm32f4xx.h"


int main(void)
{

	HAL_Init();

	/* initializes I2C1-Periphery */
	MX_I2C1_Init();

	/* initializes and configures env_sensor */
	env_sensor_init();
	env_sensor_config();

	/* initializes LCD */
    my_lcd_init();

	while(1) {

		/* retrieves sensor data and shows on display */
		get_env_sensor_data();
		//HAL_Delay(1000);
	}
}
