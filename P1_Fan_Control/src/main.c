/**
  ******************************************************************************
  * @file    	main.c
  * @author		abkc67 & sadm06
  * @version 	V1.0
  * @date		18.06.2024
  * @brief      Project-1 / Fan-Controlling
  ******************************************************************************
*/

/* Includes */
#include <fan/fan.h>
#include <interrupts/interrupts.h>
#include <timer/timer.h>
#include <my_lcd/my_lcd.h>
#include <lcd/lcd.h>
#include <potis_dma/potis_dma.h>
#include "stm32f4xx.h"

/* Definitions */
#define TIMER9_FREQ 2500000
#define PERIOD_T9 100
#define PULSE 99
#define DELAY 1000
#define TIMER1_FREQ 50000
#define PERIOD_T1 50000


/* Variables */
volatile uint32_t ADC_val;
uint32_t last_time = 0;
uint32_t current_time = 0;

int main(void)
{
	HAL_Init();

	/* initializes PWM-pin for fan */
	fan_pwm_port_init();

	/* initializes Timer-9 with given Frequency, Period and Compare Value for PWM */
	timer9_ocu_init(TIMER9_FREQ,PERIOD_T9,PULSE);
	timer1_init(TIMER1_FREQ,PERIOD_T1);
	timer_start(TIMER_1);

	/* Delay until fan completely initialized with given pulse */
	HAL_Delay(DELAY);

	/* initializes Tacho-pin for fan and enables Interrupt */
	fan_tacho_port_init();
	fan_tacho_EXTI_init();

	/* initializes POTI with DMA to get ADC_Value */
	potis_dma_init_start_circular();

	/* Initialization of the LCD */
	my_lcd_init();
	lcd_init();

	/* First Ta*/
	last_time = HAL_GetTick();
	while(1) {

		/* gets ADC_Val */
		ADC_val = potis_dma_get_mean_value(POTI_1);
		/* Calculates Setpoint for Fan-Controlling with given ADC_Val */
		fan_controller_setpoint = calculate_setpoint(ADC_val);

		/* Shows on display "should" and "is" Value of RPM */
		lcd_draw_text_at_line("Sollwert", 6, BLACK, 2, WHITE);
		my_lcd_draw_digit_at_line((uint32_t)fan_controller_setpoint, 8, BLACK, 2, WHITE);
		lcd_draw_text_at_line("Istwert", 10, BLACK, 2, WHITE);
		my_lcd_draw_digit_at_line(fan_rpm, 12, BLACK, 2, WHITE);

		/* Get Ta */
		current_time = HAL_GetTick();
		Ta = (float)(current_time - last_time) / 1000.0;
		last_time = current_time;

		/* Controlling with PI-Controller */
		PI_Controller((float)fan_rpm);
	}
}


