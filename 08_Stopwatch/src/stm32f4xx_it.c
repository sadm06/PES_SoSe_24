/**
  ******************************************************************************
  * @file    stm32f4xx_it.c
  * @author  Ac6
  * @version V1.0
  * @date    02-Feb-2015
  * @brief   Default Interrupt Service Routines.
  ******************************************************************************
*/

/* Includes ------------------------------------------------------------------*/
#include "stm32f4xx_hal.h"
#include "stm32f4xx.h"
#ifdef USE_RTOS_SYSTICK
#include <cmsis_os.h>
#endif
#include "stm32f4xx_it.h"

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/
/* Private variables ---------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------*/
/* Private functions ---------------------------------------------------------*/
extern TIM_HandleTypeDef htim1;
/******************************************************************************/
/*            	  	    Processor Exceptions Handlers                         */
/******************************************************************************/

/**
  * @brief  This function handles SysTick Handler, but only if no RTOS defines it.
  * @param  None
  * @retval None
  */
void SysTick_Handler(void)
{
	HAL_IncTick();
	HAL_SYSTICK_IRQHandler();
#ifdef USE_RTOS_SYSTICK
	osSystickHandler();
#endif
}

/* Interrupt Handler for the Timer1 - Update Interrupt */
void TIM1_UP_TIM10_IRQHandler (void)
{
	HAL_TIM_IRQHandler(&htim1);
}


/* Interrupt Handler for EXTI0 (UserButton) */
void EXTI0_IRQHandler (void)
{
	EXTI_HandleTypeDef hexti;
	HAL_EXTI_GetHandle(&hexti, EXTI_LINE_0);
	if(HAL_EXTI_GetPending(&hexti, EXTI_TRIGGER_RISING))
	{
	HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_0);
	}
}



