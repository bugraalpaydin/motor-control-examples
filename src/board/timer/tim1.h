#ifndef TIM1_H
#define TIM1_H

#include "stm32g4xx_hal.h"

extern TIM_HandleTypeDef htim1;

void TIM1_Init(void);
void HAL_TIM_MspPostInit(TIM_HandleTypeDef *htim);

#endif
