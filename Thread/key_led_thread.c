/*
 * @Author       : sansi
 * @Date         : 2021-09-15 09:47:26
 * @LastEditors  : sansi
 * @LastEditTime : 2023-03-02 10:07:57
 * @FilePath     : \MDK-ARMd:\hqf\code\2023\bp130\Thread\key_led_thread.c
 * @brief        :
 */
#define LOG_TAG "event"

#include "includes.h"
#include "bsp_protect_reg.h"
#include "..\config\config.h"
#include "..\APP\dev_manage.h"
#include "..\APP\rw_flash.h"
#include "ctrl_thread.h"



const char *enum_btn_id_string[] = {
#define X(def, value) ENUM_TO_STR(def),
    LIST_OF_BUTTON
#undef X
};

const static char *enum_event_string[] = {
    ENUM_TO_STR(TRIGGER DOWN),
    ENUM_TO_STR(CLICK TRIGGER),
    ENUM_TO_STR(DOUBLE TRIGGER),
    ENUM_TO_STR(REPEAT TRIGGER),
    ENUM_TO_STR(SHORT TRIGGER),
    ENUM_TO_STR(SHORT TRIGGER END),
    ENUM_TO_STR(LONG TRIGGER START),
    ENUM_TO_STR(LONG TRIGGER UEND),
    ENUM_TO_STR(LONG HOLD),
    ENUM_TO_STR(LONG HOLD END),
    ENUM_TO_STR(MAX),
    ENUM_TO_STR(NONE),
};

CCMRAM static flex_button_t user_button[USER_BUTTON_MAX];

static void user_button_init(void);
static void led_alarm();
static void amp_protect(void);
static void fan_ctrl(uint16_t cnt);
static void gui_ctrl(uint16_t cnt);
static void power_ctrl_StateMachine();
static void power_off();
static void power_on();
static uint16_t led_ctrl();
osTimerId_t pc_delay_timer_id = NULL;

static uint64_t times = 0;

void bkp_reg_init()
{
//    HAL_PWR_EnableBkUpAccess();
//    __HAL_RCC_BKPSRAM_CLK_ENABLE();
//    HAL_PWREx_EnableBkUpReg();

//    __HAL_RCC_GET_FLAG(RCC_FLAG_PORRST);

//    __HAL_RCC_CLEAR_RESET_FLAGS();
}

static uint8_t run_led_flash = 50;

void KeyLedThread(void const *argument)
{
    //控制板上面的LED灯，非前面板灯


    //bkp_reg_init();
    
    times = 0;


    device_init(p_device, &dev_interface);
//    CPLD_RST(SS_ENABLE);

    power_on();

    
    int32_t xResult = osThreadFlagsWait(MSG_DETECT_MODULE_NUM, osFlagsWaitAny, 1001u);

    if (xResult < 0)
    {
        log_e("read link module err, default dr + 6.");
        p_device->dev_param->link_dev_info.num = 6 + 1;
    }
    else
    {
        log_d("link module num :%d", p_device->dev_param->link_dev_info.num);
    }

    user_button_init();

    p_device->dev_param->ctrl_reg.word = 0xff;
    p_device->dev_param->clear_reg.word = 0;

    log_i("procted value is 0x%04x.clear reg is 0x%02x",
          p_device->dev_param->ctrl_reg.word,
          p_device->dev_param->clear_reg.word);

    //HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_2);

    //运行指示灯
    set_led_gpio(LED_DC_RUN, SS_DISABLE); 

    //extern osThreadId_t SlaveThread_id;

    //osThreadFlagsSet(SlaveThread_id,MSG_CTRL_THREAD_RUN);

    
    for (;;)
    {
        times++;

        osDelay(10);

        if (times % run_led_flash == 0) // LED闪烁
        {
            TRIGGER_RUN_LED;
            
        }
        led_ctrl();
        if (times > 1500 / 10) // 1.5s之后
        {
            flex_button_scan();
            all_modules_sr_update();
            amp_protect();
            
        }

        
        // gui_ctrl(50);// 0.5s 更新一次屏幕参数
        fan_ctrl(500);// pwm调速，5s一次
        
        power_ctrl_StateMachine();

        

    }
}

