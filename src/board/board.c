#include "board.h"
#include "clock/clock.h"
#include "cordic/cordic.h"
#include "dac/dac.h"
#include "gpio/gpio.h"
#include "i2c/i2c.h"
#include "timer/tim2.h"
#include "adc/adc.h"
#include "timer/tim1.h"
#include "usart/usart.h"
#include "pins.h"

void Board_Init(void)
{
    Clock_Init();
    GPIO_Init();
    USART3_Init();
    TIM1_Init();
    CORDIC_Init();
    DAC1_Init();
    I2C1_Init();
    ADC_Init();
    TIM2_Init();
}
