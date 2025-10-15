/*
 * @Author       : sansi
 * @Date         : 2021-10-20 16:25:16
 * @LastEditors  : sansi
 * @LastEditTime : 2023-01-31 14:49:29
 * @FilePath     : \MDK-ARMd:\hqf\code\2023\bp130\APP\user_cmds.c
 * @brief        :
 */
#define LOG_TAG "user_cmds"
#include "includes.h"
#include "cmsis_os2.h" // ::CMSIS:RTOS2
#include "..\config\config.h"
#include "rw_flash.h"
#include "rw_conf.h"
#include "..\version.h"

#define PROTOCOL_VER (190u)
#pragma pack(1)
typedef struct _reply_info_t
{
    uint16_t head;
    uint8_t frame_len;
    uint8_t ctrl_code;
    uint8_t addr;
    uint16_t forward_dBm;
    uint16_t reverse_dBm;
    uint16_t vswr;
    int16_t temperature;
    uint16_t current;

    uint16_t check;
    uint16_t tail;
} reply_info_t;


typedef struct _adc_info_t
{
    uint16_t head;
    uint8_t frame_len;
    uint8_t ctrl_code;
    uint8_t addr;
    uint16_t adc0[8];
    uint16_t adc1[8];
    uint16_t spi0[8];
    uint16_t spi1[8];

    uint16_t check;
    uint16_t tail;
}adc_info_t;


#pragma pack()

static size_t parser_read(const uint8_t *data, size_t len)
{
    return lwrb_write(p_bp_paeser->lwrb_buff, (uint8_t *)data, len);
}

static size_t parser_write(const uint8_t *data, size_t len)
{
#ifdef RS_485
    gpio_bit_set(SP485_RE_GPIO_Port, SP485_RE_Pin);
#endif
    
#ifdef COM_UART
    SS_UART_Transmit(COM_UART.usart_periph, (uint8_t *)data, len);
#endif
    
#ifdef RS_485
    while(RESET ==  usart_flag_get(COM_UART.usart_periph,USART_FLAG_TC));
    usart_flag_clear(USART0, USART_FLAG_TC);
    gpio_bit_reset(SP485_RE_GPIO_Port, SP485_RE_Pin);
#endif
    return len;
}

bp_interface_t m_interface = {
    .read = parser_read,
    .write = parser_write,
};

/**
 * @brief    设置ALC的值
 * @param    {uint8_t} code
 * @param    {uint8_t} *data
 * @param    {uint8_t} len
 * @return   {*}
 * @author   sansi
 */
static void set_alc(uint8_t code, const uint8_t *data, uint8_t len)
{
    uint16_t alc_value = *((uint16_t *)data);

    uint16_t low_th = p_dev_storage_info->alc_th[0] * 10;
    uint16_t high_th = p_dev_storage_info->alc_th[1] * 10;

    if(!p_device->sys_ctrl_reg.bits.ALC_ENABLE)
    {
        return;
    }

    uint16_t dbm_2_bin(uint16_t dBm_10x);

    //ALC的值有一个范围
    if ((alc_value >= low_th) && (alc_value <= high_th))
    {
        p_device->alc_10x = alc_value;

        uint8_t send[] = {0x7E, 0x7E, 0x09, 0x9a, 0x00, 0x00, 0x00, 0x0A, 0x0D};
        send[4] = p_device->rs485_addr;

        uint16_t sum_16 = check_sum_16(send + 2, 9 - 6);

        send[9 - 4] = sum_16 & 0xff;
        send[9 - 3] = (sum_16 >> 8) & 0xff;
        m_interface.write(send, sizeof(send));

    }
    else
    {
        log_e("alc value over range.%.1f", alc_value / 10.0f);
    }
}

