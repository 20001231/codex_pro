/*
 * @Author       : sansi
 * @Date         : 2021-12-29 13:20:35
 * @LastEditors  : sansi
 * @LastEditTime : 2023-01-11 13:26:22
 * @FilePath     : \MDK-ARMd:\hqf\code\2023\bp130\BSP\src\bsp_protect_reg.c
 * @brief        :
 */
#include "includes.h"
#include "bsp_protect_reg.h"
#include "rw_flash.h"
threshold_info_t threshold = {
    .temp_10x = 850,             // 85 ℃ /0.1℃ 为单位
    .monitor_amp_mv = 44 * 1000, // xx mv为单位
    .vswr_10x = 5,               // 5:1
    .current_10x = 140,          /// 14.0A 0.1A为单位
    .dr_current_10x = 12,        // 1.2A 0.1A单位
    .pin_10x = 13,               // dBm
    .pwr_ctr_10x = 33,           // dBm 功率指示(运行指示)
    .dBm_err_10x = 6,            //功率异常，与设置差6dBm
    .diff_cur_10x = 35,          //模块间电流差异
    .advance_att0_4x = 126,
    .advance_att1_4x = 126
};

void init_threshold_info(void)
{
    p_device->p_threshold_info = &threshold;
}

static uint8_t analog_2_logic(uint8_t amp_id, uint8_t type)
{
    uint8_t value = 0;
    const amp_module_t *p_one_modele = p_device->modules + amp_id;
    const amp_module_t *p_all_module = &(p_device->all_module_info);

    int32_t cmp_val = 0, th_val = 0;

    switch (type)
    {
    case TYPE_TEMP:
        if(p_all_module->sr.bits.OVR_TEMP)
        {
          cmp_val = p_all_module->temp_10X;
          th_val = threshold.temp_10x - 100;
        }
        else
        {
          cmp_val = p_all_module->temp_10X;
          th_val = threshold.temp_10x ;
        }
        break;  

    case TYPE_CURR:
        if (amp_id == AMP_DR)
        {
            cmp_val = p_one_modele->current*10;
            th_val = threshold.dr_current_10x;
        }
        else
        {
            cmp_val = p_one_modele->current*10;
            th_val = threshold.current_10x;
        }

        break;

    case TYPE_VSWR:
//        if(p_dev_storage_info->vswr_sw)
            cmp_val = p_all_module->vswr*10;
//        else
//            cmp_val = 0;
        th_val = threshold.vswr_10x;
        if(cmp_val >= th_val && p_device->led_sta.bits.OVR_VSWR == 0)
            p_device->led_sta.bits.OVR_VSWR = 1;

        break;

    default:
        break;
    }

    if (cmp_val >= th_val) //超过阈值
    {
        value = 1;

    }
    return value;
}

static uint8_t current_diff_read(uint8_t amp_id)
{
    uint8_t value = 0;
    const amp_module_t *p_one_modele = p_device->modules + amp_id;

    int32_t cmp_val = 0, th_val = 0; 
    // 8.0 - 6.0 = 2.0
    cmp_val = (p_device->dev_param->curr_max - p_one_modele->current)*10;
    th_val = threshold.diff_cur_10x;
    // 2.0 <= 3.5--->ok ,,,,, 4.5  >= 3.5 --->err
    if(cmp_val >= th_val)
    {
        value = 1;
    }

    return (value);
}

/**
 * @brief    读取硬件IO口电平
 * @param    {uint8_t} amp_id
 * @return   {*}
 * @author   sansi
 */
static uint8_t read_abnormal_gpio(uint8_t amp_id)
{
    extern const uint32_t abnormal_gpio[AMP_LAST][2];

    uint8_t value = 0;

    if (amp_id < AMP_LAST)
    {
        #if defined(STM32F765xx)
        value = HAL_GPIO_ReadPin((GPIO_TypeDef *)abnormal_gpio[amp_id][0], abnormal_gpio[amp_id][1]);
        #else
        value = gpio_input_bit_get(abnormal_gpio[amp_id][0], abnormal_gpio[amp_id][1]);
        #endif
        
    }

    return value;
}

/**
 * @brief    读取硬件告警电平
 * @param    {void} *arg
 * @return   {*}
 * @author   sansi
 */
uint8_t hardware_read(void *arg)
{
    uint8_t value = 0;
    uint8_t btn_id = ((flex_button_t *)arg)->id;

    flex_button_t *btn = (flex_button_t *)arg;

    if ((ABNORMAL_DR <= btn_id) && (btn_id <= ABNORMAL_8))
    {
        uint8_t amp_id = btn_id - ABNORMAL_DR;
        if ((amp_id < AMP_LAST))
        {
            value = read_abnormal_gpio(amp_id);
        }
    }
    
    return value;
}

