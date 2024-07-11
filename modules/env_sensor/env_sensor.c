/**
 *******************************************************************************
 * @file   env_sensor.c
 * @author: abkc67 & sadm06
 * @version: V1.0
 * @date: 05.07.2024
 * @brief This module is used to initialize the i2c and to configure the environmental sensor.
 * 		  It also includes a function to retrieve sensor data.
  ==============================================================================
                    ##### resources used #####
  GPIO: Like described in the port- and pin-map in env_sensor.h (#define I2C_PORT*, I2C_PINS*)
  ==============================================================================
                     ##### Usage: #####
    (#) Call 'MX_I2C1_Init(void)' to initialize I2C1-Periphery.
    (#) Call 'env_sensor_init(void)' to initialize env_sensor.
    (#) Call 'env_sensor_config(void)' to configure env_sensor.
    (#) Call 'get_env_sensor_data(void)' to retrieve sensor data and show on display.
  ==============================================================================
  @endverbatim
 *******************************************************************************
 */

/* includes */
#include "stm32f4xx.h"
#include <env_sensor/env_sensor.h>
#include <bme280/bme280.h>
#include <utils/utils.h>
#include <lcd/lcd.h>
#include <my_lcd/my_lcd.h>

/* local variables */
static struct bme280_dev dev;
static struct bme280_settings settings;
static struct bme280_data comp_data;
static I2C_HandleTypeDef handler_i2c1;


/**
 * @brief  Creates a delay for a specified period in microseconds.
 *
 * This function initializes the Data Watchpoint and Trace (DWT) unit for precise
 * timing and then calls a utility function to create a delay.
 *
 * @param  period    The delay period in microseconds.
 * @param  intf_ptr  Interface pointer.
 * @retval None
 */
static void user_delay_us(uint32_t period, void *intf_ptr){
    // Initialize the DWT for precise timing
	DWT_Init();
    // Create a delay for the specified period in microseconds
	utils_delay_us(period);
}

/**
 * @brief  Reads data from an I2C device.
 *
 * This function reads data from a specified register address of an I2C device
 * and stores it in the provided buffer.
 *
 * @param  reg_addr  The register address to read from.
 * @param  reg_data  Pointer to the buffer to store the read data.
 * @param  len       Number of bytes to read.
 * @param  intf_ptr  Interface pointer.
 * @retval 0 if the read operation is successful, -1 otherwise.
 */
static int8_t user_i2c_read(uint8_t reg_addr, uint8_t *reg_data, uint32_t len, void *intf_ptr) {
    HAL_StatusTypeDef status = HAL_I2C_Mem_Read(&handler_i2c1, DEV_ADDR << 1, reg_addr, I2C_MEMADD_SIZE_8BIT, reg_data, len, HAL_MAX_DELAY);
    return (status == HAL_OK) ? 0 : -1;
}

/**
 * @brief  Writes data to an I2C device.
 *
 * This function writes data to a specified register address of an I2C device
 * from the provided buffer.
 *
 * @param  reg_addr  The register address to write to.
 * @param  reg_data  Pointer to the buffer containing the data to write.
 * @param  len       Number of bytes to write.
 * @param  intf_ptr  Interface pointer.
 * @retval 0 if the write operation is successful, -1 otherwise.
 */
static int8_t user_i2c_write(uint8_t reg_addr, const uint8_t *reg_data, uint32_t len, void *intf_ptr) {
    HAL_StatusTypeDef status = HAL_I2C_Mem_Write(&handler_i2c1, DEV_ADDR << 1, reg_addr, I2C_MEMADD_SIZE_8BIT, (uint8_t*)reg_data, len, HAL_MAX_DELAY);
    return (status == HAL_OK) ? 0 : -1;
}

/**
 * @brief  Initializes the GPIO ports for I2C1.
 *
 * This function configures the GPIO pins for I2C1 communication. It enables the
 * clock for the GPIO port, and sets the mode, pull-up/pull-down resistors, speed,
 * and alternate function for the I2C1 SCL and SDA pins.
 *
 * @param  None
 * @retval None
 */
static void MX_GPIO_Init(void) {

	// Define a GPIO initialization structure for I2C1
    GPIO_InitTypeDef gpio_init_i2c1;

    // Enable the clock for the GPIO port B
    __HAL_RCC_GPIOB_CLK_ENABLE();

    // Configure the I2C1 SCL and SDA pins
    gpio_init_i2c1.Pin = I2C_PINS;
    gpio_init_i2c1.Mode = GPIO_MODE_AF_OD;
    gpio_init_i2c1.Pull = GPIO_NOPULL;
    gpio_init_i2c1.Speed = GPIO_SPEED_FREQ_MEDIUM;
    gpio_init_i2c1.Alternate = GPIO_AF4_I2C1;

    // Initialize the GPIO with the specified parameters
    HAL_GPIO_Init(I2C_PORT, &gpio_init_i2c1);

}

