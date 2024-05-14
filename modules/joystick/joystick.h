/**
 *******************************************************************************
 * @file   joystick.h
 * @author: abkc67 & sadm06
 * @version: V1.0
 * @date: 22.04.2024
 * @brief This module is used to control the joystick on the Waveshare board.
 *******************************************************************************
 */

#ifndef JOYSTICK_JOYSTICK_H_
#define JOYSTICK_JOYSTICK_H_

#include "stm32f4xx.h"

/* gpio port and pins definition for joystick */

#define JOYSTICK_PORT GPIOG
#define JOYSTICK_PIN_RIGHT GPIO_PIN_10
#define JOYSTICK_PIN_LEFT GPIO_PIN_9
#define JOYSTICK_PIN_UP GPIO_PIN_11
#define JOYSTICK_PIN_DOWN GPIO_PIN_6
#define JOYSTICK_PIN_PRESS GPIO_PIN_12
#define JOYSTICK_PIN_ALL (JOYSTICK_PIN_RIGHT | JOYSTICK_PIN_LEFT | JOYSTICK_PIN_UP | JOYSTICK_PIN_DOWN | JOYSTICK_PIN_PRESS)

/* Function prototypes */

void joystick_init(void);
uint16_t joystick_read(void);

#endif /* JOYSTICK_JOYSTICK_H_ */
