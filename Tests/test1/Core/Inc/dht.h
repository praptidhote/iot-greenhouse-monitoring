#ifndef __DHT11_H
#define __DHT11_H

#include "stm32f4xx_hal.h"

/************* USER CONFIGURATION *************/
#define DHT11_PORT GPIOA
#define DHT11_PIN  GPIO_PIN_1

extern TIM_HandleTypeDef htim2;

/************* Function Prototypes ************/
void DHT11_Start(void);
uint8_t DHT11_Check_Response(void);
uint8_t DHT11_Read(void);

HAL_StatusTypeDef DHT11_Read_Data(float *temperature, float *humidity);

void DHT11_Set_Pin_Output(void);
void DHT11_Set_Pin_Input(void);

void Delay_us(uint16_t us);

#endif
