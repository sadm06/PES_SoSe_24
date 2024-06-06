/*
 * main.c
 *
 *  Created on: Jun 6, 2024
 *      Author: duman
 */
#include "stm32f4xx_hal.h"
#include <my_lcd/my_lcd.h>
#include <lcd/lcd.h>

TIM_HandleTypeDef htim1;
volatile uint32_t overlap = 0;
volatile uint32_t sec = 0;
volatile uint32_t min = 0;

static void MX_TIM1_Init(void);

int main(void) {
    HAL_Init();
    MX_TIM1_Init();
    my_lcd_init();
    lcd_init();

    // Start Timer 1 im Interrupt-Modus
    HAL_TIM_Base_Start_IT(&htim1);

    while (1) {
    	my_lcd_draw_digit_at_coord(min, 50, 20, BLACK, 2, WHITE);
    	my_lcd_draw_digit_at_coord(sec, 50, 40, BLACK, 2, WHITE);
    	my_lcd_draw_digit_at_coord(overlap, 50, 60, BLACK, 2, WHITE);
    }
}


static void MX_TIM1_Init(void) {
    __HAL_RCC_TIM1_CLK_ENABLE();

    htim1.Instance = TIM1;
    htim1.Init.Prescaler = 10000;
    htim1.Init.CounterMode = TIM_COUNTERMODE_UP;
    htim1.Init.Period = 99;
    htim1.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    htim1.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
    if (HAL_TIM_Base_Init(&htim1) != HAL_OK) {
        // Initialisierungsfehler
        Error_Handler();
    }

    // Start Timer 1 im Interrupt-Modus
    if (HAL_TIM_Base_Start_IT(&htim1) != HAL_OK) {
        // Fehler beim Starten des Timers im Interrupt-Modus
        Error_Handler();
    }
}

void HAL_TIM_Base_MspInit(TIM_HandleTypeDef *htim) {
    if (htim->Instance == TIM1) {
        // Timer 1 NVIC Konfiguration
        HAL_NVIC_SetPriority(TIM1_UP_TIM10_IRQn, 0, 0);
        HAL_NVIC_EnableIRQ(TIM1_UP_TIM10_IRQn);
    }
}


void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim) {
    if (htim->Instance == TIM1) {
    	if(overlap == 100){
    		sec++;
    		overlap = 0;
    	} else {
    		overlap++;
    	}
    	if(sec==60){
    		min++;
    		sec = 0;
    	}
    }
}

void Error_Handler(void) {
    // Fehlerbehandlungsroutine
    while(1) {
    }
}


