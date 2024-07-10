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

#define DIVIDER_ms 10000
#define DIVIDER_us 1000000


/**
 * @brief Delays the running program for a given time in ms.
 * @param	t	Amount of a time in ms.
 * @rvalue 	None
 * @note	Because of the size(16bit) of ARR(Auto Reload Register)
 * 			it is only 1ms to 6500ms delay possible. (Period of Timer can be max. 65535)
 */
void utils_delay_ms(uint32_t t) {

	timer1_init(DIVIDER_ms,(t*10));
	timer_start(TIMER_1);

	while(timer_get_value(TIMER_1) < (t*10)){

	}

}

/**
 * @brief Delays the running program for a given time in us.
 * @param	us	Amount of a time in us.
 * @rvalue 	None
 */
void utils_delay_us(uint32_t us) {

    uint32_t start = DWT->CYCCNT;
    uint32_t ticks = us * (HAL_RCC_GetHCLKFreq() / 1000000);
    while ((DWT->CYCCNT - start) < ticks);
}

/**
 * @brief  Initializes the Data Watchpoint and Trace (DWT) unit.
 *
 * This function enables the cycle counter of the DWT unit. The cycle counter
 * can be used for precise timing measurements. The function checks if the
 * DWT unit is available and enables it if necessary, then resets and starts
 * the cycle counter.
 *
 * @param  None
 * @retval None
 */
void DWT_Init(void) {
    // Prüfen, ob DWT vorhanden ist und freigeben
    if (!(CoreDebug->DEMCR & CoreDebug_DEMCR_TRCENA_Msk)) {
        CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
    }
    // Zähler zurücksetzen
    DWT->CYCCNT = 0;
    // Zähler aktivieren
    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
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