static void set_slave_att(uint16_t att_hex)
{
//    uint16_t mgc_value = att_hex / 2; // 0.5dB 步进,协议为0.25dB步进
//    p_device->mgc_2x = mgc_value;

//    if (p_device->slave_dev.sr.bits.lock == 0)
//    {
//        uint32_t tmp = SCMD_MGC;
//        osMessageQueuePut(Slave_MsgQueue_id, &tmp, 10U, 0U);
//        p_device->slave_dev.last_cmd = SCMD_MGC;
//        log_v("send mgc MessageQueue");
//    }
//    else
//    {
//        log_v("not send mgc MessageQueue,slave ctrl locked");
//    }
}

static void set_master_att(uint16_t att_hex)
{
    set_att(att_hex);

    uint8_t send[] = {0x7E, 0x7E, 0x09, 0x90, 0x00, 0x00, 0x00, 0x0A, 0x0D};

    send[4] = p_device->rs485_addr;

    uint16_t sum_16 = check_sum_16(send + 2, 9 - 6);

    send[9 - 4] = sum_16 & 0xff;
    send[9 - 3] = (sum_16 >> 8) & 0xff;
    m_interface.write(send, sizeof(send));
}

/**
 * @brief    设置设备增益，即设置衰减
 * @param    {uint8_t} code
 * @param    {uint8_t} *data
 * @param    {uint8_t} len
 * @return   {*}
 * @author   sansi
 */
static void set_gain(uint8_t code, const uint8_t *data, uint8_t len)
{
    // data=10--->data/4-->2.5dB
    uint8_t att_hex = *((uint8_t *)data);
    uint16_t mgc_max = p_dev_storage_info->mgc_max[0] * 4;

    // if MGC function is disableed
    if(!p_device->sys_ctrl_reg.bits.MGC_ENABLE)
    {
        return;
    }

    if ((att_hex <= mgc_max)) // 0.5dB 步进,协议为0.25dB步进
    {

    }
    else
    {
        log_e("mgc value over range.%.1f", att_hex * 0.25f);
    }
}

/**
 * @brief    返回设备状态，即整机的状态
 * @param    {uint8_t} code
 * @param    {uint8_t} *data
 * @param    {uint8_t} len
 * @return   {*}
 * @author   sansi
 */
static void reply_amp_status(uint8_t code, const uint8_t *data, uint8_t len)
{
    uint8_t send[] = {0x7e, 0x7e, 0x0a, 0x83, 0x00, 0x00, 0x00, 0x00, 0x0a, 0x0d};
    send[4] = p_device->rs485_addr;
    send[5] = p_device->all_module_info.sr.word;

    uint16_t sum_16 = check_sum_16(send + 2, 10 - 6);

    send[10 - 4] = sum_16 & 0xff;
    send[10 - 3] = (sum_16 >> 8) & 0xff;

    m_interface.write((const uint8_t *)send, sizeof(send));
    log_v(m_interface.cmd_translate(code));
}

/**
 * @brief    返回设备信息，即整机的信息
 * @param    {uint8_t} code
 * @param    {uint8_t} *data
 * @param    {uint8_t} len
 * @return   {*}
 * @author   sansi
 */
static void reply_amp_info(uint8_t code, const uint8_t *data, uint8_t len)
{
    amp_module_t *p_all = &p_device->all_module_info;
    reply_info_t send = {

        .head = 0x7e7e,
        .tail = 0x0d0a,
        .frame_len = sizeof(send),
        .ctrl_code = 0x82,
        .addr = p_device->rs485_addr,
        .forward_dBm = p_all->forward_dBm * 10,
        .reverse_dBm = p_all->reverse_dBm * 10,
        .vswr = p_all->vswr * 10,
        .temperature = p_all->temp_10X,
        .current = p_device->dev_param->curr_all * 10,
    };

    send.check = check_sum_16(&send.frame_len, send.frame_len - 6);

    m_interface.write((const uint8_t *)&send, sizeof(send));
    log_v(m_interface.cmd_translate(code));
}

/**
 * @brief    握手
 * @param    {uint8_t} code
 * @param    {uint8_t} *data
 * @param    {uint8_t} len
 * @return   {*}
 * @author   sansi
 */
