/**
 *******************************************************************************
 * @file   can.h
 * @author: abkc67 & sadm06
 * @version: V1.0
 * @date: 05.07.2024
 * @brief This module is used to initialize the CAN and to implement functions to get and
 * 		  to send data over CAN.
 *******************************************************************************
 */

#ifndef CAN_CAN_H_
#define CAN_CAN_H_

#include "stm32f4xx.h"

extern CAN_HandleTypeDef hcan1;

void MX_CAN1_Init(void);
void CAN_Filter_Config(void);

#endif /* CAN_CAN_H_ */
