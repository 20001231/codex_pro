
#include "includes.h"
#include "..\config\config.h"
#include "..\APP\rw_flash.h"


#define ADC_INIT(_num)                                        \
    extern CpuAdc_T tadc##_num;                               \
    static CCMRAM AdcInfo_T adc##_num##_info;                 \
    CCMRAM AdcInfo_T *p_adc##_num##_info = &adc##_num##_info; \
    static void adc##_num##_to_param(AdcInfo_T *p_adc, dev_manage_t *dev)

#if defined USE_CPU_ADC1
ADC_INIT(1);
#endif

#if defined USE_CPU_ADC2
ADC_INIT(2);
#endif

#if defined USE_CPU_ADC3
ADC_INIT(3);
#endif


#ifdef USE_AD7888
extern AD7888_T ad7888;
CCMRAM AdcInfo_T ad7888_0, ad7888_1;

CCMRAM AdcInfo_T *p_ad7888_0 = &ad7888_0;
CCMRAM AdcInfo_T *p_ad7888_1 = &ad7888_1;

static void ad7888_0_to_param(AdcInfo_T *p_adc, dev_manage_t *dev);
static void ad7888_1_to_param(AdcInfo_T *p_adc, dev_manage_t *dev);

#endif

static void calcula_vswr(dev_manage_t *dev);
static void get_temp_max(void);
static void cal_curr_param(void);
static uint8_t check_dev_link_num(void);

static float s_alc_k, s_alc_b;
uint16_t g_max_power_limit_hex = -1;

uint16_t dbm_2_bin(uint16_t dBm_10x)
{
    return (4096 * (s_alc_k * dBm_10x + s_alc_b)) / 3333;
}

static void init_alc_coeff()
{
    s_alc_k = p_dev_storage_info->fwd_kb[0];

    if (fabsf(s_alc_k) < 1e-5)
    {
        s_alc_k = 1;
    }
    s_alc_b = -p_dev_storage_info->fwd_kb[1] / s_alc_k;
    
    s_alc_k = 1 / (s_alc_k * 10);
    
}
__IO uint16_t g_pulse_width_th = (200 + 1)*10;
void DSPThread(void const *argument)
{
    int32_t xResult = 0;
    uint8_t cpu_adc_cf_flag = 0;
    uint8_t all_sampl_flag = 0; //所有模块（包括驱动模块和功放模块）的温度电流都采集完成
    cpu_adc_init();
#ifdef USE_AD7888
    AD7888_Init();
#endif

    // init_alc_coeff();

    g_max_power_limit_hex = dbm_2_bin(MAX_POWER_LIMIT);

    float arm_ref = 3300.0f / 4096;

    check_dev_link_num();

    for (;;)
    {
        xResult = osThreadFlagsWait(0x0FFFFFFFU, osFlagsWaitAny, osWaitForever);
        if (xResult < 0)
        {
            log_a("MsgProThread osThreadFlagsWait error.\r\n");
        }
        else
        {
            if ((xResult & ADC1_CF))
            {
                // SCB_InvalidateDCache_by_Addr((uint32_t *)tadc1.buffer, tadc1.size * 4);
                get_adc_average(&tadc1, p_adc1_info);
                adc_bin_2_mv(arm_ref, p_adc1_info);
                adc1_to_param(p_adc1_info, p_device);

                all_sampl_flag = ADC1_CF;
            }

#ifdef USE_CPU_ADC2

            if (xResult & ADC2_CF)
            {
                get_adc_average(&tadc2, p_adc2_info);
                adc_bin_2_mv(arm_ref, p_adc2_info);
                adc2_to_param(p_adc2_info, p_device);

                get_adc_average(&tadc1, p_adc1_info);
                adc_bin_2_mv(arm_ref, p_adc1_info);
                adc1_to_param(p_adc1_info, p_device);

                cpu_adc_cf_flag = ADC2_CF;

                all_sampl_flag = 0x02;

                get_temp_max();
            }
#endif

#ifdef USE_AD7888

            if (xResult & AD7888_0_CF)
            {
                // SCB_InvalidateDCache_by_Addr((uint32_t *)ad7888.adc1.buffer, ad7888.adc1.size * 2);
                get_adc_average(&ad7888.adc1, p_ad7888_0);
                adc_bin_2_mv(arm_ref, p_ad7888_0, 8);
                ad7888_0_to_param(p_ad7888_0, p_device);

                //一般不获取驱动的最大温度
                get_temp_max();

#if AD7888_NUM > 1
                ad7888.start_ad_1();
#else
                ad7888.start_ad_0();
#endif
            }
#if AD7888_NUM > 1
            else if (xResult & AD7888_1_CF)
            {
                get_adc_average(&ad7888.adc2, p_ad7888_1);
                adc_bin_2_mv(arm_ref, p_ad7888_1, 8);
                ad7888_1_to_param(p_ad7888_1, p_device);
                ad7888.start_ad_0();

                all_sampl_flag = (all_sampl_flag == 0x01) ? 0x02 : all_sampl_flag;
            }
#endif
#endif
        }

        // ADC1,2都采集完成
        // if (cpu_adc_cf_flag == (ADC2_CF))
        // {
        //     cpu_adc_cf_flag = 0;
        //     //计算驻波
        //     calcula_vswr(p_device);
        // }

        if (all_sampl_flag == ADC1_CF)
        {
            all_sampl_flag = 0x00;
            //计算驻波
            calcula_vswr(p_device);
        }
        if (xResult & TIM4_UPIF)
        {
            timer_interrupt_disable(TIMER4, TIMER_INT_UP);
            p_device->modules->sr.bits.OVER_WIDTH = 1; 
            log_e("over pulse err");
        }
    }
}

