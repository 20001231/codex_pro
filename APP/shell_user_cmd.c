/*
 * @Author       : sansi
 * @Date         : 2022-08-22 09:12:51
 * @LastEditors  : sansi
 * @LastEditTime : 2023-01-05 17:06:25
 * @FilePath     : \bp130\APP\shell_user_cmd.c
 * @brief        :  
 */
#define LOG_TAG "debug"

#include "includes.h"
#include "..\version.h"
#include "..\config\config.h"
#include "rw_flash.h"
#include "shell_cmd_group.h"

extern Shell shell;

/*================================ 日志操作 ================================*/

/***开启/关闭日志***/
SHELL_EXPORT_CMD(SHELL_CMD_PERMISSION(0) | SHELL_CMD_TYPE(SHELL_TYPE_CMD_FUNC) | SHELL_CMD_DISABLE_RETURN, log_en, elog_set_output_enabled, enable / disable log output);

/***日志过滤***/
SHELL_EXPORT_CMD(SHELL_CMD_PERMISSION(0) | SHELL_CMD_TYPE(SHELL_TYPE_CMD_FUNC) | SHELL_CMD_DISABLE_RETURN, log_filter_tag, elog_set_filter_tag, set log filter tag);

//版本信息
static void version(void)
{
    int day, year;
    sscanf(__DATE__, "%*s %d %d", &day, &year);

    shellPrint(&shell, "软件版本: %s"
                       "\r\n编译日期: %d-%02d-%02d"
                       "\r\n设备编号: %s-#%04X",
               VERISION,
               year, MONTH + 1, day,
               DEV_CODE, DEV_NUM);
}
SHELL_EXPORT_CMD(SHELL_CMD_PERMISSION(0) | SHELL_CMD_TYPE(SHELL_TYPE_CMD_FUNC) | SHELL_CMD_DISABLE_RETURN, version, version, version);

//电压信息
static void dis_info(void)
{
    shellPrint(&shell, "\r\n功放电压: %d mv"
                       "\r\nCPU温度: %.1f C"
                       "\r\n",
               p_device->dev_param->mv_amp_work,
               p_device->dev_param->cpu_temp);

    shellPrint(&shell, "运行时间: %s", p_device->interface->get_times_string(p_device->run_times));
}
SHELL_EXPORT_CMD(SHELL_CMD_PERMISSION(0) | SHELL_CMD_TYPE(SHELL_TYPE_CMD_FUNC) | SHELL_CMD_DISABLE_RETURN, dev_info, dis_info, display device information);

extern AdcInfo_T *p_adc1_info;
extern AdcInfo_T *p_adc2_info;
// extern CCMRAM AdcInfo_T *p_ad7888_0,*p_ad7888_1;
static void dis_adc_value(void)
{
    char ch_str[128] = {0};
    char adc_str[4][128] = {0};
    const char *str_adc_head[] = {
        "\r\n------------------------------------- ADC1 -----------------------------------------\r\n",
        "\r\n------------------------------------- ADC2 -----------------------------------------\r\n",
        // "\r\n------------------------------------SPI-ADC1----------------------------------------\r\n",
        // "\r\n------------------------------------SPI-ADC2----------------------------------------\r\n",
    };

    for (size_t i = 0; i < 8; i++)
    {
        sprintf(ch_str + strlen(ch_str), "CH%d\t  ", i);

        sprintf(adc_str[0] + strlen(adc_str[0]), "%4dmv\t", p_adc1_info->value_mv[i]);
        sprintf(adc_str[1] + strlen(adc_str[1]), "%4dmv\t", p_adc2_info->value_mv[i]);
        // sprintf(adc_str[2] + strlen(adc_str[2]), "%4dmv\t", p_ad7888_0->value_mv[i]);
        // sprintf(adc_str[3] + strlen(adc_str[3]), "%4dmv\t", p_ad7888_1->value_mv[i]);
    }

    strncat(ch_str, "\r\n", 2);

    for (size_t i = 0; i < 4; i++)
    {
        strncat(adc_str[i], "\r\n", 2);
        shellWriteString(&shell, str_adc_head[i]);
        shellWriteString(&shell, ch_str);
        shellWriteString(&shell, adc_str[i]);
    }
}
SHELL_EXPORT_CMD(SHELL_CMD_PERMISSION(0) | SHELL_CMD_TYPE(SHELL_TYPE_CMD_FUNC) | SHELL_CMD_DISABLE_RETURN, read_adc, dis_adc_value, display adc voltage);