uint8_t soft_other_read(void *arg)
{

    uint8_t value = 0;
    int32_t cmp_val = 0, th_val = 0;
    flex_button_t *btn = (flex_button_t *)arg;
    const dev_param_t *other_param = p_device->dev_param;

    switch (btn->id)
    {
    case OVER_VOLT:
        cmp_val = other_param->mv_amp_work;
        th_val = threshold.monitor_amp_mv; //不考虑欠压情况
        break;
    case OVR_PIN:
        cmp_val = p_device->pin_dBm*10;
        th_val = threshold.pin_10x;
        break;

    case PWR_CTR://功率指示
//        cmp_val = p_device->all_module_info.forward_dBm*10;
//        th_val = 0;
    value=gpio_input_bit_get(POWER_ERR_GPIO_PORT, POWER_ERR_PIN);
        if(value == 1)
      value = 1;
        return value;
    case ERR_M_PWR:
    {
        if((p_device->pin_dBm >= -8.0f) && (p_device->dev_param->curr_all >= 3.0f))
        {
            th_val = p_device->all_module_info.forward_dBm ;
        }
        else
        {
          //不保护
            th_val = 60;
        }
        cmp_val = 30.0;
        break;
    }
    case FAN_ALARM:
    {
        //return HAL_GPIO_ReadPin(ALARM_FAN_GPIO_Port,ALARM_FAN_Pin);
        
        return 0;
    }

    default:
        return 0;
    }

    if (cmp_val >= th_val) //超过阈值
    {
        value = 1;
    }
    return value;
}

/**
 * @brief    过驻波如果只有一个模块，将其映射到驱动模块
 * @param    {void} *arg
 * @return   {*}
 * @author   sansi
 */
uint8_t soft_vswr_read(void *arg)
{
    uint8_t value = 0;
    uint8_t btn_id = ((flex_button_t *)arg)->id;

    if ((OVER_VSWR_DR <= btn_id) && (btn_id <= OVER_VSWR_1))
    {
        uint8_t amp_id = btn_id - OVER_VSWR_DR;
        if (amp_id == AMP_DR)
        {
            value = analog_2_logic(amp_id, TYPE_VSWR);
        }
    }
    return (value);
}

uint8_t soft_temp_read(void *arg)
{
    uint8_t value = 0;
    uint8_t btn_id = ((flex_button_t *)arg)->id;

    if ((OVER_TEMP_DR <= btn_id) && (btn_id <= OVER_TEMP_4))
    {
        uint8_t amp_id = btn_id - OVER_TEMP_DR;
        if (amp_id < AMP_LAST)
        {
            value = analog_2_logic(amp_id, TYPE_TEMP);
        }
    }
    return (value);
}

uint8_t soft_current_read(void *arg)
{
    uint8_t value = 0;
    uint8_t btn_id = ((flex_button_t *)arg)->id;

    if ((OVER_CURRENT_DR <= btn_id) && (btn_id <= OVER_CURRENT_4))
    {
        uint8_t amp_id = btn_id - OVER_CURRENT_DR;
        if ((amp_id < AMP_LAST))
        {
            value = analog_2_logic(amp_id, TYPE_CURR);
        }
    }

    return (value);
}

#define SET_AMP_REG(soft_reg)                              \
    if (index < AMP_LAST)                                  \
    {                                                      \
        p_device->modules[index].sr.bits.soft_reg = value; \
    }


/**
 * @brief    set amp and dev status register
 * @param    {uint8_t} id
 * @param    {uint8_t} value
 * @return   {*}
 * @author   sansi
 */
void set_status_reg(uint8_t id, uint8_t value)
{
    int32_t sl = osKernelLock();
    uint8_t index = -1; //功放索引

    if ((OVER_TEMP_DR <= id) && (id <= OVER_TEMP_4))
    {
        index = (id - OVER_TEMP_DR);
        SET_AMP_REG(OVR_TEMP)
    }
    else if ((OVER_CURRENT_DR <= id) && (id <= OVER_CURRENT_4))
    {
        index = (id - OVER_CURRENT_DR);
        SET_AMP_REG(OVR_CURR)
    }
    else if ((ABNORMAL_DR <= id) && (id <= ABNORMAL_8))
    {
        index = (id - ABNORMAL_DR);
        switch (index)
        {
            case 0: //硬件
            case 1: //硬件
            case 2: //硬件
            case 3: //硬件
            case 4: //硬件
                SET_AMP_REG(ERR_HARD);
                break;
            case 5:
            case 6:
                p_device->all_module_info.sr.bits.OVER_WIDTH = 1;
                break;
            case 7:
            case 8:
                p_device->all_module_info.sr.bits.OVR_DUTY = 1;
                break;
        }
    }
    else if ((OVER_VSWR_DR <= id) && (id <= OVER_VSWR_1))
    {
        index = (id - OVER_VSWR_DR);
        //SET_AMP_REG(OVR_VSWR)
        p_device->all_module_info.sr.bits.OVR_VSWR = 1;

    }
    else//其它不连续的告警
    {
        switch (id)
        {
        case (OVER_VOLT): //过压
            p_device->all_module_info.sr.bits.OVR_VOLT = value;
            break;
        case (OVR_PIN):
            p_device->other_alarm_reg.bits.OVR_PIN = value;

            break;
        case (ERR_M_PWR):
            // p_device->alarm_reg.bits.M_PWR = value;
            break;
        case FAN_ALARM:
            p_device->other_alarm_reg.bits.ERR_FAN = value;
            break;
        case PWR_CTR:
            p_device->all_module_info.sr.bits.ERR_HARD = value;
        default:
            break;
        }
    }
    osKernelRestoreLock(sl);
}