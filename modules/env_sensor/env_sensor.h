/**
 *******************************************************************************
 * @file   env_sensor.h
 * @author: abkc67 & sadm06
 * @version: V1.0
 * @date: 05.07.2024
 * @brief This module is used to initialize the i2c and to configure the environmental sensor.
 * 		  It also includes a function to retrieve sensor data.
 *******************************************************************************
 */

#ifndef ENV_SENSOR_ENV_SENSOR_H_
#define ENV_SENSOR_ENV_SENSOR_H_

#include "stm32f4xx.h"
#include <bme280/bme280.h>
#include <utils/utils.h>

/* definitions */
#define I2C_PORT GPIOB
#define I2C_PINS GPIO_PIN_6 | GPIO_PIN_7
#define DEV_ADDR BME280_I2C_ADDR_PRIM
#define I2C_CLOCK_SPEED 100000


/* Function prototypes */
void MX_I2C1_Init(void);
void env_sensor_init(void);
void env_sensor_config(void);
void get_env_sensor_data(void);

#endif /* ENV_SENSOR_ENV_SENSOR_H_ */
