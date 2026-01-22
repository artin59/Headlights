/*
 * lights.h
 *
 *  Created on: Jan 19, 2026
 *      Author: artin
 */

#ifndef INC_LIGHTS_H_
#define INC_LIGHTS_H_

#include "stm32f3xx_hal.h"

//Commands
#define WRITE_CMD 0X00
#define READ_CMD 0x0C

//Error
#define LIGHTS_OK 0
#define LIGHTS_ERROR 1
#define LIGHTS_SPI_ERROR 2


uint8_t LIGHTS_Init(SPI_HandleTypeDef *spi, GPIO_TypeDef* cs_port, uint16_t cs_pin);
uint8_t LIGHTS_Read(uint8_t *data_out);
uint8_t LIGHTS_Write(uint8_t val);


#endif /* INC_LIGHTS_H_ */
