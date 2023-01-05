#include "parser.h"
#include "main.h"

#ifdef  HAL_SPI_MODULE_ENABLED   
#include "spi.h"
#endif
#include "bsp_ring_fifo.h"
#include <string.h>
#include "..\config\config.h"

CCMRAM polariz_t polariz_context = {0};
CCMRAM static uint8_t send_buf[128] = {0};
CCMRAM static ring_fifo_t send_fifo;

uint16_t check_sum_16(const uint8_t *p, uint16_t size);

void data_to_frame(const char *pdata, polariz_t *context)
{
    struct frame_struct *p_struct = &context->frame;
    p_struct->length = (pdata[2] << 8) | pdata[3];
    if (p_struct->length <= 16)
    {
        return;
    }
    p_struct->main_code = (pdata[4] << 8) | pdata[5];
    p_struct->sub_code = (pdata[6] << 8) | pdata[7];
    p_struct->frame_num = (pdata[8] << 24) | (pdata[9] << 16) | (pdata[10] << 8) | pdata[11];

    if (ARG_CTRL == p_struct->main_code)
    {
        uint32_t data_phase = (pdata[12] << 24) | (pdata[13] << 16) | (pdata[14] << 8) | pdata[15];
        p_struct->phase.word = data_phase;

        uint16_t data_freq = (pdata[16] << 8) | pdata[17];
        p_struct->freq_code.word = data_freq;

        uint32_t data_att = (pdata[18] << 24) | (pdata[19] << 16) | (pdata[20] << 8) | pdata[21];
        p_struct->att.word = data_att;
    }

    p_struct->check_sum = pdata[p_struct->length - 4] << 8 | pdata[p_struct->length - 3];

    if (polariz_context.callback[p_struct->main_code])
    {
        polariz_context.callback[p_struct->main_code](p_struct);
    }
}

const char *cmd_translate(uint16_t cmd)
{
    switch (cmd)
    {
#define X(def, val, str, cbk) \
    case def:                 \
        return str;
        LIST_OF_RX_CMD
#undef X
    default:
        return "Unknown cmd";
    }
}



#define WRITE(data, len) fifo_in(&send_fifo, (uint8_t *)data, len)
#define READ(data, len) fifo_out(&send_fifo, data, len)

static void send_init_req(void)
{
}

static void send_heart_pack(void)
{
    uint16_t sum = 0;
    const uint8_t data_len = 20;
    const uint8_t fixed_data[] = {
        0x7e, 0x7e,
        0x00, data_len,
        0x00, 0xd2,
        0x00, 0x01,
        0x00, 0x00, 0x00, 0x00,

        0x00, 0x01,
        0X00, 0X01

    };

    WRITE(&fixed_data[0], sizeof(fixed_data));

    sum = check_sum_16(&fixed_data[2], sizeof(fixed_data) - 2);

    uint8_t data_tmp[4] = {
        sum >> 8,
        sum & 0xff,
        0x0a, 0x0d};

    WRITE(&data_tmp[0], 4);

    uint8_t send[32] = {0};
    READ(send, data_len);

    polariz_context.write_bytes(send, data_len);
}

void send_chk(void *p_data, uint16_t len, uint16_t main_code)
{
    uint8_t data_seg[6] = {0};
    uint8_t send[64] = {0};
    uint8_t *p_data_tmp = p_data;
    for (size_t i = 0; i < len; i++)
    {
        data_seg[i] = p_data_tmp[len - 1 - i];
    }

    uint16_t sum = 0;
    uint16_t data_len = 16 + len;

    uint8_t fixed_data[] = {
        0x7e, 0x7e,
        (data_len >> 8), (data_len & 0xff),
        (main_code >> 8), (main_code & 0xff),
        0x00, 0x01,
        0x00, 0x00, 0x00, 0x00};

    sum = check_sum_16(&fixed_data[2], sizeof(fixed_data) - 2);
    sum += check_sum_16(&data_seg[0], len);

    WRITE(&fixed_data[0], sizeof(fixed_data));
    WRITE(&data_seg[0], len);

    uint8_t data_tmp[4] = {
        sum >> 8,
        sum & 0xff,
        0x0a, 0x0d};

    WRITE(&data_tmp[0], 4);

    READ(send, data_len);

    polariz_context.write_bytes(send, data_len);
}

uint16_t check_sum_16(const uint8_t *p, uint16_t size)
{
    uint16_t sum = 0;
    for (size_t i = 0; i < size; i++)
    {
        sum += (*(p + i));
    }
    return sum;
}

void spi_send_data(uint8_t *pdata, uint16_t nbytes)
{
//    static uint8_t spi_tx_buf[128] = {0};
//    spi_tx_buf[0] = 0x02;
//    spi_tx_buf[1] = 0x00;
//    spi_tx_buf[2] = 0x00;

//    memcpy(&spi_tx_buf[3], pdata, nbytes);
//    TX_SPI_ENABLE;
//    HAL_SPI_Transmit_DMA(&TX_SPI, spi_tx_buf, (nbytes + 3));
}

void polariz_init(polariz_t *contex,
                  cmd_callback_t *cmds)
{
    contex->callback = cmds;
    contex->write_bytes = spi_send_data;

    contex->heart = send_heart_pack;
    contex->init = send_init_req;
    contex->poweron_fun_check = send_chk;
    contex->period_check = send_chk;

    fifo_init(&send_fifo, send_buf, 128);
}
