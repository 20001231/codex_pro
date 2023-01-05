#ifndef __PARSER_H__
#define __PARSER_H__

#include "stdint.h"

#define LIST_OF_RX_CMD                                 \
    X(INIT_OK, = 0x01, "初始化确认命令", link_ok)      \
    X(POWERON_CHK, = 0x02, "上电自检控制", self_check) \
    X(NORMAL_OK, = 0x03, "功能周期自检", self_check)   \
    X(PERIOD_CHK, = 0x04, "常规周期自检", self_check)  \
    X(ARG_CTRL, = 0x05, "参数控制", arg_ctrl_cbk)      \
    X(RESERVED, = 0x06, "预留", NULL)                  \
    X(RS422_TIMING, = 0x07, "RS422时序控制", NULL)     \
    X(CMD_LAST, , "LAST", NULL)

enum
{
#define X(def, val, str, cbk) def val,
    LIST_OF_RX_CMD
#undef X
};

struct frame_struct
{
    uint16_t length;
    uint16_t main_code;
    uint16_t sub_code;
    uint32_t frame_num;
    uint16_t confirm_cmd;
    uint16_t check_sum;

    union
    {
        uint32_t word;
        struct
        {
            uint32_t a1 : 8;
            uint32_t a2 : 8;
            uint32_t b1 : 8;
            uint32_t b2 : 8;
        } data;
    } att;

    union
    {
        uint16_t word;
        struct
        {
            uint16_t a : 8;
            uint16_t b : 8;
        } data;
    } freq_code;

    union
    {
        uint32_t word;
        struct
        {
            uint32_t channel_a : 3;
            uint32_t channel_b : 3;
            uint32_t period : 26;
        } data;
    } phase;
};

typedef void (*cmd_callback_t)(void *);
typedef void (*send_fun)(void);

typedef void (*check_fun)(void *p_data, uint16_t len, uint16_t main_code);

typedef struct _polariz_t
{
    cmd_callback_t *callback;
    struct frame_struct frame;
    void (*write_bytes)(uint8_t *, uint16_t);
    send_fun init;
    send_fun heart;
    check_fun poweron_fun_check;
    check_fun period_check;

} polariz_t;

typedef union
{
    uint8_t data[8];
    struct
    {
        uint64_t a1_amp : 1;
        uint64_t a1_vswr : 1;
        uint64_t a1_over_temp : 1;
        uint64_t a1_over_cur : 1;

        uint64_t a2_amp : 1;
        uint64_t a2_vswr : 1;
        uint64_t a2_over_temp : 1;
        uint64_t a2_over_cur : 1;

        uint64_t b1_amp : 1;
        uint64_t b1_vswr : 1;
        uint64_t b1_over_temp : 1;
        uint64_t b1_over_cur : 1;

        uint64_t b2_amp : 1;
        uint64_t b2_vswr : 1;
        uint64_t b2_over_temp : 1;
        uint64_t b2_over_cur : 1;

        uint64_t channel_temp_a : 16;
        uint64_t channel_temp_b : 16;

    } status;

} func_chk_sr_t;



const char *cmd_translate(uint16_t cmd);
extern const char *phase_translate[];

void data_to_frame(const char *pdata, polariz_t *context);

void polariz_init(polariz_t *contex,
                  cmd_callback_t *cmds);

#endif
