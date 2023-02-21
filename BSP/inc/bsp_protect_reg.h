/*
 * @Author       : sansi
 * @Date         : 2021-12-29 13:21:59
 * @LastEditors  : sansi
 * @LastEditTime : 2023-01-31 10:19:36
 * @FilePath     : \MDK-ARMd:\hqf\code\2023\bp130\BSP\inc\bsp_protect_reg.h
 * @brief        :
 */
#ifndef __BSP_PROTECT_REG_H__
#define __BSP_PROTECT_REG_H__

#include "flexible_button.h"

#define LIST_OF_BUTTON   \
    X(OVER_TEMP_DR, = 0) \
    X(OVER_TEMP_1, )     \
    X(OVER_TEMP_2, )     \
    X(OVER_TEMP_3, )     \
    X(OVER_TEMP_4, )     \
    X(OVER_TEMP_5, )     \
    X(OVER_TEMP_6, )     \
    X(OVER_TEMP_7, )     \
    X(OVER_TEMP_8, )     \
    X(OVER_VSWR_DR, )    \
    X(OVER_VSWR_1, )     \
    X(OVER_VSWR_2, )     \
    X(OVER_VSWR_3, )     \
    X(OVER_VSWR_4, )     \
    X(OVER_CURRENT_DR, ) \
    X(OVER_CURRENT_1, )  \
    X(OVER_CURRENT_2, )  \
    X(OVER_CURRENT_3, )  \
    X(OVER_CURRENT_4, )  \
    X(OVER_CURRENT_5, )  \
    X(OVER_CURRENT_6, )  \
    X(OVER_CURRENT_7, )  \
    X(OVER_CURRENT_8, )  \
    X(ABNORMAL_DR, )     \
    X(ABNORMAL_1, )      \
    X(ABNORMAL_2, )      \
    X(ABNORMAL_3, )      \
    X(ABNORMAL_4, )      \
    X(ABNORMAL_5, )      \
    X(ABNORMAL_6, )      \
    X(ABNORMAL_7, )      \
    X(ABNORMAL_8, )      \
    X(FAN_ALARM, )       \
    X(OVER_VOLT, )       \
    X(OVR_PIN, )         \
    X(ERR_M_PWR, )       \
    X(PWR_CTR, )         \
    X(IN_POWER_ON,)

typedef enum
{
#define X(def, value) def value,
    LIST_OF_BUTTON
#undef X
        USER_BUTTON_MAX
} user_button_t;

uint8_t soft_temp_read(void *arg);
uint8_t soft_current_read(void *arg);
uint8_t soft_vswr_read(void *arg);
uint8_t soft_other_read(void *arg);
uint8_t hardware_read(void *arg);

void set_status_reg(uint8_t id, uint8_t value);

void init_threshold_info();

#endif