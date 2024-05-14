/**
 *******************************************************************************
 * @file   joystick.h
 * @author: abkc67 & sadm06
 * @version: V1.0
 * @date: 09.05.2024
 * @brief This module is used to control the joystick on the Waveshare board.
 *******************************************************************************
 */
#ifndef POTIS_POTIS_H_
#define POTIS_POTIS_H_

#include "stm32f4xx.h"

#define POTIS_PORT GPIOA
#define POTI_PIN_1 GPIO_PIN_6
#define POTI_PIN_2 GPIO_PIN_7
#define ADC_CHANNEL_PIN_6 ADC_CHANNEL_6
#define ADC_CHANNEL_PIN_7 ADC_CHANNEL_7

void potis_init(void);
uint32_t potis_get_value(uint8_t poti_num);

#endif /* POTIS_POTIS_H_ */
