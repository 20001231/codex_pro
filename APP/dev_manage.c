/*
 * @Author       : sansi
 * @Date         : 2021-03-29 09:48:51
 * @LastEditors  : sansi
 * @LastEditTime : 2023-02-23 09:46:31
 * @FilePath     : \MDK-ARMd:\hqf\code\2023\bp130\APP\dev_manage.c
 * @brief        :  
 */

#define LOG_TAG "dev-man"
#include "includes.h"
#include "..\config\config.h"
#include "rw_flash.h"
#include "rw_conf.h"

//设备
CCMRAM dev_manage_t device = {0};

int test_size = sizeof(dev_manage_t);

//功放设备参数
static CCMRAM amp_module_t modules_param[AMP_LAST + 1] = {0};

//衰减表
static uint16_t vga_table[50*4] = {0};

//按下异常
//高电平异常

static run_times_t s_run_times;
static dev_param_t s_dev_param;

PID_IncTypeDef g_pid = {0};

/**
 * @brief    设备初始化
 * @param    {dev_manage_t} *dev
 * @param    {dev_interface_t} *interface
 * @return   {*}
 * @author   sansi
 */
void device_init(dev_manage_t *dev, dev_interface_t *interface)
{
    memset(dev, 0, sizeof(dev_manage_t));

    dev->modules = modules_param;
    dev->interface = interface;
    dev->run_times = &s_run_times;
    dev->dev_param = &s_dev_param;
    
    dev->dev_param->link_dev_info.num = AMP_LAST;
    
    void init_threshold_info();
    init_threshold_info();
    
    //更新阈值信息
    update_th_info();

    dev->sys_ctrl_reg.word = p_dev_storage_info->sys_ctrl_reg;

    g_pid.Kp = p_dev_storage_info->P;
    g_pid.Ki = p_dev_storage_info->I;
    g_pid.Kd = p_dev_storage_info->D;
    
    //初始化衰减表
    for (size_t i = 0; i < ARR_SIZE(vga_table); i++)
    {
        vga_table[i] = ((1300 - 5 * i) * 4096) / 3300;
    }
}

/**
 * @brief    从Flash中读取更新阈值信息
 * @return   {*}
 * @author   sansi
 */
void update_th_info(void)
{

    threshold_info_t  *th_info = p_device->p_threshold_info;
    uint16_t *stoge_th = p_dev_storage_info->protected_th;

    th_info->temp_10x = stoge_th[TH_TEMP_OVER];
    th_info->vswr_10x = stoge_th[TH_VSWR_OVER];
    th_info->current_10x = stoge_th[TH_CUR_OVER];
    th_info->pin_10x = stoge_th[TH_PIN_OVER];
    th_info->pwr_ctr_10x = stoge_th[TH_PWR_CTR_OVER];
    th_info->dBm_err_10x = stoge_th[TH_PWR_ERR_OVER];
    th_info->diff_cur_10x = stoge_th[TH_CUR_DIF_OVER];
    th_info->dr_current_10x = stoge_th[TH_DR_OC];
    th_info->monitor_amp_mv = stoge_th[TH_VOLT_VOER] * 100;
    th_info->spwr_of_vswr_10x = stoge_th[TH_SPWR_OF_VSWR];
    th_info->advance_att0_4x = stoge_th[TH_ADVANCE_ATT0];
    th_info->advance_att1_4x = stoge_th[TH_ADVANCE_ATT1];
}

/**
 * @brief    初始化Flash的默认参数
 * @return   {*}
 * @author   sansi
 */
