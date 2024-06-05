/**
 *******************************************************************************
 * @file   dot.c
 * @author: abkc67 & sadm06
 * @version: V1.0
 * @date: 29.05.2024
 * @brief This module is used to initialize the two voltage dividers (Potis,
 *        two ADCs and DMA2 for the ADCs to get the Analog-Value of voltage dividers (Potis)
 *        by using DMA-Controllers.
 ==============================================================================
                    ##### resources used #####
	GPIO: Like described in the port- and pin-map in potis_dma.h (#define POTIS_PORT*, POTI_PIN_1* ...)
  ==============================================================================
                     ##### Usage: #####
    (#) Call 'potis_init_dma_start()' function to initialize the voltage dividers (Potis),ADCs and DMA
        and to start the Conversion with DMA-Controller.
        DMA-Controller saves only one ADC_val per voltage divider(Poti) in function given array.
    (#) Call 'potis_init_dma_start_circular()' function to initialize the voltage dividers (Potis),ADCs and DMA
        and to start the Conversion with DMA-Controller in ring buffer.
        DMA-Controller saves 100 ADC_val per voltage divider(Poti) in function given array.
    (#) Call 'potis_dma_get_value(uint8_t poti_num)' to get the ADC_val for
    	the given voltage divider (Poti) from the Array.
    (#) Call 'potis_dma_get_mean_value(uint8_t poti_num)' to get the mean of 100 ADC_val for
    	the given voltage divider (Poti) from the Array.
    (#) It is used in ContinuousMode.
  ==============================================================================
  @endverbatim
 *******************************************************************************
 */
#include <dot/dot.h>
#include "stm32f4xx.h"

void init_dot(void){
	__HAL_RCC_GPIOD_CLK_ENABLE();
	__HAL_RCC_GPIOE_CLK_ENABLE();


	GPIO_InitTypeDef gpio_init_D;
	GPIO_InitTypeDef gpio_init_E;

	gpio_init_D.Pin = PIN_POSITION_1 | PIN_DOT_SEGMENT;
	gpio_init_D.Mode = GPIO_MODE_OUTPUT_PP;
	gpio_init_D.Pull = GPIO_NOPULL;
	gpio_init_D.Speed = GPIO_SPEED_MEDIUM;

	gpio_init_E.Pin = PIN_DOT_SEGMENT;
	gpio_init_E.Mode = GPIO_MODE_AF_PP;
	gpio_init_E.Alternate = GPIO_AF1_TIM1;
	gpio_init_E.Pull = GPIO_NOPULL;
	gpio_init_E.Speed = GPIO_SPEED_MEDIUM;

	HAL_GPIO_Init(PORT_POSITION, &gpio_init_D);
	HAL_GPIO_Init(PORT_DOT_SEGMENT, &gpio_init_E);

	HAL_GPIO_WritePin(GPIOD, PIN_POSITION_1 | PIN_DOT_SEGMENT, GPIO_PIN_SET);
}
