#ifndef __LDR_H
#define __LDR_H

#include "stm32f4xx_hal.h"

extern ADC_HandleTypeDef hadc1;

uint16_t LDR_ReadRaw(void);
uint8_t LDR_ReadPercentage(void);

#endif
