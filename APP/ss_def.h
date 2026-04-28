/*
 * @Author       : sansi
 * @Date         : 2021-09-22 19:04:56
 * @LastEditors  : sansi
 * @LastEditTime : 2025-07-25 17:26:23
 * @FilePath     : \BP255\APP\ss_def.h
 * @brief        :
 */
#ifndef __SS_DEF_H
#define __SS_DEF_H

#include <stddef.h>
#include <stdint.h>


#ifndef SS_BIT
#define SS_BIT(x) ((uint32_t)((uint32_t)0x01U << (x)))
#else
#undef SS_BIT
#define SS_BIT(x) ((uint32_t)((uint32_t)0x01U << (x)))
#endif

#ifndef ARR_SIZE
#define ARR_SIZE(a) (sizeof((a)) / sizeof((a[0])))
#endif

typedef enum
{
    MSG_DEBUG = SS_BIT(0),
    MSG_COM = SS_BIT(1u),
    MSG_SLAVE = SS_BIT(2u),
    MSG_UART_ERR = SS_BIT(3u),
    MSG_UART_GUI = SS_BIT(4u),
    MSG_DETECT_MODULE_NUM = SS_BIT(5u),
    MSG_CTRL_THREAD_RUN = SS_BIT(6u),
    MSG_RX_SPI = SS_BIT(7u),
    MSG_ALARM = SS_BIT(8u),
    TIM4_CH0_CF = SS_BIT(9u),
    TIM4_UPIF = SS_BIT(10u),
} MSG_ID_E;

typedef enum
{
    SS_ENABLE = 1,
    SS_DISABLE = 0
}SS_EN_STATUS_E;

enum
{
    AMP_DR = 0,
    AMP_1,
    AMP_2,
    AMP_3,
    AMP_4,
    AMP_5,
    AMP_6,
    AMP_7,
    AMP_8,
    AMP_LAST
};

enum 
{
    TYPE_VSWR = 0,
    TYPE_TEMP,
    TYPE_CURR,
    TYPE_HARD,//硬件告警
    TYPE_RPWR //过反射
};

typedef union _amp_reg_t
{
    volatile uint8_t word;
    struct
    {
        uint8_t OVR_TEMP : 1; //过温
        uint8_t OVR_CURR : 1; //过流
        uint8_t OVR_VSWR : 1; //过驻波
        uint8_t ERR_HARD : 1; //功放硬件告警
        uint8_t OVR_VOLT : 1; //过压
        uint8_t OVER_WIDTH : 1;
        uint8_t OVR_DUTY : 1; //过占空比
    } bits;
} amp_reg_t;

typedef union _led_reg_t
{
    volatile uint8_t word;
    struct
    {
        uint8_t AMP_OVR_CURR : 1; //总过流36
        uint8_t PA1_OVR_CURR : 1; //PA1过流18
        uint8_t PA2_OVR_CURR : 1; //PA2过流18
        uint8_t PA1_OVR_TEMP : 1; //PA1过温90
        uint8_t PA2_OVR_TEMP : 1; //PA2过温90
        uint8_t OVR_VOLT : 1;//30.9
        uint8_t OVR_VSWR : 1; //过驻波
        uint8_t ALL : 1; //过占空比
    } bits;
} led_reg_t;

typedef union _other_alarm_reg_t
{
    volatile uint8_t word;
    struct
    {
        uint8_t ERR_FAN : 1; //风扇告警
        uint8_t OVR_PIN : 1; //过激励
    } bits;
} other_alarm_reg_t;


typedef struct _amp_module_t //模块信息
{
    float current; // A
    
    float forward_dBm; // dBm
    float reverse_dBm; // dBm
    float forward_watt;
    float reverse_watt;

    float vswr;

    int16_t temp_10X;
    amp_reg_t sr; //状态 reg

} amp_module_t;


typedef union _sys_ctrl_reg_t //设备控制寄存器
{
    volatile uint32_t word;
    struct
    {
        uint32_t FAN_CTRL_MODE : 1; //风扇控制模式，0--->线性，1--->指数
        uint32_t ALC_ENABLE : 1;    // ALC启用
        uint32_t MGC_ENABLE : 1;    // MGC启用
        uint32_t UART_TFT_EN : 1;   // 屏幕启用
        uint32_t ALC_SOFT : 1;   // 0-->硬件，1-->软件
        uint32_t UART_TFT_TOUCH : 1;   // 0-->无触摸，1-->触摸
        uint32_t INIT_EN_STATE : 1;   // 0-->默认低电平，1-->默认高电平
        uint32_t CPLD_EN_STATE : 1;   // 0-->默认低电平，1-->默认高电平
    } bits;
} sys_ctrl_reg_t;


typedef struct _run_times_t
{
    uint16_t ms;
    uint8_t s;
    uint8_t min;
    uint8_t hour;
    uint8_t day;
} run_times_t;

