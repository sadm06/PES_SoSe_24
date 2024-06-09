/**
 *******************************************************************************
 * @file    light_au.h
 * @author  abkc67 & sadm06
 * @version 09.06.2024
 * @brief This module is used to initialize timer 2 with Interrupt and user button to switch on Green-LED..
 * 		  Callback and Enable functions are implemented in stopwatch module.
 *******************************************************************************
 */

#ifndef LIGHT_AU_LIGHT_AU_H_
#define LIGHT_AU_LIGHT_AU_H_

#include "stm32f4xx.h"

/* definitions */
#define TIMER_FREQ 10000
#define TIMER2_PERIOD 5000
#define USER_BUTTON_PORT GPIOA
#define USER_BUTTON_PIN GPIO_PIN_0
#define GREEN_LED_PORT GPIOG
#define GREEN_LED_PIN GPIO_PIN_13

/* extern variables */
extern TIM_HandleTypeDef htim1_light_au;
extern volatile int secondsCounter;
extern volatile uint8_t buttonPressed;
extern volatile uint8_t stopped_light_au;
extern const uint16_t TOTAL_SECONDS;

/* Function prototypes for Button-Initialization */
void user_button_init_light_au(void);
void green_led_init(void);

/* Function prototypes for TIMER2-Interrupt */
uint16_t timer_get_value_light_au(void);
void TIM2_init_IT(void);
void StartTimer(void);
void StopTimer(void);

#endif /* LIGHT_AU_LIGHT_AU_H_ */
