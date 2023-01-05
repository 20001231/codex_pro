/*
 * @Author       : sansi
 * @Date         : 2022-09-07 10:56:48
 * @LastEditors  : sansi
 * @LastEditTime : 2023-01-05 17:05:25
 * @FilePath     : \bp130\APP\gpio_port.c
 * @brief        :  
 */
#include "gpio_port.h"
#include "ss_def.h"


/**
 * @brief 告警引脚映射
 *        必须和功放枚举定义对应，如需修改，以功放枚举定义为准
 */
const uint32_t abnormal_gpio[AMP_LAST][2] = {
//    {(uint32_t)ALARM_DR_GPIO_Port, ALARM_DR_Pin}, //
//    {(uint32_t)i_alarm_pa1_GPIO_Port, i_alarm_pa1_Pin},     //
//    {(uint32_t)i_alarm_pa2_GPIO_Port, i_alarm_pa2_Pin},     //
//    {(uint32_t)i_alarm_pa3_GPIO_Port, i_alarm_pa3_Pin},     //
//    {(uint32_t)i_alarm_pa4_GPIO_Port, i_alarm_pa4_Pin},     //
//    {(uint32_t)i_alarm_pa5_GPIO_Port, i_alarm_pa5_Pin},     //
//    {(uint32_t)i_alarm_pa6_GPIO_Port, i_alarm_pa6_Pin},     //
//    {(uint32_t)i_alarm_pa7_GPIO_Port, i_alarm_pa7_Pin},     //
//    {(uint32_t)i_alarm_pa8_GPIO_Port, i_alarm_pa8_Pin},     //

};

/**
 * @brief 以LED的枚举定义为准
 * 
 */
const uint32_t gpio[LED_LAST][2] = {
    // {(uint32_t)ALARM_LED_GPIO_Port, ALARM_LED_Pin},
    // {(uint32_t)WORKING_LED_GPIO_Port, WORKING_LED_Pin},
    // {(uint32_t)VSWR_LED_GPIO_Port, VSWR_LED_Pin},
    // {(uint32_t)DC_RUN_LED_GPIO_Port, DC_RUN_LED_Pin},//原理图 FAN_ALARM_LED 和 DC_RUN_LED 画反
    // {(uint32_t)FAN_ALARM_LED_GPIO_Port, FAN_ALARM_LED_Pin},

};