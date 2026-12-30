#include "board/cordic/cordic.h"
#include "board/pins.h"

CORDIC_HandleTypeDef hcordic;

void CORDIC_Init(void)
{
    hcordic.Instance = CORDIC;
    if (HAL_CORDIC_Init(&hcordic) != HAL_OK) Error_Handler();
}
