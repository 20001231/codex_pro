/*
 * @Author       : sansi
 * @Date         : 2022-08-22 09:13:10
 * @LastEditors  : sansi
 * @LastEditTime : 2023-01-06 09:34:04
 * @FilePath     : \MDK-ARMd:\hqf\code\2023\bp130\f30x\core\inc\tim.h
 * @brief        :  
 */

#ifndef __TIM_H__
#define __TIM_H__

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
    uint32_t *buffer_ch0;
    uint16_t len_ch0;
    
    uint32_t *buffer_ch1;
    uint16_t len_ch1;
    
    uint32_t *buffer_cf;

}TIM_HandleTypeDef;
/* USER CODE END Private defines */

void MX_TIM3_Init(void);
void MX_TIM2_Init(void);
void SS_TIM4_Init(void);
/* USER CODE BEGIN Prototypes */
extern TIM_HandleTypeDef htim4;
/* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif

#endif /* __TIM_H__ */