#ifdef USE_AD7888

static void ad7888_0_to_param(AdcInfo_T *p_adc, dev_manage_t *dev)
{
    /****************************** 8个温度传感器 ******************************/
    // TEMPSENSE_PA1  TEMPSENSE_PA2 TEMPSENSE_PA3 .... TEMPSENSE_PA8

    amp_module_t *p_one_module = dev->modules + AMP_1;

    const float k = p_dev_storage_info->temp_sensor_kb[0];
    const float b = p_dev_storage_info->temp_sensor_kb[1];

    // const int dev_num = dev->dev_param->link_dev_info.num;
    uint8_t online_flag = 0;

    for (uint8_t i = AMP_1; i < AMP_LAST; i++)
    {
        online_flag = p_device->dev_param->link_dev_info.status[i];

        p_one_module->temp_10X = (online_flag == 0) ? -1000 : ts_voltage_2_temp_10x(k, b, p_adc->value_mv[i - 1]);

        p_one_module++;
    }
}

static void ad7888_1_to_param(AdcInfo_T *p_adc, dev_manage_t *dev)
{

    /****************************** 8个电流传感器 ******************************/
    // CRENTSENSE_PA1  CRENTSENSE_PA2 CRENTSENSE_PA3 .... CRENTSENSE_PA8
    amp_module_t *p_one_module = dev->modules + AMP_1;

    // const int dev_num = dev->dev_param->link_dev_info.num;
    uint8_t online_flag = 0;
    for (uint8_t i = AMP_1; i < AMP_LAST; i++)
    {
        online_flag = p_device->dev_param->link_dev_info.status[i];
#if defined(BP124)
        p_one_module->current = (online_flag == 0) ? 0 : p_adc->value_mv[i - 1] / (50.0f);
#else
        p_one_module->current = (online_flag == 0) ? 0 : p_adc->value_mv[i - 1] / (100.0f);

#endif
        p_one_module++;
    }
}

#endif

static void adc1_to_param(AdcInfo_T *p_adc, dev_manage_t *dev)
{
    amp_module_t *p_one_module = dev->modules + AMP_1;
    const float k = p_dev_storage_info->temp_sensor_kb[0];
    const float b = p_dev_storage_info->temp_sensor_kb[1];
    float *pin_kb, *fwd_kb, *rev_kb;
    dev_param_t *p_param = dev->dev_param;
    
    pin_kb = p_dev_storage_info->pin_kb;
    fwd_kb = p_dev_storage_info->fwd_kb;
    rev_kb = p_dev_storage_info->rev_kb;
    dev->pin_dBm = voltage_2_dBm_kb(pin_kb, p_adc->value_mv[3], -25, 20);
    p_one_module->forward_dBm = voltage_2_dBm_kb(fwd_kb, p_adc->value_mv[1], 0, 60);
    p_one_module->reverse_dBm = voltage_2_dBm_kb(rev_kb, p_adc->value_mv[2], 0, 60);
    p_one_module->current =  p_adc->value_mv[0] / (100.0f);
    p_one_module->temp_10X = lm26_voltage_2_temp_10x(p_adc->value_mv[5]);//ts_voltage_2_temp_10x(k, b, p_adc->value_mv[5]);

    p_param->mv_amp_work = p_adc->value_mv[4] * GET_VOLTAGE_SCALE(1.051, 20, +0.01)/1000;
    p_device->all_module_info.temp_10X = p_one_module->temp_10X;
    //模块总电流
    p_device->all_module_info.current = p_one_module->current;
    //整体总电流
    p_param->curr_all = p_one_module->current + 0.01f;

    p_param->curr_max = p_one_module->current;

    p_param->dev_dc_watts = p_param->mv_amp_work * p_one_module->current / 1000.0f;

    

}

