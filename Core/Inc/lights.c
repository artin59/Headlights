/*
 * lights.c
 *
 *  Created on: Jan 19, 2026
 *      Author: artin
 */
#include "lights.h"


static SPI_HandleTypeDef *lights_spi;
static GPIO_TypeDef* lights_cs_port;
static uint16_t lights_cs_pin;

uint8_t LIGHTS_Read(uint8_t *data_out){

	uint8_t tx[2] = {READ_CMD, 0x00};
	uint8_t rx[2];

	HAL_GPIO_WritePin(lights_cs_port, lights_cs_pin, GPIO_PIN_RESET);

	HAL_StatusTypeDef hal_status = HAL_SPI_TransmitReceive(lights_spi, tx, rx, 2, HAL_MAX_DELAY);

	HAL_GPIO_WritePin(lights_cs_port, lights_cs_pin, GPIO_PIN_SET);

	if (hal_status != HAL_OK){
		return LIGHTS_SPI_ERROR;
	}

	if ((rx[0] & (1 << 6)) == 0)
		return LIGHTS_ERROR;

	*data_out = rx[1];

	return LIGHTS_OK;

}

uint8_t LIGHTS_Init(SPI_HandleTypeDef *spi, GPIO_TypeDef* cs_port, uint16_t cs_pin){

	lights_spi = spi;
	lights_cs_port = cs_port;
	lights_cs_pin = cs_pin;


	uint8_t dummy;
	return LIGHTS_Read(&dummy);

}



uint8_t LIGHTS_Write(uint8_t val){

	uint8_t tx[2] = {WRITE_CMD, val};
	uint8_t rx[2];

	HAL_GPIO_WritePin(lights_cs_port, lights_cs_pin, GPIO_PIN_RESET);

	HAL_StatusTypeDef hal_status = HAL_SPI_TransmitReceive(lights_spi, tx, rx, 2, HAL_MAX_DELAY);

	HAL_GPIO_WritePin(lights_cs_port, lights_cs_pin, GPIO_PIN_SET);

	if (hal_status != HAL_OK){
		return LIGHTS_SPI_ERROR;
	}

	if ((rx[0] & (1 << 1)) == 0)
		return LIGHTS_ERROR;

	return LIGHTS_OK;
}