void dis_amp_info()
{
    const amp_module_t *p_dev = p_device->modules;
    const amp_module_t *p_all = &(p_device->all_module_info);
    const filter_dev_info_t *p_slave = &(p_device->slave_dev);

#define PRT_DEV(dev)       \
    dev->vswr,             \
        dev->forward_dBm,  \
        dev->forward_watt, \
        dev->reverse_dBm,  \
        dev->reverse_watt

    shellWriteString(&shell, "\r\n-------------------------------------amp value-----------------------------------------"
                             "\r\nid\t cur\t temp\r\n");

    char str_info[300] = {0};

    for (uint8_t i = AMP_DR; i < AMP_LAST; i++)
    {
        sprintf(str_info + strlen(str_info), "amp_%d\t %.1f A\t %.1f'C\r\n",
                (i + 1),
                (p_dev + i)->current,
                (p_dev + i)->temp_10X * .1f);
    }
    sprintf(str_info + strlen(str_info), "\r\nall curr: %.1f A   max temp : %.1f'C\r\n", p_all->current, p_all->temp_10X * .1f);

    shellWriteString(&shell, str_info);

    shellWriteString(&shell, "\r\ndev\t voltage\t vswr\t forward\t forward\t reverse\t reverse\r\n");

    shellPrint(&shell, "%s\t %4d mv  \t %.1f  \t %.1f dBm  \t %.1f W  \t %.1f dBm  \t %.1f W\r\n",
               "master", p_device->dev_param->mv_amp_work, PRT_DEV(p_all));

//    shellPrint(&shell, "%s\t %4d v   \t %.1f  \t %.1f dBm  \t %.1f W  \t %.1f dBm  \t %.1f W\r\n",
//               "alc&mgc", p_slave->voltage, PRT_DEV(p_slave));

    shellWriteString(&shell, "\r\n---------------------other param-------------------------"
                             "\r\nvswr\t  pin\t\t  mgc\t  alc\t");
    shellPrint(&shell, "\r\n%.1f:1\t  %.1fdBm\t  %d\t  %.1fdBm\t",
               comput_vswr(p_all->forward_watt, p_all->reverse_watt, 1), p_device->pin_dBm, p_device->mgc_2x, p_device->alc_10x * .1f);

#undef PRT_DEV
}

void dis_amp_status()
{
    #define PROTECT_BITS 5
    const amp_module_t *p_dev = p_device->modules;
    const amp_module_t *p_all = &(p_device->all_module_info);
    shellWriteString(&shell, "\r\n---------------------amp status-------------------------"
                             "\r\nid\t temp\t curr\t vswr\t hard\t ov  \t\r\n");

    for (size_t i = 0; i < 7; i++)
    {
        // 1 + N ==> id + N bits
        for (size_t j = 0; j < 1 + PROTECT_BITS; j++)
        {
            uint8_t bits = (p_dev + i)->sr.word;
            uint8_t d = (j == 0) ? (i + 1) : (!!(bits & SS_BIT(j - 1)));
            shellPrint(&shell, "%d\t  ", d);
        }
        shellWriteString(&shell, "\r\n");
    }

    for (size_t j = 0; j < 1 + PROTECT_BITS; j++)
    {
        uint8_t bits = p_all->sr.word;
        if (j)
        {
            shellPrint(&shell, "%d\t  ", !!(bits & SS_BIT(j - 1)));
        }
        else
        {
            shellWriteString(&shell, "all\t  ");
        }
    }
    #undef PROTECT_BITS

    //uint16_t status = p_device->alarm_reg.word_16;

    // shellWriteString(&shell, "\r\n---------------------protocol status-------------------------"
    //                          "\r\namp1\t amp2\t amp3\t amp4\t amp5\t amp6\t ampDR\t ---\t\r\n");

    // for (size_t i = 0; i < 16; i++)
    // {
    //     //shellPrint(&shell, "%d\t  ", !!(status & SS_BIT(i)));
    //     if (i == 7)
    //     {
    //         shellWriteString(&shell, "\r\n\r\ndcpwr\t pin\t pwr3dB\t slave\t ant\t ---\t ---\t ---\t\r\n");
    //     }
    // }
}

void cb_dis_amp_info(uint8_t code)
{

    switch (code)
    {
    case 'i':
    {
        dis_amp_info();
        break;
    }

    case 's':
    {
        dis_amp_status();
        break;
    }

    default:
    {
        shellWriteString(&shell,
                         "\r\n/*********************error parameter*********************/\r\n"
                         "\r\n's' ---> status"
                         "\r\n'i' ---> information"
                         "\r\n");
        break;
    }
    }
}
SHELL_EXPORT_CMD(SHELL_CMD_PERMISSION(0) | SHELL_CMD_TYPE(SHELL_TYPE_CMD_FUNC) | SHELL_CMD_DISABLE_RETURN, amp_info, cb_dis_amp_info, display AMP info);