/**
 * @brief  Initializes the I2C1 peripheral.
 *
 * This function configures the I2C1 peripheral with specific settings such as clock speed,
 * duty cycle, addressing mode, and other parameters. It also initializes the GPIO pins used
 * for I2C1 and enables the clock for the I2C1 peripheral.
 *
 * @param  None
 * @retval None
 */
void MX_I2C1_Init(void) {

	// Initialize GPIO pins for I2C1
	MX_GPIO_Init();

	// Enable the clock for the I2C1 peripheral
	__HAL_RCC_I2C1_CLK_ENABLE();

	// Set up the I2C1 handle structure with desired configurations
	handler_i2c1.Instance = I2C1;
	handler_i2c1.Init.ClockSpeed = I2C_CLOCK_SPEED;
	handler_i2c1.Init.DutyCycle = I2C_DUTYCYCLE_2;
	handler_i2c1.Init.OwnAddress1 = 0;
	handler_i2c1.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
	handler_i2c1.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
	handler_i2c1.Init.OwnAddress2 = 0;
	handler_i2c1.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
	handler_i2c1.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;

	// Initialize the I2C1 peripheral with the specified configurations
    HAL_I2C_Init(&handler_i2c1);

}

/**
 * @brief  Initializes the BME280 environment sensor.
 *
 * This function sets up the BME280 sensor by configuring the required function pointers
 * for I2C communication and delay. It also initializes the sensor and configures it to
 * operate in forced mode. If the initialization fails, an error message is displayed on the LCD.
 *
 * @param  None
 * @retval None
 */
void env_sensor_init(void){
    // Set up the BME280 device structure with the necessary configurations
	dev.chip_id = BME280_I2C_ADDR_PRIM;
	dev.intf = BME280_I2C_INTF;
	dev.read = user_i2c_read;
	dev.write = user_i2c_write;
	dev.delay_us = user_delay_us;

    // Initialize the BME280 sensor with the specified configurations
	int8_t result = bme280_init(&dev);
	if (result != BME280_OK) {
		lcd_draw_text_at_line("Init Error", 8, BLACK, 2, WHITE);
	}
}

/**
 * @brief  Configures the BME280 environment sensor settings and sets the sensor mode.
 *
 * This function configures the BME280 sensor with the desired oversampling settings and filter
 * coefficient. It then sets the sensor to normal power mode. If any operation fails, an error
 * message is displayed on the LCD.
 *
 * @param  None
 * @retval None
 */
void env_sensor_config(void){

    // Configure sensor settings
	settings.osr_h = BME280_OVERSAMPLING_1X;
	settings.osr_p = BME280_OVERSAMPLING_16X;
	settings.osr_t = BME280_OVERSAMPLING_2X;
	settings.filter = BME280_FILTER_COEFF_16;


    // Apply the settings to the BME280 sensor
	int8_t result = bme280_set_sensor_settings(BME280_SEL_ALL_SETTINGS, &settings, &dev);
	if (result != BME280_OK) {
	   lcd_draw_text_at_line("ERROR:", 10, BLACK, 2, WHITE);
	}

    // Set the sensor to normal power mode
	result = bme280_set_sensor_mode(BME280_POWERMODE_NORMAL, &dev);
	if (result != BME280_OK) {
	   lcd_draw_text_at_line("ERROR:", 10, BLACK, 2, WHITE);
	}

}

/**
 * @brief  Reads environmental data from the BME280 sensor and displays it on the LCD.
 *
 * This function retrieves temperature, pressure, and humidity data from the BME280 sensor
 * and displays the values on the LCD screen. If reading the sensor data fails, an error message
 * is shown on the LCD.
 *
 * @param  None
 * @retval None
 */
void get_env_sensor_data(void){

	 // Retrieve the sensor data from the BME280 sensor
	int8_t result = bme280_get_sensor_data(BME280_ALL, &comp_data, &dev);

	// Display the sensor data on the LCD
	if (result == BME280_OK) {
		lcd_draw_text_at_line("temperature:", 2, BLACK, 2, WHITE);
		my_lcd_draw_digit_at_line(comp_data.temperature, 4, BLACK, 2, WHITE);

		lcd_draw_text_at_line("pressure:", 6, BLACK, 2, WHITE);
		my_lcd_draw_digit_at_line(comp_data.pressure, 8, BLACK, 2, WHITE);


		lcd_draw_text_at_line("humidity:", 10, BLACK, 2, WHITE);
		my_lcd_draw_digit_at_line(comp_data.humidity, 12, BLACK, 2, WHITE);

	} else {
		lcd_draw_text_at_line("ERROR:", 10, BLACK, 2, WHITE);
	}
}