static void cb_shake_hands(uint8_t code, const uint8_t *data, uint8_t len)
{
    uint8_t send[] = {0x7E, 0x7E, 0x09, 0x81, 0x00, 0x00, 0x00, 0x0A, 0x0D};
    send[4] = p_device->rs485_addr;

    uint16_t sum_16 = check_sum_16(send + 2, 9 - 6);

    send[9 - 4] = sum_16 & 0xff;
    send[9 - 3] = (sum_16 >> 8) & 0xff;
    m_interface.write(send, sizeof(send));
    log_v(m_interface.cmd_translate(code));
}

/**
 * @brief    存储到Flash
 * @param    {uint8_t} code
 * @param    {uint8_t} *data
 * @param    {uint8_t} len
 * @return   {*}
 * @author   sansi
 */
static void cb_save_2_flash(uint8_t code, const uint8_t *data, uint8_t len)
{
    uint8_t send[] = {0x7E, 0x7E, 0x09, 0xa0, 0x00, 0x00, 0x00, 0x0A, 0x0D};
    write_info();
    send[4] = p_device->rs485_addr;

    uint16_t sum_16 = check_sum_16(send + 2, 9 - 6);

    send[9 - 4] = sum_16 & 0xff;
    send[9 - 3] = (sum_16 >> 8) & 0xff;
    m_interface.write(send, sizeof(send));
    log_v(m_interface.cmd_translate(code));
}

/**
 * @brief    配置信息处理
 * @param    {uint8_t} code
 * @param    {uint8_t} *data
 * @param    {uint8_t} len
 * @return   {*}
 * @author   sansi
 */
static void cb_conf_info(uint8_t code, const uint8_t *data, uint8_t len)
{
    uint8_t wr_cmd = data[0], conf_cmd = data[1], rdata_len = 0, all_len = 0;
    conf_cb w_cb = NULL, r_cb = NULL;

    static uint8_t send_buf[65] = {0};
    static uint64_t data_buf[8] = {0};

    memset(send_buf, 0, sizeof(send_buf));

    //固定数据段
    memcpy(send_buf, (uint8_t[]){0x7E, 0x7E, 0x00, 0xa1, p_device->rs485_addr}, 5);

    if (wr_cmd == CONF_WRITE)
    {
        conf_cb w_cb = conf_cb_map[CONF_WRITE-CONF_WRITE][conf_cmd];

        if (w_cb)
        {
            memcpy(data_buf, (uint8_t *)data + 2, len - 2);
            w_cb((uint8_t *)data_buf, len - 2);
        }
    }

    r_cb = conf_cb_map[CONF_READ-CONF_WRITE][conf_cmd];

    rdata_len = r_cb((uint8_t *)data_buf, len - 2);

    memcpy(send_buf + 6, data_buf, rdata_len);

    all_len = rdata_len + 8 + 2;

    send_buf[2] = all_len;
    send_buf[5] = conf_cmd;

    uint16_t sum_16 = check_sum_16(send_buf + 2, all_len - 6);

    send_buf[all_len - 4] = sum_16 & 0xff;
    send_buf[all_len - 3] = (sum_16 >> 8) & 0xff;

    send_buf[all_len - 2] = 0x0a;
    send_buf[all_len - 1] = 0x0d;

    m_interface.write(send_buf, all_len);

    log_v(m_interface.cmd_translate(code));
}

static void cb_set_amp_en(uint8_t code, const uint8_t *data, uint8_t len)
{
    uint8_t en = *data;

    uint8_t opc_err[] = {0x7e, 0x7e, 0x0a, 0x95, 0x00, 0x01, 0x9f, 0x00, 0x0a, 0x0d};
    uint8_t opc_ok[] = {0x7e, 0x7e, 0x0a, 0x95, 0x00, 0x00, 0x9e, 0x00, 0x0a, 0x0d};

    //设备处于保护状态禁止操作使能
    if (get_dev_protect_status())
    {
        opc_err[4] = p_device->rs485_addr;

        uint16_t sum_16 = check_sum_16(opc_err + 2, 10 - 6);

        opc_err[10 - 4] = sum_16 & 0xff;
        opc_err[10 - 3] = (sum_16 >> 8) & 0xff;
        m_interface.write(opc_err, sizeof(opc_err));
        log_e(m_interface.cmd_translate(code));
        return;
    }

    set_amp_en_gpio(en);

    opc_ok[4] = p_device->rs485_addr;

    uint16_t sum_16 = check_sum_16(opc_ok + 2, 10 - 6);

    opc_ok[10 - 4] = sum_16 & 0xff;
    opc_ok[10 - 3] = (sum_16 >> 8) & 0xff;
    m_interface.write(opc_ok, sizeof(opc_ok));
    log_v(m_interface.cmd_translate(code));
}