//static void write_gpio(int gpio, int pin, int s)
//{
//    static GPIO_TypeDef *GPIOx[] = {GPIOA, GPIOB, GPIOC, GPIOD, GPIOE, GPIOF, GPIOG, GPIOH, GPIOI, GPIOJ, GPIOK};
//    uint32_t gpio_pin, gpio_port;
//    s = (s == 0) ? 0 : 1;
//    if (gpio <= 'K' && gpio >= 'A' && (pin <= 15 && pin >= 0))
//    {
//        gpio_port = gpio - 'A';
//        gpio_pin = 0x01 << pin;
//        HAL_GPIO_WritePin(GPIOx[gpio_port], gpio_pin, s);
//        shellPrint(&shell, "P%c%d is :%d", gpio, pin, s);
//        return;
//    }
//    shellWriteString(&shell, "设置错误.");
//}
//SHELL_EXPORT_CMD(SHELL_CMD_PERMISSION(0) | SHELL_CMD_TYPE(SHELL_TYPE_CMD_FUNC) | SHELL_CMD_DISABLE_RETURN, write_gpio, write_gpio, write all gpio);

//参数设置
void set_some_param(uint8_t cmd, int data)
{
    switch (cmd)
    {
    // case 0x00:
    //     p_device->dev_param->sr.bits.CAL_PWR = !!data;
    //     shellPrint(&shell, "CAL model :%d", p_device->dev_param->sr.bits.CAL_PWR);
    //     break;
    //'t' = 116 = 0x74
    // case 't':
    // {
    //     uint8_t att_hex = data & 0xff;       

    //     set_att_gpio(att_hex);
    //     shellPrint(&shell, "att is: 0x%02x", att_hex);
    //     break;
    // }

    case 0x80:
    {
        p_device->dev_param->ctrl_reg.word = data & 0xff;
        shellPrint(&shell, "procted value is 0x%04x", p_device->dev_param->ctrl_reg.word);
        break;
    }

    default:
        shellWriteString(&shell, "/****************error param****************/");
        shellWriteString(&shell,
                         "\r\n 128--->set procted reg");
    }
}

SHELL_EXPORT_CMD(SHELL_CMD_PERMISSION(0) | SHELL_CMD_TYPE(SHELL_TYPE_CMD_FUNC) | SHELL_CMD_DISABLE_RETURN,
                 setSomeParam, set_some_param, set some info);

// //校准
// void auto_cal_data(void)
// {
//     uint16_t f_mv = 0, r_mv = 0;
//     float f_dBm = 0, r_dBm = 0;

//     f_mv = p_adc1_info->value_mv[1];
//     f_dBm = p_device->all_module_info.forward_dBm;

//     r_mv = p_adc1_info->value_mv[2];
//     r_dBm = p_device->all_module_info.reverse_dBm;

//     shellPrint(&shell, "%d,%d,%.2f,%.2f", f_mv, r_mv, f_dBm, r_dBm);
// }
// SHELL_EXPORT_CMD(SHELL_CMD_PERMISSION(0) | SHELL_CMD_TYPE(SHELL_TYPE_CMD_FUNC) | SHELL_CMD_DISABLE_RETURN, AutoCalData, auto_cal_data, only auto cal use);

//日志等级
static void elog_filter_lvl(uint8_t lvl)
{
    if (lvl <= 5)
    {
        elog_set_filter_lvl(lvl);
    }
    else
    {
        shellWriteString(&shell, "日志等级设置错误.");
    }
}

SHELL_EXPORT_CMD(SHELL_CMD_PERMISSION(0) | SHELL_CMD_TYPE(SHELL_TYPE_CMD_FUNC) | SHELL_CMD_DISABLE_RETURN | SHELL_CMD_ENABLE_UNCHECKED,
                 log_filter_lvl, elog_filter_lvl, set log filter lvl(<= 5));

//写Flash
SHELL_EXPORT_CMD(SHELL_CMD_PERMISSION(0) | SHELL_CMD_TYPE(SHELL_TYPE_CMD_FUNC) | SHELL_CMD_DISABLE_RETURN, SaveToFlash, write_info, save data to flash);


//复位系统
static void _rst_sys()
{
    //exec_slave_cmds(S_RST, 0);
    soft_reset_mcu();
}
SHELL_EXPORT_CMD(SHELL_CMD_PERMISSION(0) | SHELL_CMD_TYPE(SHELL_TYPE_CMD_FUNC) | SHELL_CMD_DISABLE_RETURN, reset_sys, _rst_sys, reset system);

