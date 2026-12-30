#include "board/adc/adc.h"
#include "board/pins.h"

#define ADC_REGULAR_RANK_COUNT      11u

ADC_HandleTypeDef hadc1;
ADC_HandleTypeDef hadc2;
ADC_HandleTypeDef hadc3;
DMA_HandleTypeDef hdma_adc1;
DMA_HandleTypeDef hdma_adc2;

static const uint32_t adc_regular_ranks[ADC_REGULAR_RANK_COUNT] =
{
    ADC_REGULAR_RANK_1, ADC_REGULAR_RANK_2,  ADC_REGULAR_RANK_3, ADC_REGULAR_RANK_4,
    ADC_REGULAR_RANK_5, ADC_REGULAR_RANK_6,  ADC_REGULAR_RANK_7, ADC_REGULAR_RANK_8,
    ADC_REGULAR_RANK_9, ADC_REGULAR_RANK_10, ADC_REGULAR_RANK_11
};

static void ADC_Common_Init(ADC_HandleTypeDef *hadc, ADC_TypeDef *instance)
{
    hadc->Instance = instance;
    hadc->Init.ClockPrescaler = ADC_CLOCK_ASYNC_DIV1;
    hadc->Init.Resolution = ADC_RESOLUTION_12B;
    hadc->Init.DataAlign = ADC_DATAALIGN_RIGHT;
    hadc->Init.GainCompensation = 0;
    hadc->Init.ScanConvMode = ADC_SCAN_ENABLE;
    hadc->Init.EOCSelection = ADC_EOC_SEQ_CONV;
    hadc->Init.LowPowerAutoWait = DISABLE;
    hadc->Init.ContinuousConvMode = DISABLE;
    hadc->Init.NbrOfConversion = ADC_REGULAR_RANK_COUNT;
    hadc->Init.DiscontinuousConvMode = DISABLE;
    hadc->Init.ExternalTrigConv = ADC_EXTERNALTRIG_T2_TRGO;
    hadc->Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_RISING;
    hadc->Init.DMAContinuousRequests = ENABLE;
    hadc->Init.Overrun = ADC_OVR_DATA_OVERWRITTEN;
    hadc->Init.OversamplingMode = DISABLE;
    if (HAL_ADC_Init(hadc) != HAL_OK) Error_Handler();
}

static void ADC_Regular_Channel_Set(ADC_HandleTypeDef *hadc, uint32_t channel, uint32_t first, uint32_t last, uint32_t sampling_time)
{
    ADC_ChannelConfTypeDef config = {0};

    config.Channel = channel;
    config.SamplingTime = sampling_time;
    config.SingleDiff = ADC_SINGLE_ENDED;
    config.OffsetNumber = ADC_OFFSET_NONE;
    config.Offset = 0;

    for (uint32_t rank = first; rank <= last; rank++)
    {
        config.Rank = adc_regular_ranks[rank - 1u];
        if (HAL_ADC_ConfigChannel(hadc, &config) != HAL_OK) Error_Handler();
    }
}

static void ADC_Injected_Channel_Set(ADC_HandleTypeDef *hadc, uint32_t channel, uint32_t rank, uint32_t count)
{
    ADC_InjectionConfTypeDef config = {0};

    config.InjectedChannel = channel;
    config.InjectedRank = rank;
    config.InjectedSamplingTime = ADC_SAMPLETIME_24CYCLES_5;
    config.InjectedSingleDiff = ADC_SINGLE_ENDED;
    config.InjectedOffsetNumber = ADC_OFFSET_NONE;
    config.InjectedOffset = 0;
    config.InjectedNbrOfConversion = count;
    config.InjectedDiscontinuousConvMode = DISABLE;
    config.AutoInjectedConv = DISABLE;
    config.QueueInjectedContext = DISABLE;
    config.ExternalTrigInjecConv = ADC_EXTERNALTRIGINJEC_T1_TRGO2;
    config.ExternalTrigInjecConvEdge = ADC_EXTERNALTRIGINJECCONV_EDGE_RISING;
    config.InjecOversamplingMode = DISABLE;
    if (HAL_ADCEx_InjectedConfigChannel(hadc, &config) != HAL_OK) Error_Handler();
}