static void cb_get_one_info(uint8_t code, const uint8_t *data, uint8_t len)
{
    uint8_t amp_id = *data;

    uint8_t send[] = {0x7e, 0x7e, 0x12, 0x84, 0x00, 0xff, 0xff, 0xff, 0xff, 0xff, 0x0a, 0x0d};

    if (amp_id >= AMP_LAST)
    {
        log_e("amp id err,id=%d", amp_id);
        return;
    }
    


    send[2] = sizeof(send);
    amp_module_t *module = p_device->modules + amp_id;
    send[4] = p_device->rs485_addr;
    send[5] = module->temp_10X & 0xff;
    send[6] = (module->temp_10X >> 8) & 0xff;
    send[7] = (int8_t)(module->current * 10);

    uint16_t sum_16 = check_sum_16(send + 2, sizeof(send) - 6);
    send[sizeof(send) - 4] = sum_16 & 0xff;
    send[sizeof(send) - 3] = (sum_16 >> 8) & 0xff;

    m_interface.write(send, sizeof(send));

    log_v(m_interface.cmd_translate(code));
}

static void cb_get_one_status(uint8_t code, const uint8_t *data, uint8_t len)
{
    uint8_t amp_id = *data;
    uint8_t send[] = {0x7e, 0x7e, 0x0a, 0x85, 0x00, 0x00, 0x00, 0x00, 0x0a, 0x0d};
    send[2] = sizeof(send);
    if (amp_id >= AMP_LAST)
    {
        log_e("amp id err,id=%d", amp_id);
        return;
    }

    amp_module_t *module = p_device->modules + amp_id;
    send[4] = p_device->rs485_addr;
    send[5] = module->sr.word;

    uint16_t sum_16 = check_sum_16(send + 2, sizeof(send) - 6);

    send[sizeof(send) - 4] = sum_16 & 0xff;
    send[sizeof(send) - 3] = (sum_16 >> 8) & 0xff;

    m_interface.write((const uint8_t *)send, sizeof(send));
    log_v(m_interface.cmd_translate(code));
}

static void cb_rst_dev(uint8_t code, const uint8_t *data, uint8_t len)
{
    uint8_t send[] = {0x7e, 0x7e, 0x09, 0x91, 0x00, 0x99, 0x00, 0x0a, 0x0d};
    send[4] = p_device->rs485_addr;

    uint16_t sum_16 = check_sum_16(send + 2, 9 - 6);

    send[9 - 4] = sum_16 & 0xff;
    send[9 - 3] = (sum_16 >> 8) & 0xff;
    m_interface.write((const uint8_t *)send, sizeof(send));

    log_v(m_interface.cmd_translate(code));
    
    soft_reset_mcu();
}

