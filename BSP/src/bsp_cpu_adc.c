/*
 * @Author       : sansi
 * @Date         : 2023-01-05 14:46:34
 * @LastEditors  : sansi
 * @LastEditTime : 2023-09-07 09:25:02
 * @FilePath     : \bp130\BSP\src\bsp_cpu_adc.c
 * @brief        :  
 */
#include "bsp_cpu_adc.h"
#include "includes.h"
#include "..\config\config.h"


extern osThreadId_t DSPThread_id;

uint16_t adc_buffer1[SAMP_CNT][ADC1_CH_NUM] __attribute__((aligned));

CpuAdc_T tadc1 = {
    .ch_num = ADC1_CH_NUM,
    .sampling_times = SAMP_CNT,
    .size = SAMP_CNT * ADC1_CH_NUM,
    .buffer = (uint32_t *)adc_buffer1,
    .a = 0.1111};

#if defined USE_CPU_ADC2

static uint16_t adc_buffer2[SAMP_CNT][ADC2_CH_NUM] __attribute__((aligned));

CpuAdc_T tadc2 = {
    .ch_num = ADC2_CH_NUM,
    .sampling_times = SAMP_CNT,
    .size = SAMP_CNT * ADC2_CH_NUM,
    .buffer = (uint32_t *)adc_buffer2,
    .a = 0.1111};
#endif

#if defined USE_CPU_ADC3
CpuAdc_T tadc3 = {
    .ch_num = 3,
    .sampling_times = 16,
    .size = sizeof(adc_buffer3) / sizeof(uint16_t),
    .buffer = (uint32_t *)adc_buffer3};
#endif

void cpu_adc_init(void)
{
#ifdef stm32f103
    HAL_ADCEx_Calibration_Start(&hadc1);
#endif
    //HAL_ADC_Start_DMA(&hadc1, (uint32_t *)tadc1.buffer, tadc1.size);
#if defined USE_CPU_ADC2
    //HAL_ADC_Start_DMA(&hadc2, (uint32_t *)tadc2.buffer, tadc2.size);
#endif

#if defined USE_CPU_ADC3
    //HAL_ADC_Start_DMA(&hadc3, (uint32_t *)tadc3.buffer, tadc3.size);
#endif

#if defined USE_TIM_TRIGGER
    HAL_TIM_Base_Start(&htim2); //打开定时器

    HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_2);
    HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_3);

#endif
}

void HAL_ADC_ConvCpltCallback(uint32_t adc_periph)
{
#define SEND_FLAG(f) osThreadFlagsSet(DSPThread_id, f);
    if (adc_periph == ADC0)
    {
        SEND_FLAG(ADC1_CF);
    }
#if defined USE_CPU_ADC2
    else if (adc_periph == ADC2)
    {
        SEND_FLAG(ADC2_CF);
    }
#endif
#undef SEND_FLAG
}

void get_adc_average(CpuAdc_T *adc_in, AdcInfo_T *adc_out)
{
    uint16_t i = 0, j = 0;

    uint16_t(*p_data) = (uint16_t *)adc_in->buffer;
    uint16_t tmp;

    int32_t xn = 0;

    for (i = 0; i < (adc_in->ch_num); i++)
    {
        xn = 0;
        for (j = 0; j < (adc_in->sampling_times); j++)
        {
            tmp = *(p_data + j * adc_in->ch_num + i) & 0x0fffu;
            xn += tmp;
        }
        xn = xn / (adc_in->sampling_times);

        adc_out->value_h[i] = adc_in->a * xn + (1 - adc_in->a) * adc_out->last_yn_h[i] + 0.52f;
        adc_out->last_yn_h[i] = adc_out->value_h[i];
    }
}

void get_max_value(const CpuAdc_T *adc_in, AdcInfo_T *adc_out)
{
    uint16_t i = 0, j = 0;
    uint16_t max_num = 0;

    uint16_t *p_data = (uint16_t *)adc_in->buffer;

    for (i = 0; i < (adc_in->ch_num); i++)
    {
        //adc_out->value_h[i] = 0;
        for (j = 0; j < (adc_in->sampling_times); j++)
        {
            uint16_t tmp = *(p_data + j * adc_in->ch_num + i);
            tmp &= 0x0fff;

            //adc_out->value_h[i] += tmp;
            if (tmp > max_num)
            {
                max_num = tmp;
                adc_out->value_h[i] = max_num;
            }
        }
    }
}
