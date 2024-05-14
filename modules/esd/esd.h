/**
 *******************************************************************************
 * @file   esd.h
 * @author: abkc67 & sadm06
 * @version: V1.0
 * @date: 18.04.2024
 * @brief This module is for controlling 8-Segment display.
 *******************************************************************************
 */

#ifndef ESD_ESD_H_
#define ESD_ESD_H_

#include "stm32f4xx.h"

/* Digit-Type definition */
typedef enum {
	ESD_DIGIT_0,
	ESD_DIGIT_1,
	ESD_DIGIT_2,
	ESD_DIGIT_3,
	ESD_DIGIT_4,
	ESD_DIGIT_5,
	ESD_DIGIT_6,
	ESD_DIGIT_7,
	ESD_DIGIT_8,
	ESD_DIGIT_9
} esd_digit_t;

/* Position-Type definition */
typedef enum {
	ESD_POSITION_1,
	ESD_POSITION_2,
	ESD_POSITION_3,
	ESD_POSITION_4,
	ESD_POSITION_ALL
} esd_position_t;

/* Function prototypes */
void esd_init(void);
void esd_show_digit(esd_digit_t digit, esd_position_t pos);

#endif /* ESD_ESD_H_ */