static void cb_fan_ctrl(uint8_t code, const uint8_t *data, uint8_t len)
{
    uint8_t mode = data[0];
    uint8_t duty = data[1];

    uint8_t opc_ok[] = {0x7e, 0x7e, 0x0a, 0x96, 0x00, 0x00, 0x9f, 0x00, 0x0a, 0x0d};
    uint8_t opc_err[] = {0x7e, 0x7e, 0x0a, 0x96, 0x01, 0x00, 0xa0, 0x00, 0x0a, 0x0d};

    if ((mode >= 3) || (duty > 99))
    {
        opc_err[4] = p_device->rs485_addr;

        uint16_t sum_16 = check_sum_16(opc_err + 2, 10 - 6);

        opc_err[10 - 4] = sum_16 & 0xff;
        opc_err[10 - 3] = (sum_16 >> 8) & 0xff;
        m_interface.write(opc_err, sizeof(opc_err));

        log_e("fan ctrl err, arg: mode:%d,duty:%d", mode, duty);

        return;
    }

    //手动控制
    if (mode == 2)
    {
        p_device->dev_param->sr.bits.FAN_CTRL = 1;
        p_device->dev_param->fan_duty = duty;
        p_device->interface->set_fan_pwm(0);
    }
    else
    {
        p_device->sys_ctrl_reg.bits.FAN_CTRL_MODE = mode;
    }
    opc_ok[4] = p_device->rs485_addr;

    uint16_t sum_16 = check_sum_16(opc_ok + 2, 10 - 6);

    opc_ok[10 - 4] = sum_16 & 0xff;
    opc_ok[10 - 3] = (sum_16 >> 8) & 0xff;
    m_interface.write(opc_ok, sizeof(opc_ok));

    log_v(m_interface.cmd_translate(code));
}


static void cb_read_adc_volt(uint8_t code, const uint8_t *data, uint8_t len)
{

    extern AdcInfo_T *p_adc1_info;
    extern AdcInfo_T *p_adc2_info;

    static adc_info_t adc_info={0};

    adc_info.head = 0x7e7e;
    adc_info.tail = 0x0d0a;
    adc_info.frame_len = sizeof(adc_info);
    adc_info.ctrl_code = 0xb0;
    adc_info.addr = p_device->rs485_addr;
    /******************************************
    adc0[0] :驱动电流
    adc0[1] :驱动温度
    adc0[2] :系统电压
    adc0[3] :ARM温度
    
    adc1[0]:正向
    adc1[1]:反向
    adc1[2]:输入
                            
    adc_info.spi0：温度
    adc_info.spi1：电流
    *******************************************/
    adc_info.adc0[0] = p_adc2_info->value_mv[0];
    adc_info.adc0[1] = p_adc2_info->value_mv[1];
    adc_info.adc0[2] = p_adc2_info->value_mv[4];
    adc_info.adc0[3] = p_adc1_info->value_mv[8];

    adc_info.adc1[0] = p_adc2_info->value_mv[2];
    adc_info.adc1[1] = p_adc2_info->value_mv[3];
    adc_info.adc1[2] = 0;


//    memcpy(adc_info.adc0, &p_adc1_info->value_mv[2], 2 * 4);
//    memcpy(adc_info.adc1, p_adc2_info->value_mv, 2 * 8);


    //没有ad7888

    memcpy(adc_info.spi0, &p_adc1_info->value_mv[4], 2 * 4);
    memcpy(adc_info.spi1, &p_adc1_info->value_mv[0], 2 * 4);
    
//    adc_info.spi0[0] = p_adc1_info->value_mv[0];
//    adc_info.spi1[0] = p_adc1_info->value_mv[1];

    adc_info.check = check_sum_16(&adc_info.frame_len, adc_info.frame_len - 6);

    m_interface.write((const uint8_t *)&adc_info, sizeof(adc_info));
    log_v(m_interface.cmd_translate(code));

}

static void cb_read_pin(uint8_t code, const uint8_t *data, uint8_t len)
{
    uint8_t send[] = {0x7e, 0x7e, 0x0b, 0x86, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0a, 0x0d};

    int16_t pin_10x = p_device->pin_dBm * 10;
    send[4] = p_device->rs485_addr;
    send[5] = pin_10x & 0xff;
    send[6] = (pin_10x >> 8) & 0xff;

    uint16_t sum_16 = check_sum_16(send + 2, sizeof(send) - 6);

    send[sizeof(send) - 4] = sum_16 & 0xff;
    send[sizeof(send) - 3] = (sum_16 >> 8) & 0xff;

    m_interface.write((const uint8_t *)send, sizeof(send));
    log_v(m_interface.cmd_translate(code));
}

