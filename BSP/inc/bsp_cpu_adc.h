/*
 * @Author       : sansi
 * @Date         : 2021-10-28 13:24:46
 * @LastEditors  : sansi
 * @LastEditTime : 2022-08-25 15:35:43
 * @FilePath     : \MDK-ARMd:\hqf\code\8compound1\slave_arm\BSP\inc\bsp_cpu_adc.h
 * @brief        :  
 */
#ifndef __BSP_CPU_ADC_H__
#define __BSP_CPU_ADC_H__

#include "main.h"
#include "adc.h"

#define SAMP_CNT 2

#define USE_CPU_ADC1

#if ADC2_CH_NUM > 0
#define USE_CPU_ADC2
#endif

//#define   USE_CPU_ADC3      1





typedef struct _AdcInfo_T
{
    uint16_t value_h[16];  //original value
    uint16_t value_mv[16]; //mv value
    uint16_t last_yn_h[16];
} AdcInfo_T;

/* 结构体变量定义 */
typedef enum
{
    ADC1_CHF = (0x01u << 0u),
    ADC1_CF = (0x01u << 1u),

    ADC2_CHF = (0x01u << 2u),
    ADC2_CF = (0x01u << 3u),

    ADC3_CHF = (0x01u << 4u),
    ADC3_CF = (0x01u << 5u),

    AD7888_0_CF = (0x01u << 6u),
    AD7888_1_CF = (0x01u << 7u)

} CPUADCFLAG_E;

void cpu_adc_init(void);

void get_adc_average(CpuAdc_T *adc_in, AdcInfo_T *adc_out);
void get_max_value(const CpuAdc_T *adc_in, AdcInfo_T *adc_out);

__STATIC_FORCEINLINE void adc_bin_2_mv(float ref_mv, AdcInfo_T *adc_info)
{
    for (uint8_t i = 0; i < 12; i++)
    {
        adc_info->value_mv[i] = (adc_info->value_h[i] * ref_mv) + 0.52f;
    }
}

#endif
