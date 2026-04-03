/*
 * @Author       : sansi
 * @Date         : 2021-09-15 09:47:29
 * @LastEditors  : sansi
 * @LastEditTime : 2023-02-21 10:23:19
 * @FilePath     : \MDK-ARMd:\hqf\code\2023\bp130\APP\my_math.c
 * @brief        :
 */
#include "my_math.h"

#ifdef STM32F7
#include "arm_math.h"
#endif

#include "..\config\config.h"
#include "..\BSP\my_define.h"
#include "includes.h"
#include "..\APP\dev_manage.h"
#include "..\APP\rw_flash.h"

int16_t lm26_voltage_2_temp_10x(uint16_t voltage)
{
    int16_t temp_10x = 0xfda8;

    if (1000 <= voltage && voltage <= 2800)
    {
        temp_10x = -0.9248f * voltage + 1960; // LM26 拟合曲线
    }
    else if(voltage > 3000) //上拉
    {
        temp_10x = 0xfc18;
    }
    return temp_10x;
}

int16_t lm50_voltage_2_temp_10x(uint16_t voltage)
{
    int16_t temp_10x = 0xfda8;

    if (100 <= voltage && voltage <= 1750)
    {
        temp_10x = voltage - 500;
    }
    else if(voltage > 3000) //上拉
    {
        temp_10x = 0xfc18;
    }
    return temp_10x;
}


/**
 * @brief    温度传感器电压换算
 * @param    {float} k
 * @param    {float} b
 * @param    {uint16_t} voltage
 * @return   {*}
 * @author   sansi
 */
int16_t ts_voltage_2_temp_10x(float k, float b, uint16_t voltage)
{
    int16_t temp_10x = 0xfda8;

    //负斜率
    static uint16_t voltage_th[2];
    voltage_th[0] = 1000;
    voltage_th[1] = 2800;

    //正斜率
    if (k > 0.1 && b < 0)
    {
        voltage_th[0] = 0;
        voltage_th[1] = 1750;
    }

    if (voltage_th[0] <= voltage && voltage <= voltage_th[1])
    {
        temp_10x = k * voltage + b;
    }
    else if (voltage > 3000) //上拉
    {
        temp_10x = 0xfc18;
    }
    return temp_10x;
}

/**
 * @description: adc检测的电压转换为dBm
 * @param {uint16_t} mv 检测电压 mv
 * @param {float} min_dbm 限定的最小功率
 * @param {float} max_dbm 限定的最大功率
 * @return {float} 功率值
 * @author: sansi
 */
float voltage_2_dBm(uint16_t mv, float min_dbm, float max_dbm)
{
    float dbm = 0.0;

    dbm = mv * POWER_CONVERSION_K + POWER_CONVERSION_B;

    if (dbm <= min_dbm)
    {
        dbm = 0.0;
    }
    else if (dbm >= max_dbm)
    {
        dbm = max_dbm;
    }

    return dbm;
}

/**
 * @brief    basis freq to compensate dBm
 * @param    {float} dBm
 * @param    {float} freq
 * @param    {float} kb[2]
 * @return   {*}
 * @author   sansi
 */
float compensate_amp(float dBm, float freq, const float kb[2])
{
    float compensate_dBm, out_dBm;
    compensate_dBm = kb[0] * freq + kb[1];
    out_dBm = dBm + compensate_dBm;

    return out_dBm;
}

/**
 * @description: adc检测的电压转换为dBm,传入K B参数
 * @param    {float} kb
 * @param {uint16_t} mv 检测电压 mv
 * @param {float} min_dbm 限定的最小功率
 * @param {float} max_dbm 限定的最大功率
 * @return {float} 功率值
 * @author: sansi
 */
float voltage_2_dBm_kb(const float kb[2], uint16_t mv, float min_dbm, float max_dbm)
{
    float dbm = 0.0;

    if (mv <= 100 || mv >= 3000)
    {
        return 0;
    }

//    dbm = mv * kb[0] + kb[1];
    dbm = CALC_Y(mv, kb[0], 0, kb[1], FUNCTYPE); 
    if (dbm <= min_dbm)
    {
        dbm = 0;
    }
    else if (dbm >= max_dbm)
    {
        dbm = max_dbm;
    }

    return dbm;
}

/**
 * @brief    获取单片机温度
 * @param    {uint16_t} mv
 * @return   {*}
 * @author   sansi
 */
float get_st_mcu_temp(uint16_t mv)
{
    return ((mv - 760) / 2.5f) + 25;
}
