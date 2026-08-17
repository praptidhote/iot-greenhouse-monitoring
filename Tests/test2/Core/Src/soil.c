#include "soil.h"

#define SOIL_DRY_VALUE  4095    // Calibrate later
#define SOIL_WET_VALUE  1500    // Calibrate later

uint16_t SoilMoisture_ReadRaw(void)
{
    uint16_t adcValue = 0;

    HAL_ADC_Start(&hadc1);

    HAL_ADC_PollForConversion(&hadc1, HAL_MAX_DELAY);

    adcValue = HAL_ADC_GetValue(&hadc1);

    HAL_ADC_Stop(&hadc1);

    return adcValue;
}

uint8_t SoilMoisture_ReadPercentage(void)
{
    uint16_t adc = SoilMoisture_ReadRaw();

    if(adc > SOIL_DRY_VALUE)
        adc = SOIL_DRY_VALUE;

    if(adc < SOIL_WET_VALUE)
        adc = SOIL_WET_VALUE;

    uint8_t moisture = ((SOIL_DRY_VALUE - adc) * 100) /
                       (SOIL_DRY_VALUE - SOIL_WET_VALUE);

    return moisture;
}