/**
 * @brief    屏幕周期刷新
 * @return   {*}
 * @author   sansi
 */
static void gui_ctrl(uint16_t cnt)
{
    if (times % cnt == 0) 
    {
        static uint32_t param = GUI_UPD_PARTS;
        param = GUI_UPD_PARTS;
        osMessageQueuePut(GUI_MsgQueue_id, &param, 1U, 0U);
        if (p_device->dev_param->sr.bits.PROTECTED)
        {
            param = GUI_STATUS;
            osMessageQueuePut(GUI_MsgQueue_id, &param, 0U, 0U);
        }
    }
}

/**
* @brief    指示灯周期控制
 * @return   {*}
 * @author   sansi
 */
static uint16_t led_ctrl()
{
    const led_reg_t led_sta = p_device->led_sta;
    if(led_sta.bits.PA1_OVR_CURR)
    {
        gpio_bit_reset(STATE_BIT0_GPIO_PORT, STATE_BIT0_PIN);
        gpio_bit_reset(STATE_BIT1_GPIO_PORT, STATE_BIT1_PIN);
        gpio_bit_set(STATE_BIT2_GPIO_PORT, STATE_BIT2_PIN);
    }
    else if(led_sta.bits.PA2_OVR_CURR)
    {
        gpio_bit_reset(STATE_BIT0_GPIO_PORT, STATE_BIT0_PIN);
        gpio_bit_set(STATE_BIT1_GPIO_PORT, STATE_BIT1_PIN);
        gpio_bit_reset(STATE_BIT2_GPIO_PORT, STATE_BIT2_PIN);
    }
    else if(led_sta.bits.PA1_OVR_TEMP)
    {
        gpio_bit_reset(STATE_BIT0_GPIO_PORT, STATE_BIT0_PIN);
        gpio_bit_set(STATE_BIT1_GPIO_PORT, STATE_BIT1_PIN);
        gpio_bit_set(STATE_BIT2_GPIO_PORT, STATE_BIT2_PIN);
    }
    else if(led_sta.bits.PA2_OVR_TEMP)
    {
        gpio_bit_set(STATE_BIT0_GPIO_PORT, STATE_BIT0_PIN);
        gpio_bit_reset(STATE_BIT1_GPIO_PORT, STATE_BIT1_PIN);
        gpio_bit_reset(STATE_BIT2_GPIO_PORT, STATE_BIT2_PIN);
    }
    else if(led_sta.bits.OVR_VOLT)
    {
        gpio_bit_set(STATE_BIT0_GPIO_PORT, STATE_BIT0_PIN);
        gpio_bit_reset(STATE_BIT1_GPIO_PORT, STATE_BIT1_PIN);
        gpio_bit_set(STATE_BIT2_GPIO_PORT, STATE_BIT2_PIN);
    }
    else if(led_sta.bits.OVR_VSWR)
    {
        gpio_bit_set(STATE_BIT0_GPIO_PORT, STATE_BIT0_PIN);
        gpio_bit_set(STATE_BIT1_GPIO_PORT, STATE_BIT1_PIN);
        gpio_bit_reset(STATE_BIT2_GPIO_PORT, STATE_BIT2_PIN);
    }
    else if(led_sta.bits.ALL)
    {
        gpio_bit_set(STATE_BIT0_GPIO_PORT, STATE_BIT0_PIN);
        gpio_bit_set(STATE_BIT1_GPIO_PORT, STATE_BIT1_PIN);
        gpio_bit_set(STATE_BIT2_GPIO_PORT, STATE_BIT2_PIN);
    }
    else if(led_sta.bits.AMP_OVR_CURR)
    {
        gpio_bit_reset(STATE_BIT0_GPIO_PORT, STATE_BIT0_PIN);
        gpio_bit_reset(STATE_BIT1_GPIO_PORT, STATE_BIT1_PIN);
        gpio_bit_reset(STATE_BIT2_GPIO_PORT, STATE_BIT2_PIN);
    }
    else
    {
        if(times % run_led_flash == 0)
        {
            SS_GPIO_TogglePin(STATE_BIT0_GPIO_PORT, STATE_BIT0_PIN);
            SS_GPIO_TogglePin(STATE_BIT1_GPIO_PORT, STATE_BIT1_PIN);
            SS_GPIO_TogglePin(STATE_BIT2_GPIO_PORT, STATE_BIT2_PIN);
        }
        
    }

    
}

