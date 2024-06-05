/**
 *******************************************************************************
 * @file   dot.h
 * @author: abkc67 & sadm06
 * @version: V1.0
 * @date: 29.05.2024
 * @brief This module is used to initialize the two voltage dividers (Potis,
 *        two ADCs and DMA2 for the ADCs to get the Analog-Value of voltage dividers (Potis)
 *        by using DMA-Controllers.
 *******************************************************************************
 */

#ifndef DOT_DOT_H_
#define DOT_DOT_H_

#include "stm32f4xx.h"

#define PORT_POSITION GPIOD
#define PIN_POSITION_1 GPIO_PIN_14
#define PORT_DOT_SEGMENT GPIOE
#define PIN_DOT_SEGMENT GPIO_PIN_11

void init_dot(void);




#endif /* DOT_DOT_H_ */
