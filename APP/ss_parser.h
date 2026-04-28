/*
 * @Author       : sansi
 * @Date         : 2021-09-15 11:04:18
 * @LastEditors  : sansi
 * @LastEditTime : 2023-01-11 13:31:45
 * @FilePath     : \MDK-ARMd:\hqf\code\2023\bp130\APP\ss_parser.h
 * @brief        :
 */
#ifndef __SS_PARSER_H__
#define __SS_PARSER_H__

#include "lwrb/lwrb.h"
#include "ss_def.h"

typedef void (*cmd_callback_t)(uint8_t code, const uint8_t *data, uint8_t len);

typedef enum
{
  BP_OK = 0x00U,
  BP_ERROR = 0x01U,
} bp_paeser_status;

// enum , enum value , string
#define LIST_OF_RX_CMD                       \
  X(CMD_PROTOCOL_VER, = 0x00, "软件协议版本") \
  X(SHAKE_HANDS, = 0x01, "握手查询")         \
  X(READ_AMP_INFO, , "查询功放信息")         \
  X(READ_AMP_STATUS, , "查询功放状态")       \
  X(READ_MODEL_INFO, , "查询功放模块信息")   \
  X(READ_MODEL_STATUS, , "查询功放模块状态") \
  X(READ_AMP_PIN, , "查询PIN")               \
  X(SET_ATT, = 0x10, "设置增益")             \
  X(RST_DEV, , "复位设备")                   \
  X(DISABLE_PROTECT, , "禁止保护")            \
  X(SET_AMP_EN, = 0x20, "功放使能")          \
  X(FAN_CTRL, , "风扇控制")                  \
  X(OVER_VSWR_SW, , "过驻波开关")            \
  X(HARDWARE_ALC, = 0x24, "硬件ALC设置DAC")   \
  X(SET_ALC_VALUE, = 0x40, "设置ALC功率")    \
  X(SAVE_2_FLASH, = 0x50, "存Flash")         \
  X(SET_CONF_INFO, , "配置信息")             \
  X(SET_ALC_INFO, , "PID配置信息")            \
  X(READ_ADC_VOLT, = 0x60, "ADC电压")        \
  X(READ_IN_VERSION, , "内部版本号")         \
  X(SET_VSWR, = 0xF2, "设置驻波比")        \
  X(RESERVED, , "预留命令")

enum
{
#define X(def, val, str) def val,
  LIST_OF_RX_CMD
#undef X
};

#pragma pack(1)
typedef struct _bp_parser_frame_t
{
  uint16_t head;
  uint8_t frame_len;
  uint8_t ctrl_code;
  uint8_t data[36];
  uint16_t check;
  uint16_t tail;
    //以下是额外信息，不在协议中，仅用于辅助解析数据
  int16_t data_len;
} bp_parser_frame_t;

#pragma pack()

typedef struct _bp_interface_t
{
  size_t (*write)(const uint8_t *data, size_t len);
  size_t (*read)(const uint8_t *data, size_t len);
  const char *(*cmd_translate)(uint16_t cmd);

} bp_interface_t;

typedef struct _bp_command_t
{
  const uint8_t ctrl_code;
  cmd_callback_t callback;
} bp_command_t;

typedef struct _bp_paeser_t
{
  bp_parser_frame_t *p_frame;
  lwrb_t *lwrb_buff;
  bp_command_t *cmds;
  bp_interface_t *interface;

} bp_paeser_t;

#define CTRL_CMD_LIST_END \
  {                       \
    0xff, unknow          \
  }

//函数声明
void init_ss_parser(const bp_command_t *cmds, bp_interface_t *interface);
void handle_data();

uint16_t check_sum_16(const uint8_t *p, uint16_t size);

//变量声明
extern bp_paeser_t *p_bp_paeser;
extern const bp_command_t scpi_commands[];

#endif