static void cb_vswr_sw(uint8_t code, const uint8_t *data, uint8_t len)
{
    uint8_t vsrw_en = *data;

    uint8_t opc_ok[] = {0x7e, 0x7e, 0x09, 0x97, 0x00, 0x9f, 0x00, 0x0a, 0x0d};
    
    if(vsrw_en == 0x01)
    {
        p_dev_storage_info->protected_th[1] = 200;
        p_dev_storage_info->vswr_sw = 1;
    }
    else
        p_dev_storage_info->vswr_sw = 0;
     
    opc_ok[4] = p_device->rs485_addr;

    uint16_t sum_16 = check_sum_16(opc_ok + 2, 9 - 6);

    opc_ok[9 - 4] = sum_16 & 0xff;
    opc_ok[9 - 3] = (sum_16 >> 8) & 0xff;
    m_interface.write(opc_ok, sizeof(opc_ok));
    log_v(m_interface.cmd_translate(code));
}

static void cb_read_in_version(uint8_t code, const uint8_t *data, uint8_t len)
{
    uint8_t send_buf[64] = {0};

    uint8_t frame_len = 20 + 9;

    //固定数据段
    memcpy(send_buf, (uint8_t[]){0x7E, 0x7E, 0x00, 0xb1, p_device->rs485_addr}, 5);

    memcpy(send_buf + 4, VERISION, sizeof(VERISION));

    send_buf[2] = frame_len;



    uint16_t sum_16 = check_sum_16(send_buf + 2, frame_len - 6);

    send_buf[frame_len - 4] = sum_16 & 0xff;
    send_buf[frame_len - 3] = (sum_16 >> 8) & 0xff;

    send_buf[frame_len - 2] = 0x0a;
    send_buf[frame_len - 1] = 0x0d;

    m_interface.write(send_buf, frame_len);

    log_v(m_interface.cmd_translate(code));


}

/**
 * @brief    读取协议版本
 * @param    {uint8_t} code
 * @param    {uint8_t} *data
 * @param    {uint8_t} len
 * @return   {*}
 * @author   sansi
 */
static void cb_protocol_ver(uint8_t code, const uint8_t *data, uint8_t len)
{
    uint8_t send[] = {0x7E, 0x7E, (8 + 3), 0x80, p_device->rs485_addr, 0x55, 0x55, 0x66, 0x66, 0x0A, 0x0D};

    uint8_t frame_len = 8 + 3;
    
    send[5] = PROTOCOL_VER & 0xff;
    send[6] = (PROTOCOL_VER >> 8) & 0xff;

    uint16_t sum_16 = check_sum_16(send + 2, frame_len - 6);

    send[frame_len - 4] = sum_16 & 0xff;
    send[frame_len - 3] = (sum_16 >> 8) & 0xff;

    m_interface.write(send, frame_len);

    log_v(m_interface.cmd_translate(code));
}

/**
 * @brief    设置DAC (注：原功能设置ALC基准DAC电压)
 * @param    {uint8_t} code
 * @param    {uint8_t} *data
 * @param    {uint8_t} len
 * @return   {*}
 * @author   sansi
 */
static void cb_set_alc_dac(uint8_t code, const uint8_t *data, uint8_t len)
{
    uint16_t dac = *((uint16_t*)data);
    uint8_t chal = *((uint8_t*)(data+0));
    if(dac > 3300)
      dac = 3300;
//    Dac_output(chal, dac);
    Set_DAC_Value(dac);
    uint8_t opc_ok[] = {0x7e, 0x7e, 0x09, 0x99, 0x00, 0xa1, 0x00, 0x0a, 0x0d};
    
    opc_ok[4] = p_device->rs485_addr;

    uint16_t sum_16 = check_sum_16(opc_ok + 2, 9 - 6);

    opc_ok[9 - 4] = sum_16 & 0xff;
    opc_ok[9 - 3] = (sum_16 >> 8) & 0xff;
    m_interface.write(opc_ok, sizeof(opc_ok));
}