static void adc2_to_param(AdcInfo_T *p_adc, dev_manage_t *dev)
{

    amp_module_t *p_one_module = &(dev->all_module_info);

    float *rev_kb;

    rev_kb = p_dev_storage_info->rev_kb;
    p_one_module->reverse_dBm = voltage_2_dBm_kb(rev_kb, p_adc->value_mv[0], 0, 57);

    //温度电流
    p_one_module = dev->modules + AMP_DR;

    const float k = p_dev_storage_info->temp_sensor_kb[0];
    const float b = p_dev_storage_info->temp_sensor_kb[1];

    uint8_t online_flag = 0;

    //工作电压
    dev_param_t *p_param = dev->dev_param;
    uint16_t volt_mv = p_adc->value_mv[3] * GET_VOLTAGE_SCALE(1.051, 20, +0.01);

    p_param->mv_amp_work = volt_mv;
    p_param->cpu_temp = 0;

    for (uint8_t i = AMP_DR; i < AMP_LAST; i++)
    {
        online_flag = p_device->dev_param->link_dev_info.status[i];

        p_one_module->temp_10X = (online_flag == 0) ? -1000 : ts_voltage_2_temp_10x(k, b, p_adc->value_mv[2]);

        //模块必须已在线 且 功放有工作电压 才计算电流
        p_one_module->current = ((online_flag == 0) || (volt_mv <= 18000))
                                    ? 0
                                    : p_adc->value_mv[1] / (100.0f);

        p_one_module++;
    }
}

static void calcula_vswr(dev_manage_t *dev)
{
    float limit_watt = p_device->p_threshold_info->spwr_of_vswr_10x / 10;

    float forward_watt, reverse_watt;

    amp_module_t *p_fin_module = dev->modules + AMP_1;

    forward_watt = dbm_2_watt(p_fin_module->forward_dBm);
    reverse_watt = dbm_2_watt(p_fin_module->reverse_dBm);

    p_fin_module->forward_watt = forward_watt;
    p_fin_module->reverse_watt = reverse_watt;

    p_fin_module->vswr = comput_vswr(forward_watt, reverse_watt, limit_watt);
}

/**
 * @brief    取最大温度
 * @return   {*}
 * @author   sansi
 */
static void get_temp_max(void)
{
    int16_t max_temp = 0x8000;
    int16_t temp_10x;

    const amp_module_t *p_one_module = p_device->modules;
    const int dev_num = p_device->dev_param->link_dev_info.num;

    //不考虑驱动温度
    for (size_t i = AMP_1; i <= dev_num; i++)
    {
        temp_10x = (p_one_module + i)->temp_10X;
        max_temp = MAX_VALUE(max_temp, temp_10x);
    }
    p_device->all_module_info.temp_10X = max_temp;

}

/**
 * @brief    计算总电流、最大电流、整体功率
 * @return   {*}
 * @author   sansi
 */
static void cal_curr_param(void)
{
    dev_param_t *p_param = p_device->dev_param;
    const amp_module_t *p_one_module = p_device->modules;
    const int dev_num = p_param->link_dev_info.num;

    float curr_all = 0, curr_max = 0, curr_one;

    for (size_t i = 0; i <= dev_num; i++)
    {
        curr_one = (p_one_module + i)->current;
        curr_all += curr_one;
        curr_max = MAX_VALUE(curr_max, curr_one);
    }

    //模块总电流
    p_device->all_module_info.current = curr_all;
    //整体总电流
    p_param->curr_all = curr_all + 0.01f;

    p_param->curr_max = curr_max;

    p_param->dev_dc_watts = p_param->mv_amp_work * curr_all / 1000.0f;
}

/**
 * @brief    检查模块的连接数，通过温度电压来判断
 * @return   {*}
 * @author   sansi
 */
static uint8_t check_dev_link_num(void)
{
    log_i("start detect module online num.");
    uint8_t link_num = 0, success_cnt = 0;
    uint8_t detect_cnt[9] = {0, 0, 0, 0, 0, 0, 0, 0, 0};
    int32_t xResult;
    const amp_module_t *one_module = p_device->modules + AMP_DR;

    //默认全部在线
    memset(p_device->dev_param->link_dev_info.status, 1, AMP_LAST);

    for (size_t i = AMP_DR; i < AMP_LAST; i++)
    {
        //不检测，默认只有AMP_1在线
        if (i != AMP_1)
        {
            detect_cnt[i] = 60;
        }
    }

    for (size_t i = AMP_DR; i < AMP_LAST; i++)
    {
        if (detect_cnt[i] <= 5) //允许有N次误差，但实际上不可能有误差
        {
            link_num++;
            p_device->dev_param->link_dev_info.status[i] = 1;
        }
        else
        {
            p_device->dev_param->link_dev_info.status[i] = 0;
        }
    }

    p_device->dev_param->link_dev_info.num = link_num;

    log_i("stop detect module online num.");

    extern osThreadId_t KeyLedThread_id;
    osThreadFlagsSet(KeyLedThread_id, MSG_DETECT_MODULE_NUM);

    return link_num;
}