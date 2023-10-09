/*
 * @Author       : sansi
 * @Date         : 2021-09-29 14:02:16
 * @LastEditors  : sansi
 * @LastEditTime : 2022-09-07 11:04:34
 * @FilePath     : \MDK-ARMd:\hqf\code\BP085_C1\APP\gpio_port.h
 * @brief        :  
 */
#ifndef __GPIO_PORT_H__
#define __GPIO_PORT_H__

#include "main.h"
#include "gpio.h"

#define TRIGGER_RUN_LED SS_GPIO_TogglePin(RUN_LED_GPIO_Port, RUN_LED_Pin)

enum
{
    LED_ALARM = 0,
    LED_PWR_RUN,  //功率指示 or working
    LED_VSWR,
    LED_FAN_ALARM,
    LED_DC_RUN,
    LED_LAST
};




#endif



