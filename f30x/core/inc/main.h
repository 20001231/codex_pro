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


typedef struct _pid_dev_manage_t //设备管理
{
    uint16_t ctrl_code; //当前控制命令
    uint16_t alc;       //当前ALC设置值
    uint16_t mgc;       //当前agc值
    int16_t set_bin;   //当前ALC目标值，对应电压

    volatile uint16_t limit_flag : 1;
    volatile uint16_t enable_flag : 1;
} pid_dev_manage_t;


extern pid_dev_manage_t pid_device;


/* Private defines -----------------------------------------------------------*/

#define VPROTEC_PIN GPIO_PIN_2
#define VPROTEC_GPIO_PORT GPIOB

#define DC_SWITCH_IN_Pin GPIO_PIN_14
#define DC_SWITCH_IN_GPIO_Port GPIOB

#define ALARM_ARM_PIN GPIO_PIN_6
#define ALARM_ARM_GPIO_PORT GPIOA

#define RUN_LED_Pin GPIO_PIN_15
#define RUN_LED_GPIO_Port GPIOA
 

#define MAX3491_DE_PIN GPIO_PIN_11
#define MAX3491_DE_GPIO_PORT GPIOA

#define Enable_PA_ALL_Pin GPIO_PIN_5
#define Enable_PA_ALL_GPIO_Port GPIOB

#define dc_pwr_en_Pin GPIO_PIN_7
#define dc_pwr_en_GPIO_Port GPIOB

#define SRAM1
#define CCMRAM

#ifndef   __STATIC_FORCEINLINE                 
  #define __STATIC_FORCEINLINE                   __attribute__((always_inline)) static __inline
#endif 


#endif /* MAIN_H */
