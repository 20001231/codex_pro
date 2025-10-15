/*
 * @Author       : sansi
 * @Date         : 2022-09-26 09:52:15
 * @LastEditors  : sansi
 * @LastEditTime : 2022-12-15 11:57:19
 * @FilePath     : \MDK-ARMd:\hqf\code\BP085_C1\APP\rw_conf.c
 * @brief        :  
 */
#include "rw_conf.h"
#include "dev_manage.h"
#include "rw_flash.h"

// static void test_write_mem(uint8_t cmd, uint16_t addr, uint32_t u_data)
// {

//     void *P_wr_addr =  (uint8_t *)p_dev_storage_info + addr;

//     switch (cmd)
//     {
//     case 0: // float
//         *(float *) P_wr_addr = u_data/1e4f;
//         break;
//     case 1://u32
//         *(uint32_t *)P_wr_addr = u_data;
//         break;
//     case 2:
//         *(uint16_t *)P_wr_addr = u_data;
//         break;
//     default:
//         break;
//     }
// }

/**
 * @brief    设置pin检波参数
 * @param    {int} k_1e4
 * @param    {int} b_1e4
 * @return   {*}
 * @author   sansi
 */
static void set_pin_param(int k_1e4, int b_1e4)
{
    float k = k_1e4 / 65536.0f;
    float b = b_1e4 / 65536.0f;

    if (k_1e4)
    {
        p_dev_storage_info->pin_kb[0] = k;
    }
    if (b_1e4)
    {
        p_dev_storage_info->pin_kb[1] = b;
    }
}

/**
 * @brief    设置反向检波参数
 * @param    {int} k_1e4
 * @param    {int} b_1e4
 * @return   {*}
 * @author   sansi
 */
static void set_rpwr_param(int k_1e4, int b_1e4)
{
    float k = k_1e4 / 65536.0f;
    float b = b_1e4 / 65536.0f;

    if (k_1e4)
    {
        p_dev_storage_info->rev_kb[0] = k;
    }

    if (b_1e4)
    {
        p_dev_storage_info->rev_kb[1] = b;
    }
}

/**
 * @brief    设置正向检波参数和反向检波参数
 * @param    {int} k_1e4
 * @param    {int} b_1e4
 * @return   {*}
 * @author   sansi
 */
static void set_pout_param(int k_1e4, int b_1e4)
{
    float k = k_1e4 / 65536.0f;
    float b = b_1e4 / 65536.0f;

    if (k_1e4)
    {
        p_dev_storage_info->fwd_kb[0] = k;
    }

    if (b_1e4)
    {
        p_dev_storage_info->fwd_kb[1] = b;
    }
    set_rpwr_param(k_1e4, b_1e4);
}

/**
 * @brief    设置过驻波阈值
 * @param    {uint16_t} value_10x
 * @return   {*}
 * @author   sansi
 */
static void set_vswr_th(uint16_t value_10x)
{
    //限制最小驻波比1.5以上
    if (value_10x >= 15)
    {
        p_dev_storage_info->protected_th[1] = value_10x;
        update_th_info();
    }
}

/**
 * @brief    设置过流阈值
 * @param    {uint16_t} value_10x
 * @return   {*}
 * @author   sansi
 */
static void set_curr_th(uint16_t value_10x)
{
    //限制最小电流2.5A以上
    p_dev_storage_info->protected_th[2] = value_10x;
    update_th_info();
}

/**
 * @brief    设置ALC的控制范围
 * @param    {uint16_t} low
 * @param    {uint16_t} high
 * @return   {*}
 * @author   sansi
 */
static void set_alc_range(uint16_t low, uint16_t high)
{
    p_dev_storage_info->alc_th[0] = low;
    p_dev_storage_info->alc_th[1] = high;
}

/**
 * @brief    设置mgc的范围，即最大值，最小值默认为0
 * @param    {uint8_t} _1dB
 * @return   {*}
 * @author   sansi
 */
static void set_mgc_range(uint8_t _1dB)
{
    p_dev_storage_info->mgc_max[0] = _1dB;
    p_dev_storage_info->mgc_max[1] = _1dB;
}

/**
 * @brief    设置检波数据，依次为输入、正向、反向
 * @param    {uint8_t} *data
 * @param    {uint8_t} len
 * @return   {*}
 * @author   sansi
 */
