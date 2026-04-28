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

#define VPROTEC_PIN GPIO_PIN_6
#define VPROTEC_GPIO_PORT GPIOB

#define VPROTEC0_PIN GPIO_PIN_9
#define VPROTEC0_GPIO_PORT GPIOC

#define VPROTEC1_PIN GPIO_PIN_7
#define VPROTEC1_GPIO_PORT GPIOB

#define VPROTEC2_PIN GPIO_PIN_8
#define VPROTEC2_GPIO_PORT GPIOB

#define VPROTEC3_PIN GPIO_PIN_9
#define VPROTEC3_GPIO_PORT GPIOB

#define POWER_ERR_PIN GPIO_PIN_6
#define POWER_ERR_GPIO_PORT GPIOC

#define RS485_ADD_A0_PIN GPIO_PIN_14
#define RS485_ADD_A0_GPIO_PORT GPIOB

#define RS485_ADD_A1_PIN GPIO_PIN_15
#define RS485_ADD_A1_GPIO_PORT GPIOB

#define SOVER_WIDTH_PIN GPIO_PIN_13
#define SOVER_WIDTH_GPIO_PORT GPIOB

#define SOVER_DUTY_PIN GPIO_PIN_12
#define SOVER_DUTY_GPIO_PORT GPIOB

#define OVER_WIDTH_PIN GPIO_PIN_11
#define OVER_WIDTH_GPIO_PORT GPIOB

#define OVER_DUTY_PIN GPIO_PIN_10
#define OVER_DUTY_GPIO_PORT GPIOB

#define DC_SWITCH_IN_Pin GPIO_PIN_15
#define DC_SWITCH_IN_GPIO_Port GPIOA

#define RUN_LED_Pin GPIO_PIN_0
#define RUN_LED_GPIO_Port GPIOC
 
#define MAX3491_DE_PIN GPIO_PIN_9
#define MAX3491_DE_GPIO_PORT GPIOB

#define Enable_PA_ALL_Pin GPIO_PIN_3
#define Enable_PA_ALL_GPIO_Port GPIOC

#define dc_pwr_en_Pin GPIO_PIN_11
#define dc_pwr_en_GPIO_Port GPIOA

#define SP485_RE_Pin GPIO_PIN_7
#define SP485_RE_GPIO_Port GPIOC

#define CPLD_RST_PIN GPIO_PIN_9
#define CPLD_RST_GPIO_PORT GPIOC

#define CPLD_EN_PIN GPIO_PIN_8
#define CPLD_EN_GPIO_PORT GPIOC

#define ALARM_LED_Pin GPIO_PIN_2
#define ALARM_LED_GPIO_Port GPIOB

#define VSWR_LED_Pin GPIO_PIN_3
#define VSWR_LED_GPIO_Port GPIOB

#define DC_RUN_LED_Pin GPIO_PIN_5
#define DC_RUN_LED_GPIO_Port GPIOB

#define TEMP_LED_Pin GPIO_PIN_4
#define TEMP_LED_GPIO_Port GPIOB

#define STATE_BIT0_PIN GPIO_PIN_13
#define STATE_BIT0_GPIO_PORT GPIOC

#define STATE_BIT1_PIN GPIO_PIN_14
#define STATE_BIT1_GPIO_PORT GPIOC

#define STATE_BIT2_PIN GPIO_PIN_15
#define STATE_BIT2_GPIO_PORT GPIOC

#define SRAM1
#define CCMRAM

#ifndef   __STATIC_FORCEINLINE                 
  #define __STATIC_FORCEINLINE                   __attribute__((always_inline)) static __inline
#endif 


#endif /* MAIN_H */