/**
 * @brief    风扇周期控制
 * @return   {*}
 * @author   sansi
 */
static void fan_ctrl(uint16_t cnt)
{
    if (times % cnt == 0) 
    {
        if (p_device->interface->set_fan_pwm != NULL)
        {
            if (p_device->dev_param->sr.bits.DC_42_IN)
            {
                p_device->interface->set_fan_pwm(p_device->all_module_info.temp_10X);
            }
            else
            {
                p_device->interface->set_fan_pwm(0);
            }
        }
    }
}

static void power_on()
{
        
    // 开电源使能
    dc_pwr_en_gpio(SS_ENABLE);

//    set_amp_en_gpio(SS_ENABLE);
    if(p_device->sys_ctrl_reg.bits.CPLD_EN_STATE)
      CPLD_RST(SS_ENABLE);
    else
      CPLD_RST(SS_DISABLE);

//    CPLD_RST(SS_ENABLE);
    // 设置ATT为阈衰值
    set_att(ATT_PRESET);
    // 开启串口通信
    #ifdef BP259
        usart_enable(COM_UART.usart_periph);
    #endif
    
    set_led_gpio(LED_DC_RUN, SS_ENABLE);
    p_device->dev_param->sr.bits.DC_42_EN_ = 1;
    p_device->dev_param->sr.bits.DC_42_IN = 1;
    run_led_flash = 10;

}

static void power_off()
{
    // 关功放使能
//    set_amp_en_gpio(SS_DISABLE);
    // 关电源使能
    dc_pwr_en_gpio(SS_DISABLE);
//    CPLD_RST(SS_DISABLE);
    set_led_gpio(LED_DC_RUN, SS_DISABLE);
    // 如果有错误，则复位
    if (p_device->dev_param->sr.bits.PROTECTED)
    {
        soft_reset_mcu();
    }
    // 禁止串口通信
    #ifdef BP259
        usart_disable(COM_UART.usart_periph);
    #endif
    p_device->dev_param->sr.bits.DC_42_EN_ = 0;
    run_led_flash = 50;

}

/**
 * @brief    power ctrl delay callback function
 * @param    {void} *arg
 * @return   {*}
 * @author   sansi
 */
static void pc_delay_cb(void *arg)
{
    uint8_t *status = arg;

    switch (*status)
    {
    //开机延时
    case PC_POWER_ON_TMO_S:
        *status = PC_AMP_EN_S;
        break;
    //关机锁死时间
    case PC_POWER_OFF_S:
        *status = PC_DEV_OFF_S;
        break;

    default:
        break;
    }
}

static void power_ctrl_StateMachine()
{
    static uint8_t current_status = 0;

    uint8_t on_off = p_device->dev_param->sr.bits.DC_42_IN;

    switch (current_status)
    {
    //空闲状态
    case PC_IDLE_S:
        pc_delay_timer_id = osTimerNew(pc_delay_cb, osTimerOnce, &current_status, NULL);
        current_status = PC_DEV_OFF_S;
        break;
    //关机状态
    case PC_DEV_OFF_S:
        current_status = (on_off == 1) ? PC_DC_POWER_ON_S : current_status;
        break;
    //开启电源使能
    case PC_DC_POWER_ON_S:
        power_on();
        osTimerStart(pc_delay_timer_id, 1U);
        current_status = PC_POWER_ON_TMO_S;
        break;
    //延时
    case PC_POWER_ON_TMO_S:
        break;
    //开功放使能
    case PC_AMP_EN_S:
        if(p_device->sys_ctrl_reg.bits.INIT_EN_STATE)
            set_amp_en_gpio(SS_ENABLE);
        else
            set_amp_en_gpio(SS_DISABLE);
        current_status = PC_DEV_ON_S;
        break;
    //开机状态
    case PC_DEV_ON_S:
        current_status = (on_off == 0) ? PC_DCEN_OFF_S : current_status;
        break;
    //关
    case PC_DCEN_OFF_S:
        power_off();
        osTimerStart(pc_delay_timer_id, 2000U);
        current_status = PC_POWER_OFF_S;
        break;
    //关机锁死
    case PC_POWER_OFF_S:
        break;
    default:
        power_off();
        current_status = PC_DEV_OFF_S;
        break;
    }
}

