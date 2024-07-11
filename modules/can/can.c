/**
 *******************************************************************************
 * @file   env_sensor.c
 * @author: abkc67 & sadm06
 * @version: V1.0
 * @date: 05.07.2024
 * @brief This module is used to initialize the CAN and to implement functions to get and
 * 		  to send data over CAN.
  ==============================================================================
                    ##### resources used #####
  ==============================================================================
                     ##### Usage: #####
    (#)
  ==============================================================================
  @endverbatim
 *******************************************************************************
 */

#include "stm32f4xx.h"
#include <can/can.h>

CAN_HandleTypeDef hcan1;

void MX_CAN1_Init(void) {
    hcan1.Instance = CAN1;
    hcan1.Init.Prescaler = 21;  // 125 kBit/s
    hcan1.Init.Mode = CAN_MODE_LOOPBACK;  // Loopback Modus aktivieren
    hcan1.Init.SyncJumpWidth = CAN_SJW_1TQ;
    hcan1.Init.TimeSeg1 = CAN_BS1_13TQ;
    hcan1.Init.TimeSeg2 = CAN_BS2_2TQ;
    hcan1.Init.TimeTriggeredMode = DISABLE;
    hcan1.Init.AutoBusOff = DISABLE;
    hcan1.Init.AutoWakeUp = DISABLE;
    hcan1.Init.AutoRetransmission = ENABLE;
    hcan1.Init.ReceiveFifoLocked = DISABLE;
    hcan1.Init.TransmitFifoPriority = DISABLE;

    HAL_CAN_Init(&hcan1);

    CAN_Filter_Config();
}

void CAN_Filter_Config(void) {
    CAN_FilterTypeDef CAN_filter_config;

    CAN_filter_config.FilterBank = 0;
    CAN_filter_config.FilterMode = CAN_FILTERMODE_IDMASK;
    CAN_filter_config.FilterScale = CAN_FILTERSCALE_32BIT;
    CAN_filter_config.FilterIdHigh = 0x0000;
    CAN_filter_config.FilterIdLow = 0x0000;
    CAN_filter_config.FilterMaskIdHigh = 0x0000;
    CAN_filter_config.FilterMaskIdLow = 0x0000;
    CAN_filter_config.FilterFIFOAssignment = CAN_RX_FIFO0;
    CAN_filter_config.FilterActivation = ENABLE;
    CAN_filter_config.SlaveStartFilterBank = 14;

    HAL_CAN_ConfigFilter(&hcan1, &CAN_filter_config);
}



