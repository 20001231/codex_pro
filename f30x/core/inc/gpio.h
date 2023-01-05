/*
 * @Author       : sansi
 * @Date         : 2021-10-27 14:16:59
 * @LastEditors  : sansi
 * @LastEditTime : 2021-10-27 14:28:31
 * @FilePath     : \MDK-ARMd:\hqf\code\GD32\temp\f30x\core\inc\gpio.h
 * @brief        :  
 */
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __GPIO_H__
#define __GPIO_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"


/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

void MX_GPIO_Init(void);

void SS_GPIO_TogglePin(uint32_t gpio_periph,uint32_t pin);

/* USER CODE BEGIN Prototypes */

/* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif
#endif /*__ GPIO_H__ */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