/**
 * @brief    前面板开关控制
 * @return   {*}
 * @author   sansi
 */
static void ex_switch_cb(void *arg)
{
    flex_button_t *btn = (flex_button_t *)arg;

    log_v("id: [%s]  event: [%-18s]",
          enum_btn_id_string[btn->id],
          enum_event_string[btn->event]);

    if (btn->event == FLEX_BTN_PRESS_SHORT_START)
    {
        p_device->dev_param->sr.bits.DC_42_IN = 1;

    }
    else if (FLEX_BTN_PRESS_LONG_HOLD_UP == btn->event ||
             FLEX_BTN_PRESS_SHORT_UP == btn->event ||
             FLEX_BTN_PRESS_LONG_UP == btn->event)
    {
        p_device->dev_param->sr.bits.DC_42_IN = 0;
    }
}

/**
 * @brief    功放保护
 * @return   {*}
 * @author   sansi
 */
static void amp_protect(void)
{
    static uint32_t param = GUI_UPD_PARTS;
    const amp_reg_t *a_reg = &p_device->all_module_info.sr;

    uint16_t err_status = a_reg->word & p_device->dev_param->ctrl_reg.word;

    if ((get_dev_protect_status() == 0) && (err_status))
    {
        //关闭功放使能
        set_amp_en_gpio(SS_DISABLE);
        //拉高保护信号
        amp_protect_gpio(SS_ENABLE);
        //关闭电源使能
        dc_pwr_en_gpio(SS_DISABLE);

        //保护标志
        p_device->dev_param->sr.bits.PROTECTED = 1;
        if (a_reg->bits.OVR_TEMP)
        {
            set_led_gpio(LED_TEMP,SS_ENABLE);
        }
        
        if (a_reg->bits.OVR_VSWR)
        {
            set_led_gpio(LED_VSWR, SS_ENABLE);
        }
        
        set_led_gpio(LED_ALARM, SS_ENABLE);
        log_e("amp start protect.");
    }
}

static void soft_vswr_cb(void *arg)
{
    flex_button_t *btn = (flex_button_t *)arg;
    log_v("id: [%s]  event: [%-18s]",
          enum_btn_id_string[btn->id],
          enum_event_string[btn->event]);

    if (btn->event == FLEX_BTN_PRESS_SHORT_START)
    {
        set_status_reg(btn->id, 1);
        log_w("%s 触发过驻波保护", enum_btn_id_string[btn->id]);
    }
    else if (btn->event == FLEX_BTN_PRESS_LONG_HOLD_UP)
    {
        if (p_device->dev_param->clear_reg.bits.OVR_VSWR)
        {
            set_status_reg(btn->id, 0);
            log_d("%s 解除过驻波保护", enum_btn_id_string[btn->id]);
        }
    }
}

static void soft_other_cb(void *arg)
{
    flex_button_t *btn = (flex_button_t *)arg;
    log_v("id: [%s]  event: [%-18s]",
          enum_btn_id_string[btn->id],
          enum_event_string[btn->event]);

    if (btn->id == PWR_CTR) //功率指示
    {
        if (btn->event == FLEX_BTN_PRESS_LONG_HOLD)
        {
            log_w("%s 异常", enum_btn_id_string[btn->id]);
            set_status_reg(btn->id, 1);
        } 
    }
    else
    {
        if (btn->event == FLEX_BTN_PRESS_LONG_HOLD)
        {
            set_status_reg(btn->id, 1);
            log_e("%s 异常.", enum_btn_id_string[btn->id]);
        }
        else if (btn->event == FLEX_BTN_PRESS_LONG_HOLD_UP)
        {
            // set_status_reg(btn->id, 0);
            log_d("%s 正常.", enum_btn_id_string[btn->id]);
        }
    }
}
/**
 * @brief    关闭功放保护
 * @return   {*}
 * @author   sansi
 */
