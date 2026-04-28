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
//    {(uint32_t)VPROTEC_GPIO_PORT, VPROTEC_PIN},     //
//    {(uint32_t)VPROTEC0_GPIO_PORT, VPROTEC0_PIN},     //
//    {(uint32_t)VPROTEC1_GPIO_PORT, VPROTEC1_PIN},     //
//    {(uint32_t)VPROTEC2_GPIO_PORT, VPROTEC2_PIN},     //
//    {(uint32_t)VPROTEC3_GPIO_PORT, VPROTEC3_PIN},     //
//    {(uint32_t)SOVER_WIDTH_GPIO_PORT, SOVER_WIDTH_PIN}, //
//    {(uint32_t)OVER_WIDTH_GPIO_PORT, OVER_WIDTH_PIN},     //
//    {(uint32_t)SOVER_DUTY_GPIO_PORT, SOVER_DUTY_PIN},     //
//    {(uint32_t)OVER_DUTY_GPIO_PORT, OVER_DUTY_PIN},     //
//    {(uint32_t)POWER_ERR_GPIO_PORT, POWER_ERR_PIN},     //

};

/**
 * @brief 以LED的枚举定义为准
 * 
 */
const uint32_t gpio[LED_LAST][2] = {
    {(uint32_t)ALARM_LED_GPIO_Port, ALARM_LED_Pin},
    {(uint32_t)VSWR_LED_GPIO_Port, VSWR_LED_Pin},
    {(uint32_t)DC_RUN_LED_GPIO_Port, DC_RUN_LED_Pin},
    {(uint32_t)TEMP_LED_GPIO_Port, TEMP_LED_Pin},

};