typedef struct _dev_param_t //整机的其它参数
{
    uint16_t mv_amp_work; //工作电压
    uint16_t mv_amp_work1; //工作电压
    float curr_all;       //总电流 = 模块总电流 + 其它电流
    float curr_max;       //模块之间最大电流

    float dev_dc_watts ;    //总功率

    float cpu_temp;         // arm 内置温度传感器

    uint8_t fan_duty;       //风扇占空比

    struct _link_dev_info
    {
        uint8_t status[AMP_LAST];
        volatile uint8_t num; //已连接的模块数量（1~AMP_LAST）
    } link_dev_info;
    /***************** start *****************/
    amp_reg_t ctrl_reg;  //控制(保护使能)寄存器,1为开启保护，
    amp_reg_t clear_reg; //状态清除寄存器，1为开启清除，清除可以实现自恢复，0则为锁死
    /*****************               end                  *****************/

    union _dev_reg //设备控制寄存器
    {
        volatile uint32_t word;
        struct
        {
            uint32_t PROTECTED : 1;  //置1表示设备进入保护状态，锁死，不清零
            uint32_t WRITE_BAND : 1; //设置band，置1表示通过协议设置band，从机设置完成后清零
            uint32_t CAL_PIN : 1;    //置1为 处于 Pin功率校准 模式
            uint32_t DC_42_IN : 1;   // DC电源压输入状态
            uint32_t DC_42_EN_ : 1;  // DC电源使能状态
            uint32_t CAL_PWR : 1;    //置1为 处于 功率校准 模式
            uint32_t FAN_CTRL : 1;   //置1为手动控制
        } bits;
    } sr;

}dev_param_t;

typedef struct _dev_interface_t dev_interface_t;

typedef struct _threshold_info_t
{
    uint16_t monitor_amp_mv;//过压
    uint16_t vswr_10x;//过驻波
    uint16_t temp_10x;//过温
    uint16_t current_10x;//过流
    int16_t pin_10x;//过激励
    int16_t pwr_ctr_10x;//功率指示阈值
    int16_t dr_current_10x;//驱动电流
    uint16_t dBm_err_10x;//功率异常
    uint16_t diff_cur_10x;//模块电压差异
    uint16_t spwr_of_vswr_10x;//过驻波判断起始功率
    uint16_t advance_att0_4x;//att0预衰值
    uint16_t advance_att1_4x;//att1预衰值
} threshold_info_t;

typedef struct _filter_dev_info_t
{
    float forward_dBm;
    float forward_watt;

    uint8_t last_cmd;

    union
    {
        volatile uint64_t byte;
        struct
        {
            uint64_t DEBUG : 1;
            uint64_t ONLINE : 1;
            uint64_t DevERR : 1;
            uint64_t lock : 1;// slave ctrl lock
        } bits;
    } sr; // Status Register

} filter_dev_info_t;

typedef union _sys_status_t //设备控制寄存器
{
    volatile uint32_t word;
    struct
    {
        uint32_t amp0_en : 1; // 使能状态
        uint32_t amp1_en : 1;    // 使能状态
        uint32_t alc_sw : 1;    // ALC开关状态
        uint32_t limit_flag : 1;   // 最大功率限制标志
        uint32_t Close_auto_protect : 1;   //保护开关状态
        uint32_t Rf_on: 1;   // 射频使能
        uint32_t DC_Power_en: 1;   // 电源状态
        uint32_t refenc_sta: 1;   // 参考 0：内参考   1：外参考
        uint32_t htemp_atten: 1;   //高温补
        uint32_t ltemp_atten: 1;   //低温补
    } bits;
} sys_status_t;

typedef struct _dev_manage_t //设备管理
{

    amp_module_t all_module_info; //模拟信号 取最差的，数字信号 取或
    other_alarm_reg_t other_alarm_reg;

    amp_module_t *modules; //所有功放模块信息

    dev_param_t *dev_param; //整机的其它信息

    sys_ctrl_reg_t sys_ctrl_reg;//设备控制寄存器

    dev_interface_t *interface; //控制设备的其它接口

    threshold_info_t *p_threshold_info;//设备阈值信息

    run_times_t *run_times; //设备运行时间

    filter_dev_info_t slave_dev;
    
    sys_status_t sta;//设备状态

    led_reg_t led_sta;
    float pin_dBm;    //输入功率
    uint8_t rs485_addr;
    uint16_t alc_10x; //alc set value 0.1dBm
    uint16_t mgc_2x;  //mgc set value 0.5dB
    int16_t set_bin;
} dev_manage_t;

typedef struct _PID_IncTypeDef
{
    float Kp; // Proportional
    float Ki; // Integral
    float Kd; // Derivative

    float Ek;  //
    float Ek1; // e(k-1)
    float Ek2; // e(k-2)
} PID_IncTypeDef;

struct _dev_interface_t
{
    void (*set_fan_pwm)(int16_t temp_10x);
    void (*update_times)(run_times_t *times, uint32_t ms);
    uint8_t *(*get_times_string)(const run_times_t *times);
    void (*set_amp_en)(uint8_t id, uint8_t status);
};

#endif
