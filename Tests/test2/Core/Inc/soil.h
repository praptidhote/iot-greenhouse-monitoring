#ifndef __SOIL_MOISTURE_H
#define __SOIL_MOISTURE_H

#include "stm32f4xx_hal.h"

extern ADC_HandleTypeDef hadc1;

/* Function Prototypes */
uint16_t SoilMoisture_ReadRaw(void);
uint8_t SoilMoisture_ReadPercentage(void);

#endif
