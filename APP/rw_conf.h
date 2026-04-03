/*
 * @Author       : sansi
 * @Date         : 2021-09-15 11:04:18
 * @LastEditors  : sansi
 * @LastEditTime : 2022-12-15 11:20:17
 * @FilePath     : \MDK-ARMd:\hqf\code\BP085_C1\APP\rw_conf.h
 * @brief        :
 */
#ifndef __RW_CONF_H__
#define __RW_CONF_H__

#include "ss_def.h"

typedef uint8_t (*conf_cb)(uint8_t *data, uint8_t len);

// enum , enum value , string
#define LIST_OF_CONF_CMD               \
  X(CONF_DETECT, = 0x00, "检波参数")   \
  X(CONF_PROTECT, , "保护阈值")        \
  X(CONF_ALC, , "ALC配置")             \
  X(CONF_MGC, , "MGC配置")             \
  X(CONF_FAN_TS, , "风扇、温度传感器") \
  X(CONF_SYS_ARG, , "系统参数")        \
  X(CONF_END, , "CONF END")

enum
{
#define X(def, val, str) def val,
  LIST_OF_CONF_CMD
#undef X
};

enum
{
  CONF_WRITE = 2,
  CONF_READ = 3
};


//保护阈值枚举以及默认值

#define LIST_OF_SAVE_TH        \
  X(TH_TEMP_OVER, = 0, 850)    \
  X(TH_VSWR_OVER, , 200)        \
  X(TH_CUR_OVER, , 80)        \
  X(TH_DR_OC, , 15)            \
  X(TH_PIN_OVER, , 130)        \
  X(TH_PWR_CTR_OVER, , 330)    \
  X(TH_PWR_ERR_OVER, , 60)     \
  X(TH_CUR_DIF_OVER, , 35)     \
  X(TH_VOLT_VOER, , (51.5 * 10)) \
  X(TH_SPWR_OF_VSWR, , 1000)    \
  X(TH_ADVANCE_ATT0, , 0)    \
  X(TH_ADVANCE_ATT1, , 0)
enum
{
#define X(def, val, th) def val,
  LIST_OF_SAVE_TH
#undef X
  THRESHOLD_LAST
};

extern conf_cb conf_cb_map[2][CONF_END];

#endif