static void ADC1_Init(void)
{
    ADC_MultiModeTypeDef multimode = {0};

    ADC_Common_Init(&hadc1, ADC1);

    multimode.Mode = ADC_MODE_INDEPENDENT;
    multimode.DMAAccessMode = ADC_DMAACCESSMODE_DISABLED;
    multimode.TwoSamplingDelay = ADC_TWOSAMPLINGDELAY_2CYCLES;
    if (HAL_ADCEx_MultiModeConfigChannel(&hadc1, &multimode) != HAL_OK) Error_Handler();

    ADC_Regular_Channel_Set(&hadc1, ADC_CHANNEL_4,       1u,  1u,  ADC_SAMPLETIME_24CYCLES_5);
    ADC_Regular_Channel_Set(&hadc1, ADC_CHANNEL_12,      2u,  10u, ADC_SAMPLETIME_24CYCLES_5);
    ADC_Regular_Channel_Set(&hadc1, ADC_CHANNEL_VREFINT, 11u, 11u, ADC_SAMPLETIME_92CYCLES_5);

    ADC_Injected_Channel_Set(&hadc1, ADC_CHANNEL_3, ADC_INJECTED_RANK_1, 2u);
    ADC_Injected_Channel_Set(&hadc1, ADC_CHANNEL_4, ADC_INJECTED_RANK_2, 2u);
}

static void ADC2_Init(void)
{
    ADC_Common_Init(&hadc2, ADC2);

    ADC_Regular_Channel_Set(&hadc2, ADC_CHANNEL_5, 1u,  1u,  ADC_SAMPLETIME_24CYCLES_5);
    ADC_Regular_Channel_Set(&hadc2, ADC_CHANNEL_2, 2u,  2u,  ADC_SAMPLETIME_24CYCLES_5);
    ADC_Regular_Channel_Set(&hadc2, ADC_CHANNEL_4, 3u,  3u,  ADC_SAMPLETIME_24CYCLES_5);
    ADC_Regular_Channel_Set(&hadc2, ADC_CHANNEL_1, 4u,  10u, ADC_SAMPLETIME_24CYCLES_5);
    ADC_Regular_Channel_Set(&hadc2, ADC_CHANNEL_3, 11u, 11u, ADC_SAMPLETIME_92CYCLES_5);

    ADC_Injected_Channel_Set(&hadc2, ADC_CHANNEL_17, ADC_INJECTED_RANK_1, 2u);
    ADC_Injected_Channel_Set(&hadc2, ADC_CHANNEL_1,  ADC_INJECTED_RANK_2, 2u);
}

static void ADC3_Init(void)
{
    hadc3.Instance = ADC3;
    hadc3.Init = hadc1.Init;
    hadc3.Init.ScanConvMode = ADC_SCAN_DISABLE;
    hadc3.Init.NbrOfConversion = 1;
    hadc3.Init.DMAContinuousRequests = DISABLE;
    hadc3.Init.ExternalTrigConv = ADC_SOFTWARE_START;
    hadc3.Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_NONE;
    if (HAL_ADC_Init(&hadc3) != HAL_OK) Error_Handler();

    ADC_Injected_Channel_Set(&hadc3, ADC_CHANNEL_12, ADC_INJECTED_RANK_1, 1u);
}

static void ADC_DMA_Init(void)
{
    __HAL_RCC_DMAMUX1_CLK_ENABLE();
    __HAL_RCC_DMA1_CLK_ENABLE();

    HAL_NVIC_SetPriority(DMA1_Channel2_IRQn, 5, 0);
    HAL_NVIC_EnableIRQ(DMA1_Channel2_IRQn);
    HAL_NVIC_SetPriority(DMA1_Channel3_IRQn, 5, 0);
    HAL_NVIC_EnableIRQ(DMA1_Channel3_IRQn);
}

void ADC_Init(void)
{
    ADC_DMA_Init();
    ADC1_Init();
    ADC2_Init();
    ADC3_Init();

    if (HAL_ADCEx_Calibration_Start(&hadc1, ADC_SINGLE_ENDED) != HAL_OK) Error_Handler();
    HAL_Delay(10);
    if (HAL_ADCEx_Calibration_Start(&hadc2, ADC_SINGLE_ENDED) != HAL_OK) Error_Handler();
    HAL_Delay(10);
    if (HAL_ADCEx_Calibration_Start(&hadc3, ADC_SINGLE_ENDED) != HAL_OK) Error_Handler();
    HAL_Delay(10);
}