static uint8_t set_detect_conf(uint8_t *data, uint8_t len)
{
//    const int32_t *r_data = (int32_t *)data;

//    set_pin_param(r_data[0], r_data[1]);
//    set_pout_param(r_data[2], r_data[3]);
//    set_rpwr_param(r_data[4], r_data[5]);
//    
//    return (sizeof(int32_t) * 6);
    const int size = sizeof(float) * 8;
    float *p_kxb = p_dev_storage_info->pin_kb;
    if (len == size)
    {
        memcpy(p_dev_storage_info->pin_kb, data, size);
        return size;
    }
    return 0;
}


/**
 * @brief    
 * 
 * 
 * 序号  数据类型        说明                 字节数        备注
 *  1.  usigned short   过温阈值               2           单位：0.1C
 *  2.  usigned short   过驻波阈值             2           单位：0.1，最小值1.5
 *  3.  usigned short   模块过流阈值           2           单位：0.1A
 *  4.  usigned short   驱动过流阈值           2           单位：0.1A
 *  5.  usigned short   过激励                 2           单位：0.1dBm
 *  6.  usigned short   功率指示               2           单位：0.1dBm
 *  7.  usigned short   功率异常               2           单位：0.1dBm（预留）
 *  8.  usigned short   电流差异               2           单位：0.1A
 *  9.  usigned short   过压阈值               2           单位：0.1v
 *  10  usigned short   过驻波保护起始功率      2       单位：0.1w
 * 
 * @param    {uint8_t} *data 配置数据
 * @param    {uint8_t} len  配置数据的字节数
 * @return   {*}
 * @author   sansi
 */
static uint8_t set_th_info(uint8_t *data, uint8_t len)
{
    const uint16_t *r_data = (uint16_t *)data;
    const uint8_t data_len = len >> 1;

    p_dev_storage_info->protected_th[0] = r_data[0];

    set_vswr_th(r_data[1]);
    set_curr_th(r_data[2]);

    // 还是得处理一下len，增加鲁棒性
    for (uint8_t i = 3; (i < THRESHOLD_LAST) && (i < data_len); i++)
    {
        p_dev_storage_info->protected_th[i] = r_data[i];
    }

    //更新阈值信息
    update_th_info();
    return (sizeof(uint16_t) * THRESHOLD_LAST);
}

/**
 * @brief    
 * @param    {uint8_t} *data
 * @param    {uint8_t} len
 * @return   {*}
 * @author   sansi
 */
static uint8_t set_alc_conf(uint8_t *data, uint8_t len)
{
    set_alc_range(data[0], data[1]);

    return (sizeof(uint8_t) * 2);
}

/**
 * @brief    
 * @param    {uint8_t} *data
 * @param    {uint8_t} len
 * @return   {*}
 * @author   sansi
 */
static uint8_t set_mgc_conf(uint8_t *data, uint8_t len)
{
    set_mgc_range(data[0]);

    return (sizeof(uint8_t) * 2);
}


/**
 * @brief    get detect parameters Pin, forward and reverse in sequence
 * @param    {uint8_t} *data
 * @param    {uint8_t} len
 * @return   {*}
 * @author   sansi
 */
static uint8_t get_detect_conf(uint8_t *data, uint8_t len)
{
//    int32_t *w_data = (int32_t *)data;
//    float *p_kxb = p_dev_storage_info->pin_kb;
//    for (uint8_t i = 0; i < 6; i++)
//    {
//        w_data[i] = *(p_dev_storage_info->pin_kb + i) * 65536;
//    }

//    return (sizeof(int32_t) * 6);
    const int size = sizeof(float) * 8;
    float *p_kxb = p_dev_storage_info->pin_kb;
    memcpy(data, p_kxb, size);
    return size;
}

/**
 * @brief    get relevant parameters of threshold information
 * @param    {uint8_t} *data
 * @param    {uint8_t} len
 * @return   {*}
 * @author   sansi
 */
static uint8_t get_th_info(uint8_t *data, uint8_t len)
{
    uint16_t *w_data = (uint16_t *)data;

    for (uint8_t i = 0; i < THRESHOLD_LAST; i++)
    {
        w_data[i] = p_dev_storage_info->protected_th[i];
    }

    return (sizeof(uint16_t) * THRESHOLD_LAST);
}

