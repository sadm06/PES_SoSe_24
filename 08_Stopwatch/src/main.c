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
volatile int started = 0;
volatile int stopped = 0;
volatile int round_cnt = 0;
volatile int rounds[5][3];
volatile int i = 0;


static void TIM1_Init(void);
void init_user_button(void);
void EXTI_init(void);

int main(void) {
    HAL_Init();
    //TIM1_Init();
    init_user_button();
    EXTI_init();
    my_lcd_init();
    lcd_init();

    // Start Timer 1 im Interrupt-Modus
    //HAL_TIM_Base_Start_IT(&htim1);

    while (1) {
    	if (started == 1 && stopped == 0){
        	overlap = __HAL_TIM_GET_COUNTER(&htim1)/100;
    	}
    	my_lcd_draw_digit_at_coord(min, 30, 20, BLACK, 2, WHITE);
    	my_lcd_draw_digit_at_coord(sec, 80, 20, BLACK, 2, WHITE);
    	my_lcd_draw_digit_at_coord(overlap, 125, 20, BLACK, 1, WHITE);

    	lcd_draw_text_at_coord("-------------------------", 0, 35, BLACK, 2, WHITE);

    	if(round_cnt == 1){
    		round_cnt = 0;
        	my_lcd_draw_digit_at_coord(rounds[i-1][0], 30, (i+1)*40, BLACK, 2, WHITE);
        	my_lcd_draw_digit_at_coord(rounds[i-1][1], 80, (i+1)*40, BLACK, 2, WHITE);
        	my_lcd_draw_digit_at_coord(rounds[i-1][2], 125, (i+1)*40, BLACK, 1, WHITE);
    	}
    }
}


static void TIM1_Init(void) {
    __HAL_RCC_TIM1_CLK_ENABLE();

    htim1.Instance = TIM1;
    htim1.Init.Prescaler = (SystemCoreClock / 10000) - 1;
    htim1.Init.CounterMode = TIM_COUNTERMODE_UP;
    htim1.Init.Period = 9999;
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
        HAL_NVIC_SetPriority(TIM1_UP_TIM10_IRQn, 1, 0);
        HAL_NVIC_EnableIRQ(TIM1_UP_TIM10_IRQn);
    }
}

void EXTI_init(void) {
	HAL_NVIC_SetPriority(EXTI0_IRQn, 0, 0);
	HAL_NVIC_EnableIRQ(EXTI0_IRQn );
}



void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim) {
    if (htim->Instance == TIM1) {
    	if(sec == 60){
    		min++;
    		sec = 0;
    	} else {
    		sec++;
    	}

    }
}

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin){
	switch(GPIO_Pin){
	case GPIO_PIN_0:
		if(started == 0 && stopped == 0){
			started = 1;
			TIM1_Init();
			HAL_TIM_Base_Start_IT(&htim1);
		} else if (started == 1 && stopped == 0){
			round_cnt = 1;
			rounds[i][2] = __HAL_TIM_GET_COUNTER(&htim1)/100;
			rounds[i][0] = min;
			rounds[i][1] = sec;
			i++;
			if(i == 5){
				__HAL_TIM_DISABLE_IT(&htim1, TIM_IT_UPDATE);
				started = 0;
				stopped = 1;
			}
		}
		break;
	}
}

void init_user_button(void){
	__HAL_RCC_GPIOA_CLK_ENABLE();


	GPIO_InitTypeDef gpio_init_A;

	gpio_init_A.Pin = GPIO_PIN_0;
	gpio_init_A.Mode = GPIO_MODE_IT_RISING ;
	gpio_init_A.Pull = GPIO_NOPULL;
	gpio_init_A.Speed = GPIO_SPEED_MEDIUM;

	HAL_GPIO_Init(GPIOA, &gpio_init_A);

}


void Error_Handler(void) {
    // Fehlerbehandlungsroutine
    while(1) {
    }
}