/**
 * @brief    PID校准参数设置
 * @param    {uint8_t} code
 * @param    {uint8_t} *data
 * @param    {uint8_t} len
 * @return   {*}
 * @author   sansi
 */
static void cb_pid_alc_ctrl(uint8_t code, const uint8_t *data, uint8_t len)
{
    uint8_t wr_cmd = data[0], rdata_len = 0, all_len = 0;
    float *p_kxb = &p_dev_storage_info->P;
    static uint8_t send_buf[64] = {0};
    static uint64_t data_buf[8] = {0};

    memset(send_buf, 0, sizeof(send_buf));

    //固定数据段
    memcpy(send_buf, (uint8_t[]){0x7E, 0x7E, 0x00, 0xa2, p_device->rs485_addr}, 5);
    len = 30;
    if (wr_cmd == CONF_WRITE)
    {
        memcpy(data_buf, (uint8_t *)data + 1, len - 1);
        memcpy(p_kxb, data_buf, len - 1);
    }
    if(p_dev_storage_info->ALC_Debug == 1)
        p_dev_storage_info->tx_delay_ms = 500;
    else
        p_dev_storage_info->tx_delay_ms = 100;
    Get_Count_k_b(&p_dev_storage_info->dbm_2_bin,&p_dev_storage_info->bin_2_dbm);
    
//    extern PID_IncTypeDef g_pid;

//    g_pid.Kp = p_dev_storage_info->P;
//    g_pid.Ki = p_dev_storage_info->I;
//    g_pid.Kd = p_dev_storage_info->D;
    
    memcpy(send_buf + 5, p_kxb, len - 1);

    all_len = len + 8;

    send_buf[2] = all_len;
    send_buf[4] = 0xa2;
    
    uint16_t sum_16 = check_sum_16(send_buf + 2, all_len - 6);

    send_buf[all_len - 4] = sum_16 & 0xff;
    send_buf[all_len - 3] = (sum_16 >> 8) & 0xff;

    send_buf[all_len - 2] = 0x0a;
    send_buf[all_len - 1] = 0x0d;

    m_interface.write(send_buf, all_len);

    log_v(m_interface.cmd_translate(code));
}

static void unknow(uint8_t code, const uint8_t *data, uint8_t len)
{
    log_e("code = %02x,未知命令.", code);
}

const bp_command_t bp_commands[] = {
    {.ctrl_code = SET_ALC_VALUE, .callback = set_alc},
    {.ctrl_code = SET_ATT, .callback = set_gain},
    {.ctrl_code = SET_AMP_EN, .callback = cb_set_amp_en},
    {.ctrl_code = READ_MODEL_INFO, .callback = cb_get_one_info},
    {.ctrl_code = READ_MODEL_STATUS, .callback = cb_get_one_status},
    {.ctrl_code = READ_AMP_PIN, .callback = cb_read_pin},
    {.ctrl_code = SET_CONF_INFO, .callback = cb_conf_info},
    {.ctrl_code = SAVE_2_FLASH, .callback = cb_save_2_flash},
    {.ctrl_code = READ_AMP_INFO, .callback = reply_amp_info},
    {.ctrl_code = READ_AMP_STATUS, .callback = reply_amp_status},
    {.ctrl_code = SHAKE_HANDS, .callback = cb_shake_hands},
    {.ctrl_code = READ_ADC_VOLT, .callback = cb_read_adc_volt},
    {.ctrl_code = FAN_CTRL, .callback = cb_fan_ctrl},
    {.ctrl_code = READ_IN_VERSION, .callback = cb_read_in_version},
    {.ctrl_code = OVER_VSWR_SW, .callback = cb_vswr_sw},
    {.ctrl_code = RST_DEV, .callback = cb_rst_dev},
    {.ctrl_code = CMD_PROTOCOL_VER, .callback = cb_protocol_ver},
    {.ctrl_code = HARDWARE_ALC, .callback = cb_set_alc_dac},
    {.ctrl_code = SET_ALC_INFO, .callback = cb_pid_alc_ctrl},
    CTRL_CMD_LIST_END,
};