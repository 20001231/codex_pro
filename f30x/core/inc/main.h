/*
 * @Author       : sansi
 * @Date         : 2021-10-26 11:14:48
 * @LastEditors  : sansi
 * @LastEditTime : 2023-01-11 14:10:52
 * @FilePath     : \MDK-ARMd:\hqf\code\2023\bp130\f30x\core\inc\main.h
 * @brief        :  
 */

#ifndef MAIN_H
#define MAIN_H

#include "gd32f30x.h"
#include "my_define.h"


void SS_MspInit();



/* Private defines -----------------------------------------------------------*/

#define VPROTEC_PIN GPIO_PIN_2
#define VPROTEC_GPIO_PORT GPIOB

#define DC_SWITCH_IN_Pin GPIO_PIN_14
#define DC_SWITCH_IN_GPIO_Port GPIOB

#define ALARM_ARM_PIN GPIO_PIN_6
#define ALARM_ARM_GPIO_PORT GPIOC

#define RUN_LED_Pin GPIO_PIN_0
#define RUN_LED_GPIO_Port GPIOC
 

#define MAX3491_DE_PIN GPIO_PIN_9
#define MAX3491_DE_GPIO_PORT GPIOB

#define Enable_PA_ALL_Pin GPIO_PIN_5
#define Enable_PA_ALL_GPIO_Port GPIOB

#define dc_pwr_en_Pin GPIO_PIN_7
#define dc_pwr_en_GPIO_Port GPIOB

#define SP485_RE_Pin GPIO_PIN_11
#define SP485_RE_GPIO_Port GPIOA

#define i_alarm_pa1_Pin   GPIO_PIN_3      
#define i_alarm_pa1_GPIO_Port GPIOC

#define i_alarm_pa2_Pin   GPIO_PIN_4      
#define i_alarm_pa2_GPIO_Port GPIOC

#define i_alarm_pa3_Pin   GPIO_PIN_5      
#define i_alarm_pa3_GPIO_Port GPIOC
#define SRAM1
#define CCMRAM

#ifndef   __STATIC_FORCEINLINE                 
  #define __STATIC_FORCEINLINE                   __attribute__((always_inline)) static __inline
#endif 


#endif /* MAIN_H */
