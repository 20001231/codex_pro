#include "bsp_uart_gui.h"
#include "includes.h"

static uint8_t gui_fifo_buf[512] = {0};
static ring_fifo_t gui_fifo;

#define SWAP16(x) (((x & 0xff00) >> 8) | ((x & 0xff) << 8))

#define BigLittleSwap32(A) ((((uint32_t)(A)&0xff000000) >> 24) | \
                            (((uint32_t)(A)&0x00ff0000) >> 8) |  \
                            (((uint32_t)(A)&0x0000ff00) << 8) |  \
                            (((uint32_t)(A)&0x000000ff) << 24))

#define TX_8(P1)                            \
    do                                      \
    {                                       \
        uint8_t p = P1;                     \
        fifo_in(p_uart_gui->p_fifo, &p, 1); \
    } while (0)

#define TX_16(P1)                                      \
    do                                                 \
    {                                                  \
        uint16_t p = SWAP16(P1);                       \
        fifo_in(p_uart_gui->p_fifo, (uint8_t *)&p, 2); \
    } while (0)

#define TX_32(P1)                                      \
    do                                                 \
    {                                                  \
        uint32_t p = BigLittleSwap32(P1);              \
        fifo_in(p_uart_gui->p_fifo, (uint8_t *)&p, 4); \
    } while (0);

#define BEGIN_CMD() TX_8(0XEE)
//帧头
#define END_CMD() TX_32(0XFFFCFFFF) //

void SetHandShake()
{
    BEGIN_CMD();
    TX_8(0x04);
    END_CMD();
}

void SetTextValue(uint16_t screen_id, uint16_t control_id, uint8_t *str)
{
    BEGIN_CMD();
    TX_8(0xB1);
    TX_8(0x10);
    TX_16(screen_id);
    TX_16(control_id);
    SendStrings(str);
    END_CMD();
}

/*! 
*  \brief     开始批量更新
*  \param  screen_id 画面ID
*/
void BatchBegin(uint16_t screen_id)
{
    BEGIN_CMD();
    TX_8(0xB1);
    TX_8(0x12);
    TX_16(screen_id);
}

/*! 
*  \brief     批量更新文本控件
*  \param  control_id 控件ID
*  \param  strings 字符串
*/
void BatchSetText(uint16_t control_id, uint8_t *strings)
{
    TX_16(control_id);
    TX_16(GetStringLen(strings));
    SendStrings(strings);
}


void SetTextFloat(uint16_t screen_id,uint16_t control_id,float value,uint8_t precision,uint8_t show_zeros)
{
	uint8_t i = 0;

	BEGIN_CMD();
	TX_8(0xB1);
	TX_8(0x07);
	TX_16(screen_id);
	TX_16(control_id);
	TX_8(0x02);
	TX_8((precision&0x0f)|(show_zeros?0x80:0x00));
	
	for (i=0;i<4;++i)
	{
	 //需要区分大小端
#if(0)
		TX_8(((uint8 *)&value)[i]);
#else
		TX_8(((uint8_t *)&value)[3-i]);
#endif
	}
	END_CMD();
}

/*! 
*  \brief    结束批量更新
*/
void BatchEnd()
{
    END_CMD();
}

static uint16_t get_msg_length(const void *arg)
{
    return fifo_used(p_uart_gui->p_fifo);
}



static void gui_init(void *send,gui_cb p_cb)
{
    fifo_init(p_uart_gui->p_fifo, gui_fifo_buf, sizeof(gui_fifo_buf));
    p_uart_gui->send = send;
    p_uart_gui->cb = p_cb;
}

static uart_gui_t uart_gui =
    {
        .init = gui_init,
        .p_fifo = &gui_fifo,
        .get_length = get_msg_length,
        .cb = NULL};

uart_gui_t *p_uart_gui = &uart_gui;