void amp_unprotect(void)
{
        p_device->dev_param->sr.bits.PROTECTED = 0;
//        dc_pwr_en_gpio(SS_ENABLE);
//        osDelay(1000);
        set_amp_en_gpio(SS_ENABLE);
        //拉高保护信号
        amp_protect_gpio(SS_DISABLE);

        
}

static void ovr_temp_soft_cb(void *arg)
{
    flex_button_t *btn = (flex_button_t *)arg;
    log_v("id: [%s]  event: [%-18s]",
          enum_btn_id_string[btn->id], enum_event_string[btn->event]);
    amp_module_t *p_one_module = p_device->modules + AMP_1;
    amp_module_t *p_module = p_device->modules;
    amp_module_t *p_two_module = p_device->modules + AMP_2;
    amp_module_t *p_three_module = p_device->modules + AMP_3;
    amp_module_t *p_four_module = p_device->modules + AMP_4;
    if (btn->event == FLEX_BTN_PRESS_LONG_HOLD)
    {
        set_status_reg(btn->id, 1);
        log_w("%s 触发过温保护", enum_btn_id_string[btn->id]);
    }
    else if (btn->event == FLEX_BTN_PRESS_LONG_HOLD_UP)
    {
        if(p_device->all_module_info.sr.bits.OVR_TEMP)
        {
          amp_unprotect();
          p_module->sr.word = 0;
          p_one_module->sr.word = 0;
          p_two_module->sr.word = 0;
          p_three_module->sr.word = 0;
          p_four_module->sr.word = 0;
          p_device->all_module_info.sr.word = 0;
        }
//        if (p_device->dev_param->clear_reg.bits.OVR_TEMP)
//        {
//            set_status_reg(btn->id, 0);
//            log_d("%s 解除过温保护", enum_btn_id_string[btn->id]);
//        }
    }
}

static void soft_current_cb(void *arg)
{
    flex_button_t *btn = (flex_button_t *)arg;
    log_v("id: [%s]  event: [%-18s]",
          enum_btn_id_string[btn->id],
          enum_event_string[btn->event]);

    if (btn->event == FLEX_BTN_PRESS_LONG_HOLD)
    {
        log_e("%s 电流异常.", enum_btn_id_string[btn->id]);
        set_status_reg(btn->id, 1);
    }
    else if (btn->event == FLEX_BTN_PRESS_LONG_HOLD_UP)
    {
        if (p_device->dev_param->clear_reg.bits.OVR_CURR)
        {
            set_status_reg(btn->id, 0);
            log_d("%s 电流正常.", enum_btn_id_string[btn->id]);
        }
    }
}

static void hardware_cb(void *arg)
{
    const flex_button_t *btn = (flex_button_t *)arg;

    log_v("id: [%s]  event: [%-18s]",
          enum_btn_id_string[btn->id],
          enum_event_string[btn->event]);

    if (btn->event == FLEX_BTN_PRESS_LONG_HOLD)
    {
        log_w("%s 异常", enum_btn_id_string[btn->id]);
        set_status_reg(btn->id, 1);
    }
    else if (FLEX_BTN_PRESS_LONG_HOLD_UP == btn->event)
    {
        if (p_device->dev_param->clear_reg.bits.ERR_HARD)
        {
            set_status_reg(btn->id, 0);
        }
        log_d("%s 正常", enum_btn_id_string[btn->id]);
    }
}



uint8_t ex_switch_read(void *arg)
{
    uint8_t value = 0;
    uint8_t btn_id = ((flex_button_t *)arg)->id;

    switch (btn_id)
    {
    case IN_POWER_ON:
        value = gpio_input_bit_get(DC_SWITCH_IN_GPIO_Port, DC_SWITCH_IN_Pin);
        break;
    
    default:
        break;
    }

    return (value);
}

