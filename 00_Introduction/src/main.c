/**
  ******************************************************************************
  * @file    	main.c
  * @author		abkc67 & sadm06
  * @version 	V1.0
  * @date		18.04.2024
  * @brief  	abgabe1 - LED Configuration
  ******************************************************************************
*/


#include <lcd/lcd.h>
#include "stm32f4xx.h"


int main(void)
{

	/* Activation of Clock for Port-G */
	__HAL_RCC_GPIOG_CLK_ENABLE();

	/* Initialization of Green and Red LEDs */
	GPIO_InitTypeDef gpio_init_green;
	GPIO_InitTypeDef gpio_init_red;

	/* Configuration of Green and Red LEDs */
	gpio_init_green.Pin = GPIO_PIN_13;
	gpio_init_green.Mode = GPIO_MODE_OUTPUT_PP;
	gpio_init_green.Pull = GPIO_NOPULL;
	gpio_init_green.Speed = GPIO_SPEED_MEDIUM;

	gpio_init_red.Pin = GPIO_PIN_14;
	gpio_init_red.Mode = GPIO_MODE_OUTPUT_PP;
	gpio_init_red.Pull = GPIO_NOPULL;
	gpio_init_red.Speed = GPIO_SPEED_MEDIUM;

	/* Initialization of Ports */
	HAL_GPIO_Init(GPIOG, &gpio_init_green);
	HAL_GPIO_Init(GPIOG, &gpio_init_red);

	/* Activation of Green LED */
	HAL_GPIO_WritePin(GPIOG, GPIO_PIN_13, GPIO_PIN_SET);

	/* Activation of both LEDs */
	//HAL_GPIO_WritePin(GPIOG, GPIO_PIN_13 | GPIO_PIN_14, GPIO_PIN_SET);

	/* Deactivate of Red LED */
	//HAL_GPIO_WritePin(GPIOG, GPIO_PIN_14, GPIO_PIN_RESET);

	/* Deactivate of both LEDs */
	//HAL_GPIO_WritePin(GPIOG, GPIO_PIN_13 | GPIO_PIN_14, GPIO_PIN_RESET);

	/* LED on-off Toggle */
	HAL_GPIO_TogglePin(GPIOG, GPIO_PIN_13 | GPIO_PIN_14);
	HAL_GPIO_TogglePin(GPIOG, GPIO_PIN_13 | GPIO_PIN_14);
	HAL_GPIO_TogglePin(GPIOG, GPIO_PIN_13 | GPIO_PIN_14);

	HAL_GPIO_TogglePin(GPIOG, GPIO_PIN_13 | GPIO_PIN_14);
	HAL_GPIO_TogglePin(GPIOG, GPIO_PIN_13 | GPIO_PIN_14);
	HAL_GPIO_TogglePin(GPIOG, GPIO_PIN_13 | GPIO_PIN_14);

	HAL_GPIO_TogglePin(GPIOG, GPIO_PIN_13 | GPIO_PIN_14);
	HAL_GPIO_TogglePin(GPIOG, GPIO_PIN_13 | GPIO_PIN_14);
	HAL_GPIO_TogglePin(GPIOG, GPIO_PIN_13 | GPIO_PIN_14);




	// HAL_Init();

	/* Initialization of the LCD */
	// lcd_init();

	/* Draw text to LCD */
	// lcd_draw_text_at_line("   Hello World!", 4, RED, 2, WHITE);
	// lcd_draw_text_at_line("    Welcome to", 6, GREEN, 2, WHITE);
	// lcd_draw_text_at_line("       PES", 8, BLUE, 2, WHITE);

	while(1) {

	}
}