/**
 * @brief    get relevant parameters of alc
 * @param    {uint8_t} *data
 * @param    {uint8_t} len
 * @return   {*}
 * @author   sansi
 */
static uint8_t get_alc_conf(uint8_t *data, uint8_t len)
{
    uint8_t *w_data = data;
    w_data[0] = p_dev_storage_info->alc_th[0];
    w_data[1] = p_dev_storage_info->alc_th[1];

    return (sizeof(uint8_t) * 2);
}

/**
 * @brief    get relevant parameters of mgc
 * @param    {uint8_t} *data
 * @param    {uint8_t} len
 * @return   {*}
 * @author   sansi
 */
static uint8_t get_mgc_conf(uint8_t *data, uint8_t len)
{
    uint8_t *w_data = data;
    w_data[0] = p_dev_storage_info->mgc_max[0];
    w_data[1] = p_dev_storage_info->mgc_max[1];

    return (sizeof(uint8_t) * 2);
}

/**
 * @brief    set relevant parameters of fan and temperature sensor
 * @param    {uint8_t} *data
 * @param    {uint8_t} len
 * @return   {*}
 * @author   sansi
 */
static uint8_t set_fan_ts(uint8_t *data, uint8_t len)
{
//    int32_t *w_data = (int32_t *)data;

//    uint8_t data_len = len >> 2;


//    float *p_kxb = p_dev_storage_info->fan_ctrl_kb;

//    for (uint8_t i = 0; i < 6 && (i < data_len); i++)
//    {
//        p_kxb[i] = *(w_data + i) / 65536;
//    }

//    return (sizeof(int32_t) * 6);
      const int size = sizeof(float) * 6;
      float *p_kxb = p_dev_storage_info->fan_ctrl_kb;

      if (len == size)
      {
          memcpy(p_kxb, data, size);
          return size;
      }
      return 0;
}

/**
 * @brief    get relevant parameters of fan and temperature sensor
 * @param    {uint8_t} *data
 * @param    {uint8_t} len
 * @return   {*}
 * @author   sansi
 */
static uint8_t get_fan_ts(uint8_t *data, uint8_t len)
{
//    int32_t *w_data = (int32_t *)data;
//    float *p_kxb = p_dev_storage_info->fan_ctrl_kb;
//    for (uint8_t i = 0; i < 6; i++)
//    {
//        w_data[i] = *(p_dev_storage_info->fan_ctrl_kb + i) * 65536;
//    }

//    return (sizeof(int32_t) * 6);
    float *p_kxb = p_dev_storage_info->fan_ctrl_kb;
    const int size = sizeof(float) * 6;
    memcpy(data, p_kxb, size);
    return size;
}


/**
 * @brief    set relevant parameters of system settings
 * @param    {uint8_t} *data
 * @param    {uint8_t} len
 * @return   {*}
 * @author   sansi
 */
static uint8_t set_sys_arg(uint8_t *data, uint8_t len)
{
    int32_t *w_data = (int32_t *)data;

    //更新flash参数存储和工作参数
    p_dev_storage_info->sys_ctrl_reg = *w_data;
    p_device->sys_ctrl_reg.word = *w_data;

    return 4;

}

/**
 * @brief    get relevant parameters of system settings
 * @param    {uint8_t} *data
 * @param    {uint8_t} len
 * @return   {*}
 * @author   sansi
 */
static uint8_t get_sys_arg(uint8_t *data, uint8_t len)
{
    int32_t *w_data = (int32_t *)data;

    *w_data = p_dev_storage_info->sys_ctrl_reg;

    return 4;
}

/**
 * @brief    configuration information processing mapping table
 * @return   {*}
 * @author   sansi
 */
conf_cb conf_cb_map[2][CONF_END] = {
    {
        set_detect_conf,
        set_th_info,
        set_alc_conf,
        set_mgc_conf,
        set_fan_ts,
        set_sys_arg,
    },
    {
        get_detect_conf,
        get_th_info,
        get_alc_conf,
        get_mgc_conf,
        get_fan_ts,
        get_sys_arg,
    },
};