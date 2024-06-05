/**
 *******************************************************************************
 * @file   utils.c
 * @author: abkc67 & sadm06
 * @version: V1.0
 * @date: 21.04.2024
 * @brief This module is for general functions for different tasks.
  ==============================================================================
                    ##### resources used #####
  ==============================================================================
                     ##### Usage: #####
    (#) Call 'utils_delay_ms(uint32_t t)' function to delay in given ms.
    (#) Call 'utils_gpio_port_write(...)' to write given bit-Pattern in ODR of given GPIO.
    (#) Call 'utils_gpio_port_read(...)' to read the IDR of given GPIO.
  ==============================================================================
  @endverbatim
 *******************************************************************************
 */

#include <utils/utils.h>
#include <timer/timer.h>
#include "stm32f4xx.h"

#define DIVIDER 10000
#define PERIOD 10000


/**
 * @brief Delays the running programme for a given time in ms.
 * @param	t	Amount of a time in ms.
 * @rvalue None
 */
void utils_delay_ms(uint32_t t) {

	uint32_t elapsed_time = 0;
	timer1_init(DIVIDER,PERIOD);
	timer_start(TIMER_1);

	while(1){
		if(timer_get_value(TIMER_1)== 9999){
			elapsed_time += 1000;
			if(elapsed_time == t) exit();
		}
	}
	//HAL_Delay(t);
}

/**
 * @brief Simultaneously sets and resets pins on a given port.
 * @param	GPIOx	 The port on which pins are to be set or reset.
 * @param 	pattern	 The bit pattern to be stored in the output data register of the given port.
 * @rvalue  None
 */
void utils_gpio_port_write(GPIO_TypeDef* GPIOx, uint16_t pattern){
	GPIOx->ODR = pattern;
}

/**
 * @brief Reads the pins of the specified port.
 * @param	GPIOx	The port whose pins are to be read.
 * @rvalue  The bit pattern to read from the input data register of the given port.
 */
uint16_t utils_gpio_port_read(GPIO_TypeDef* GPIOx){
	return 0xFFFF & GPIOx->IDR;
}

