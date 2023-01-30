/*
 * @Author       : sansi
 * @Date         : 2021-10-27 14:16:59
 * @LastEditors  : sansi
 * @LastEditTime : 2023-01-06 11:25:06
 * @FilePath     : \MDK-ARMd:\hqf\code\2023\bp130\f30x\core\inc\adc.h
 * @brief        :  
 */

#ifndef __ADC_H__
#define __ADC_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* USER CODE BEGIN Private defines */
typedef struct
{
    uint8_t ch_num;          //A total of several channels
    uint16_t sampling_times; //Number of samples per channel
    uint16_t size;           // bufffer size bytes
    uint32_t *buffer;        //adc data buffer
    float a;
} CpuAdc_T;
/* USER CODE END Private defines */

void MX_ADC1_Init(void);
void MX_ADC2_Init(void);
void MX_ADC3_Init(void);

/* USER CODE BEGIN Prototypes */

/* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif

#endif /* __ADC_H__ */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