void init_flash_param()
{
    //检波参数相关
    memcpy(p_dev_storage_info->pin_kb, (float[]){0, 0, 0.021988, 21.086960, 0.017273, 20.294983}, 4 * 6);

    //保护阈值相关
    uint16_t protected_th[16];
    
    memset(protected_th,0xff,sizeof(protected_th));

#define X(def, val, th) protected_th[def] = th;
    LIST_OF_SAVE_TH
#undef X

    memcpy(p_dev_storage_info->protected_th, protected_th, sizeof(protected_th));

    // alc mgc 相关
    memcpy(p_dev_storage_info->alc_th, (uint8_t[]){30, 60, 50, 0xff}, 4);

    //风扇，温度参数相关
    memcpy(p_dev_storage_info->fan_ctrl_kb, (float[]){2, -200, 81, 0.003, 1, -500}, 4 * 6);

    //PID参数相关
    memcpy(&p_dev_storage_info->P, (float[]){g_pid.Kp, g_pid.Ki, g_pid.Kd, 0, 0, 40.00, 0}, 4 * 7);
    
    memcpy(p_dev_storage_info->att_2_adc, (float[]){0, 0}, 4 * 2);
    //系统参数控制相关
    sys_ctrl_reg_t reg = {.word = 0};
    p_dev_storage_info->sys_ctrl_reg = 0;
    
    static const uint8_t SN[] = "123456";
    memcpy(p_dev_storage_info->SN_str, SN, sizeof(SN));

    
    //end
}

void all_modules_sr_update(void)
{
    amp_module_t *all = &p_device->all_module_info;
    amp_module_t *one = p_device->modules;

    uint8_t reg = 0;

    for (uint8_t i = AMP_DR; i < AMP_LAST; i++)
    {
        reg |= one->sr.word;
        one++;
    }
    all->sr.word |= reg;
}

dev_manage_t *p_device = &device;

/**
 * @brief    复位MCU
 * @param    {*}
 * @return   {*}
 * @author   sansi
 */
void soft_reset_mcu(void)
{
    __disable_irq();
    NVIC_SystemReset();
    while (1)
    {
    }
}

/**
 * @brief    cpld初始化
 * @return   {*}
 * @author   sansi
 */
void CPLD_RST(uint8_t en)
{
    gpio_bit_write(CPLD_EN_GPIO_PORT, CPLD_EN_PIN,en);
    gpio_bit_write(CPLD_RST_GPIO_PORT, CPLD_RST_PIN,en);
}

/**
 * @brief    设置功放使能，高电平有效
 * @param    {uint8_t} en
 * @return   {*}
 * @author   sansi
 */
uint8_t set_amp_en_gpio(uint8_t en)
{
    gpio_bit_write(Enable_PA_ALL_GPIO_Port, Enable_PA_ALL_Pin, en);
    return 0;
}

/**
 * @brief    DC电源使能控制,高电平有效
 * @param    {uint8_t} en
 * @return   {*}
 * @author   sansi
 */
uint8_t dc_pwr_en_gpio(uint8_t en)
{
    gpio_bit_write(dc_pwr_en_GPIO_Port, dc_pwr_en_Pin, en);
    return 0;
}

/**
 * @brief    功放保护，给保护信号，高电平保护
 * @param    {*}
 * @return   {*}
 * @author   sansi
 */
uint8_t amp_protect_gpio(uint8_t en)
{
//    gpio_bit_write(ALARM_ARM_GPIO_PORT, ALARM_ARM_PIN, en);
    return 0;
}

/**
 * @brief    获取温度补偿ATT
 * @param    {int16_t} temp10x
 * @return   {uint8_t}
 * @author   sansi
 */
uint8_t get_tcatt(int16_t temp10x)
{
    uint8_t tcatt = 12;

    if (p_device->dev_param->sr.bits.CAL_PWR)
    {
        //校准模式下固定衰减，不根据温度补偿
        tcatt = 12;
    }
    else
    {
        tcatt = 12;
        //根据温度补偿ATT
    }
    log_v("温补: %d", tcatt);
    return tcatt;
}

/**
 * @brief    设置衰减引脚
 * @param    {uint8_t} bin
 * @return   {*}
 * @author   sansi
 */
uint8_t set_att_gpio(uint8_t bin)
{
    // if (bin >= 30 * 4)
    // {
    //     bin = 30 * 4;
    // }

//    GPIOE->BSRR = 0XFF000000;
//    GPIOE->BSRR = 0XFF000000 | (bin << 8);
    return bin;
}

/**
 * @brief    DAC输出
 * @param    {*}
 * @return   {*}
 * @author   sansi
 */
