#include "ldr.h"

#define LDR_DARK_VALUE     4095
#define LDR_BRIGHT_VALUE   0

uint16_t LDR_ReadRaw(void)
{
    ADC_ChannelConfTypeDef sConfig = {0};

    sConfig.Channel = ADC_CHANNEL_4;
    sConfig.Rank = 1;
    sConfig.SamplingTime = ADC_SAMPLETIME_480CYCLES;

    HAL_ADC_ConfigChannel(&hadc1, &sConfig);

    HAL_ADC_Start(&hadc1);

    HAL_ADC_PollForConversion(&hadc1, HAL_MAX_DELAY);

    uint16_t adc = HAL_ADC_GetValue(&hadc1);

    HAL_ADC_Stop(&hadc1);

    return adc;
}

uint8_t LDR_ReadPercentage(void)
{
    uint16_t adc = LDR_ReadRaw();

    if(adc > LDR_DARK_VALUE)
        adc = LDR_DARK_VALUE;

    if(adc < LDR_BRIGHT_VALUE)
        adc = LDR_BRIGHT_VALUE;

    uint8_t light = ((LDR_DARK_VALUE - adc) * 100) /
                    (LDR_DARK_VALUE - LDR_BRIGHT_VALUE);

    return light;
}