static void user_button_init(void)
{
    int i;

    const uint8_t link_num = p_device->dev_param->link_dev_info.num;

    memset(&user_button[0], 0x0, sizeof(user_button));

#define REG_CALLBACK(read, cb_fun)         \
    user_button[i].usr_button_read = read; \
    user_button[i].cb = cb_fun

    for (i = 0; i < USER_BUTTON_MAX; i++)
    {
        user_button[i].id = i;
        user_button[i].pressed_logic_level = 1;

        user_button[i].short_press_start_tick = FLEX_MS_TO_SCAN_CNT(10);
        user_button[i].long_press_start_tick = FLEX_MS_TO_SCAN_CNT(300);
        user_button[i].long_hold_start_tick = FLEX_MS_TO_SCAN_CNT(500);

        if ((OVER_TEMP_DR <= i) && (i <= (OVER_TEMP_DR + 2)))
        {
            user_button[i].long_hold_start_tick = FLEX_MS_TO_SCAN_CNT(3000);
            REG_CALLBACK(soft_temp_read, ovr_temp_soft_cb);
        }

        if ((OVER_VSWR_DR <= i) && (i <= (OVER_VSWR_1)))//只有最终功率，将过驻波映射到驱动
        {
            REG_CALLBACK(soft_vswr_read, soft_vswr_cb);
        }

        if ((OVER_CURRENT_DR <= i) && (i <= (OVER_CURRENT_DR + 2)))
        {
            REG_CALLBACK(soft_current_read, soft_current_cb);
        }

//        if ((ABNORMAL_DR <= i) && (i <= ABNORMAL_DR + 8)) //硬件信号检测
//        {
//            REG_CALLBACK(hardware_read, hardware_cb);
//        }

        if ((FAN_ALARM <= i) && (i <= PWR_CTR)) //其它
        {
            REG_CALLBACK(soft_other_read, soft_other_cb);
        }

        if((IN_POWER_ON <= i) && (i <= IN_POWER_ON)) //外部开关
        {
            REG_CALLBACK(ex_switch_read, ex_switch_cb);
        }

        flex_button_register(&user_button[i]);
    }
}

static void updata_times(run_times_t *times, uint32_t ms)
{
#define SS 1000
#define MI (SS * 60)

#define HH (MI * 60)
#define DD (HH * 24)

    uint8_t day = ms / DD;
    uint8_t hour = (ms - day * DD) / HH;
    uint8_t minute = (ms - day * DD - hour * HH) / MI;
    uint8_t second = (ms - day * DD - hour * HH - minute * MI) / SS;
    uint16_t millisecond = ms - day * DD - hour * HH - minute * MI - second * SS;

    times->day = day;
    times->hour = hour;
    times->min = minute;
    times->s = second;
    times->ms = millisecond;
}

static uint8_t *get_times_string(const run_times_t *times)
{
    static char times_str[16] = {0};
    sprintf(times_str, "%02dd %02dh %02dm %02ds", times->day, times->hour, times->min, times->s);
    return (uint8_t *)times_str;
}

static void set_fan_speed(int16_t temp_10x)
{
    int16_t pwm_value;
    uint8_t mode = p_device->sys_ctrl_reg.bits.FAN_CTRL_MODE;

    //手动控制
    if(p_device->dev_param->sr.bits.FAN_CTRL == 1)
    {
        pwm_value = p_device->dev_param->fan_duty * 10;
        
        SET_FAN_DUTY(pwm_value);
        return;
    }

    //自动控制
    pwm_value = temp_10x <= 180 ? 1 : get_fan_pwm_duty(p_dev_storage_info->fan_ctrl_kb, temp_10x, mode);
    pwm_value = pwm_value <= 1 ? 1 : (pwm_value >= 990 ? 990 : pwm_value);
    //设置PWM占空比
    
    
    SET_FAN_DUTY(pwm_value);
    p_device->dev_param->fan_duty = pwm_value * .1f;
}

dev_interface_t dev_interface = {
    .set_fan_pwm = set_fan_speed,
    .update_times = updata_times,
    .get_times_string = get_times_string,
    .set_amp_en = NULL,
};
