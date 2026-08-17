#include "dht.h"

void Delay_us(uint16_t us)
{
    __HAL_TIM_SET_COUNTER(&htim2,0);

    while(__HAL_TIM_GET_COUNTER(&htim2) < us);
}

void DHT11_Set_Pin_Output(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    GPIO_InitStruct.Pin = DHT11_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;

    HAL_GPIO_Init(DHT11_PORT,&GPIO_InitStruct);
}

void DHT11_Set_Pin_Input(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    GPIO_InitStruct.Pin = DHT11_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_NOPULL;

    HAL_GPIO_Init(DHT11_PORT,&GPIO_InitStruct);
}

void DHT11_Start(void)
{
    DHT11_Set_Pin_Output();

    HAL_GPIO_WritePin(DHT11_PORT,DHT11_PIN,GPIO_PIN_RESET);

    HAL_Delay(20);

    HAL_GPIO_WritePin(DHT11_PORT,DHT11_PIN,GPIO_PIN_SET);

    Delay_us(30);

    DHT11_Set_Pin_Input();
}

uint8_t DHT11_Check_Response(void)
{
    uint8_t Response = 0;

    Delay_us(40);

    if(!(HAL_GPIO_ReadPin(DHT11_PORT,DHT11_PIN)))
    {
        Delay_us(80);

        if((HAL_GPIO_ReadPin(DHT11_PORT,DHT11_PIN)))
            Response = 1;
        else
            Response = 0;
    }

    while(HAL_GPIO_ReadPin(DHT11_PORT,DHT11_PIN));

    return Response;
}

uint8_t DHT11_Read(void)
{
    uint8_t i;
    uint8_t data = 0;

    for(i=0;i<8;i++)
    {
        while(!(HAL_GPIO_ReadPin(DHT11_PORT,DHT11_PIN)));

        Delay_us(40);

        if(HAL_GPIO_ReadPin(DHT11_PORT,DHT11_PIN))
        {
            data |= (1<<(7-i));

            while(HAL_GPIO_ReadPin(DHT11_PORT,DHT11_PIN));
        }
    }

    return data;
}

HAL_StatusTypeDef DHT11_Read_Data(float *temperature, float *humidity)
{
    uint8_t Rh_byte1;
    uint8_t Rh_byte2;
    uint8_t Temp_byte1;
    uint8_t Temp_byte2;
    uint8_t checksum;

    DHT11_Start();

    if(!DHT11_Check_Response())
        return HAL_ERROR;

    Rh_byte1   = DHT11_Read();
    Rh_byte2   = DHT11_Read();

    Temp_byte1 = DHT11_Read();
    Temp_byte2 = DHT11_Read();

    checksum   = DHT11_Read();

    if(checksum == (Rh_byte1 + Rh_byte2 + Temp_byte1 + Temp_byte2))
    {
        *humidity = (float)Rh_byte1;
        *temperature = (float)Temp_byte1;

        return HAL_OK;
    }

    return HAL_ERROR;
}
