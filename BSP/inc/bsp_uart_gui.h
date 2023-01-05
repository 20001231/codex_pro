/*
 * @Author       : sansi
 * @Date         : 2021-09-15 09:47:30
 * @LastEditors: sansi
 * @LastEditTime: 2021-11-03 13:43:36
 * @FilePath     : \MDK-ARMd:\hqf\code\BP085_C1\BSP\inc\bsp_uart_gui.h
 * @brief        :  
 */
#ifndef __BSP_UART_GUI_H
#define __BSP_UART_GUI_H

#include "lwrb/lwrb.h"
#include "my_define.h"

typedef void (*void_fun)(void *);
typedef uint16_t (*u16_fun)(const void *);

typedef enum
{
    GUI_UPD_TIME = 0x0400,
    // GUI_SET_ALM_MGC_ARG,
    GUI_UPD_PARTS,
    GUI_ALC,
    GUI_MGC,
    GUI_STATUS,
} uart_gui_event_t;

typedef void (*gui_cb)(uart_gui_event_t, const void *);

typedef struct
{
    lwrb_t *p_fifo_tx; //发送数据缓冲
    void (*queue_push)(uint8_t);

} uart_gui_t;

extern uart_gui_t *p_uart_gui;

void bsp_gui_init(uint8_t *p_rx_buf);

void SetHandShake(void);

void SetTextValue(uint16_t screen_id, uint16_t control_id, uint8_t *str);

void BatchBegin(uint16_t screen_id);

void BatchSetText(uint16_t control_id, uint8_t *strings);

void BatchEnd();

void SetButtonValue(uint16_t screen_id,uint16_t control_id,uint8_t state);
void BatchSetButtonValue(uint16_t control_id,uint8_t state);

void SetProgressValue(uint16_t screen_id,uint16_t control_id,uint32_t value);


#endif