void Dac_output(uint8_t chal, int dac)
{uint16_t data = 0;
    data = dac;// / DAC_MAGN;
    if(data > 5000)
        data = 5000;
    else if(data < 0)
        data = 0;
//    dac8568_write_channel(chal, (uint16_t)((data-ZeroCode[chal])*13.107f));

    return;
    

}
/**
 * @brief    设置led电平 高电平有效
 * @param    {uint8_t} led
 * @param    {uint8_t} en
 * @return   {*}
 * @author   sansi
 */
uint8_t set_led_gpio(uint8_t led, uint8_t en)
{
    extern const uint32_t gpio[LED_LAST][2];
    #ifdef BP259
    if (led < LED_LAST)
    {
        gpio_bit_write(gpio[led][0], gpio[led][1], en);
        return 0;
    }
    #endif
    return -1;
}


/**
 * @brief    最大200，即 200*0.25 = 50dB
 * @param    {uint8_t} att_0_25
 * @return   {*}
 * @author   sansi
 */
void set_att(uint16_t att_0_25)
{
    att_0_25 = att_0_25 > 200 ? 200 : att_0_25;
    DAC0_R12DH = DAC_OUT(p_dev_storage_info->dac_data);
//    DAC0_R12DH = vga_table[att_0_25];
}

/**
 * @brief    反数k,b求取
 * @param    {float*} data
 * @return   {*}
 * @author   sansi
 */
void Get_Count_k_b(const uint32_t *data,float *rec)
{
    float k = 0,b = 0;
    float x1 = *((float *)(data + 1)),x2 = *((float *)data) + *((float *)(data + 1));
    
    if(FUNCTYPE == FUNC_LOG)
    {
        rec[0] = *((float *)data);
        rec[1] = *((float *)(data + 1)); 
    }
    else
    {
        k = 1 / (x2 - x1);
        b = -1 * (x1 * k);
        rec[0] = k;
        rec[1] = b;  
    }
    
}

/**
 * @brief    ALC功率值相关处理
 * @param    {uint8_t} en
 * @return   {*}
 * @author   sansi
 */
float Set_ALC_Value(float data)
{
    if(data > ALC_LIMIT_DATA )
    {
      p_device->alc_10x = ALC_LIMIT_DATA;

    }
    else
      p_device->alc_10x = data;
    return p_device->alc_10x;
}

/**
 * @brief    清除报警状态
 * @param    {*}
 * @return   {*}
 * @author   sansi
 */
void clear_alarm_flags()
{
    amp_module_t *p_one_module = p_device->modules;
    p_device->all_module_info.sr.word = 0x00;
    for(int i = 0;i < AMP_LAST;i++)
    {
        (p_one_module+i)->sr.word = 0x00;
    }
    flex_event_null();
    p_device->dev_param->sr.bits.PROTECTED = 0;
         

}

/**
 * @brief    转化设置ALC对应电压值
 * @param    {*}
 * @return   {*}
 * @author   sansi
 */
void Set_Alc_bin(float amp_set)
{
//    amp_set = apply_temp_decay_comp(amp_set);
    p_device->set_bin = DBM_2_BIN(amp_set,p_dev_storage_info->dbm_2_bin[0],p_dev_storage_info->dbm_2_bin[1]);
}


/**
* @brief    设置DAC值
 * @param    {uint8_t} att
 * @return   {*}
 * @author   sansi
 */
void Set_DAC_Value(uint32_t data)
{
    p_dev_storage_info->dac_data = data;
    DAC0_R12DH = DAC_OUT(data);
}

/**
* @brief    获取485地址
 * @return   {*}
 * @author   sansi
 */
uint8_t Get_RS485_addr()
{
    uint8_t addr = 0;
    addr = (gpio_input_bit_get(RS485_ADD_A1_GPIO_PORT,RS485_ADD_A1_PIN) << 1) | gpio_input_bit_get(RS485_ADD_A0_GPIO_PORT,RS485_ADD_A0_PIN);
    p_device->rs485_addr = addr;
    return addr;
}



