/**
 *******************************************************************************
 * @file   dot.h
 * @author: abkc67 & sadm06
 * @version: V1.0
 * @date: 29.05.2024
 * @brief This module is used to initialize dot segment of 8-Segment Display.
 *******************************************************************************
 */

#ifndef DOT_DOT_H_
#define DOT_DOT_H_

#include "stm32f4xx.h"

/* gpio ports and pins definition for dot segment on first position of 8-Segment Display */
#define ESD_PORT_POSITION GPIOD
#define ESD_PIN_POSITION_1 GPIO_PIN_14
#define ESD_PORT_DOT_SEGMENT GPIOE
#define ESD_PIN_DOT_SEGMENT GPIO_PIN_11

/* Function prototypes */
void init_dot(void);

#endif /* DOT_DOT_H_ */