//停止日志
SHELL_EXPORT_KEY(SHELL_CMD_PERMISSION(0) | SHELL_CMD_TYPE(SHELL_TYPE_KEY), 0x03000000, elog_stop, ctrl + c);


static void init_flash(void)
{
    init_flash_info('y');
}
SHELL_EXPORT_CMD(SHELL_CMD_PERMISSION(0) | SHELL_CMD_TYPE(SHELL_TYPE_CMD_FUNC) | SHELL_CMD_DISABLE_RETURN, init_flash, init_flash,init flash);


// ShellCommand save_param_gp[] = {
//     SHELL_CMD_GROUP_ITEM(SHELL_TYPE_CMD_FUNC, -i, set_rpwr_param, set pin kx + b),
//     SHELL_CMD_GROUP_ITEM(SHELL_TYPE_CMD_FUNC, -f, set_pout_param, set pout and rpwr kx + b),
//     SHELL_CMD_GROUP_ITEM(SHELL_TYPE_CMD_FUNC, -r, set_rpwr_param, set rpwr kx + b),

//     SHELL_CMD_GROUP_ITEM(SHELL_TYPE_CMD_FUNC, -os, set_vswr_th, set over vswr threshold 10x),
//     SHELL_CMD_GROUP_ITEM(SHELL_TYPE_CMD_FUNC, -oc, set_vswr_th, set over curr threshold 10x),

//     SHELL_CMD_GROUP_ITEM(SHELL_TYPE_CMD_FUNC, -alc, set_alc_range, set alc range),
//     SHELL_CMD_GROUP_ITEM(SHELL_TYPE_CMD_FUNC, -mgc, set_mgc_range, set mgc max),

//     SHELL_CMD_GROUP_END()
// };

// SHELL_EXPORT_CMD_GROUP(SHELL_CMD_PERMISSION(0) | SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN) | SHELL_CMD_DISABLE_RETURN,
//                        setSaveParam, save_param_gp, set some param to flash);


// static void dis_detect_param(void)
// {
//     float *kxb = NULL;
//     shellWriteString(&shell, "\r\n---------------------detect param-------------------------"
//                              "\r\nid\t    k\t\t   b");

//     kxb = p_dev_storage_info->pin_kb;
//     shellPrint(&shell, "\r\npin \t%.4f\t\t%.4f", kxb[0], kxb[1]);

//     kxb = p_dev_storage_info->fwd_kb;
//     shellPrint(&shell, "\r\npout\t%.4f\t\t%.4f", kxb[0], kxb[1]);

//     kxb = p_dev_storage_info->rev_kb;
//     shellPrint(&shell, "\r\nrpwr\t%.4f\t\t%.4f", kxb[0], kxb[1]);
// }

// static void dis_th_info(void)
// {
//     shellWriteString(&shell, "\r\n--------------------threshold param------------------------"
//                              "\r\nid\tparam");

//     shellPrint(&shell, "\r\nvswr\t%.2f", p_dev_storage_info->vswr_th_10x / 10.0f);
//     shellPrint(&shell, "\r\ncurr\t%.2f", p_dev_storage_info->ocurr_th_10x / 10.0f);
// }

// static void dis_ctrl_info(void)
// {
//     shellWriteString(&shell, "\r\n----------------------ctrl param--------------------------"
//                              "\r\nid\tmin\tmax");

//     uint8_t *arg = p_dev_storage_info->alc_th;
//     shellPrint(&shell, "\r\nalc\t%d\t%d", arg[0], arg[1]);
//     arg = p_dev_storage_info->mgc_max;
//     shellPrint(&shell, "\r\nmgc\t%d\t%d", arg[0], arg[1]);
// }


// ShellCommand dis_param_gp[] =
// {
//     SHELL_CMD_GROUP_ITEM(SHELL_TYPE_CMD_FUNC, -dt, dis_detect_param, get all kx+b),
//     SHELL_CMD_GROUP_ITEM(SHELL_TYPE_CMD_FUNC, -th, dis_th_info, get threshold param),
//     SHELL_CMD_GROUP_ITEM(SHELL_TYPE_CMD_FUNC, -c, dis_ctrl_info, get ctrl param),
//     SHELL_CMD_GROUP_END()
// };

// SHELL_EXPORT_CMD_GROUP(SHELL_CMD_PERMISSION(0) | SHELL_CMD_TYPE(SHELL_TYPE_CMD_MAIN) | SHELL_CMD_DISABLE_RETURN,
//                        getSaveParam, dis_param_gp, get some param);
