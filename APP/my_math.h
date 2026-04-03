/*
 * @Author       : sansi
 * @Date         : 2021-09-27 15:08:46
 * @LastEditors  : sansi
 * @LastEditTime : 2022-12-08 10:56:21
 * @FilePath     : \BP085_C1\APP\my_math.h
 * @brief        :  
 */
#ifndef MY_MATH_H_
#define MY_MATH_H_

#include "main.h"

#include "math.h"

#ifdef STM32F7
#include "arm_math.h"
#endif

// 公式类型枚举（可选）
typedef enum {
    FUNC_LINEAR = 0,   // 线性
    FUNC_LOG    = 1,   // 对数
    FUNC_POW    = 2    // 幂函数
} FuncType;

//#define FUNCTYPE FUNC_LOG
// ===================== 线性函数 =====================
// 正函数：y = k * x + b
#define LINEAR_POS(x, k, b)          ((k) * (x) + (b))

// 反函数：x = (y - b) / k
#define LINEAR_INV(y, k, b)         (((y) - (b)) / (k))

// ===================== 对数函数 =====================
// 正函数：y = k * ln(x) + b
#define LOG_POS(x, k, b)            ((k) * logf(x) + (b))

// 反函数：x = exp((y - b) / k)
#define LOG_INV(y, k, b)           (expf(((y) - (b)) / (k)))

// ===================== 幂函数 =====================
// 正函数：y = k * x^n + b
#define POW_POS(x, k, n, b)         ((k) * powf(x, n) + (b))

// 反函数：x = ((y - b) / k)^(1/n)
#define POW_INV(y, k, n, b)         (powf(((y) - (b)) / (k), 1.0f/(n)))


// ===================== 三选一正函数宏 =====================
// x: 输入值
// k: 斜率/系数
// n: 幂次（仅幂函数用，线性/对数填0即可）
// b: 截距
// type: 公式类型（FUNC_LINEAR / FUNC_LOG / FUNC_POW）
#define CALC_Y(x, k, n, b, type) \
    ((type) == FUNC_LINEAR) ? (LINEAR_POS(x, k, b)) : \
    ((type) == FUNC_LOG)    ? (LOG_POS(x, k, b)  ) : \
    ((type) == FUNC_POW)    ? (POW_POS(x, k, n, b)) : 0.0f

// ===================== 三选一反函数宏 =====================
// y: 输入值（原函数输出）
// k: 斜率/系数
// n: 幂次（仅幂函数用）
// b: 截距
// type: 公式类型
#define CALC_X(y, k, n, b, type) \
    ((type) == FUNC_LINEAR) ? (LINEAR_INV(y, k, b) ) : \
    ((type) == FUNC_LOG)    ? (LOG_INV(y, k, b) ) : \
    ((type) == FUNC_POW)    ? (POW_INV(y, k, n, b)) : 0.0f
    
    
__STATIC_FORCEINLINE float watt_2_dbm(float watt)
{
  float dbm;
  if(watt <= 0)
  {
    return -100.0;
  }
  dbm = 10 * log10f(watt) + 30.f;
  return dbm;
}

__STATIC_FORCEINLINE float dbm_2_watt(float dbm)
{
  float watt = 0;
  watt = (powf(10, (dbm - 30.0f) / 10.f));
  return watt;
}

__STATIC_FORCEINLINE float add_dbm(float dbm1, float dbm2)
{
  float watt1 = dbm_2_watt(dbm1);
  float watt2 = dbm_2_watt(dbm2);

  float sum_watt = watt1 + watt2;

  float sum_dbm = watt_2_dbm(sum_watt);

  return sum_dbm;
}

/**
 * @brief    
 * @param    {float} PowerOut  正向功率
 * @param    {float} PowerRef  反向功率
 * @param    {float limit} pwr 限制功率，大于此功率才开始计算驻波比
 * @return   {float} 返回的驻波比
 * @author   sansi
 */
__STATIC_FORCEINLINE float comput_vswr(float PowerOut, float PowerRef, float limit_pwr)
{

  static float ref_coefficient = 0.95f;
  static float vswr_value = 30.0f;

  if ((PowerOut <= limit_pwr) || (limit_pwr <= 0.1))
  {
    return 1.5;
  }

#ifdef STM32F7
  arm_sqrt_f32(PowerRef / PowerOut, &ref_coefficient);
#else
  ref_coefficient = sqrtf(PowerRef / PowerOut);
#endif

  if (ref_coefficient >= 0.95f)
  {
    ref_coefficient = 0.95f;
  }
  vswr_value = (1 + ref_coefficient) / (1 - ref_coefficient);
  return vswr_value;
}


/**
 * @brief    
 * @param    {const float*} arg : arg[0]  k or A , arg[1]  b or k
 * @param    {uint16_t} temp_10x
 * @param    {uint8_t} mode: mode 0 :line ,mode 1 :exponent
 * @return   {*}
 * @author   sansi
 */
__STATIC_FORCEINLINE int16_t get_fan_pwm_duty(const float *arg,uint16_t temp_10x ,uint8_t mode)
{
    // pwm_value = 1.52f * temp_10x - 180;
    // pwm_value = 81*expf(0.003*temp_10x);
    if (mode == 0)
    {
        return arg[0] * temp_10x + arg[1];
    }
    return arg[2] * expf(arg[3] * temp_10x);
}

int16_t lm26_voltage_2_temp_10x(uint16_t voltage);
int16_t lm50_voltage_2_temp_10x(uint16_t voltage);
int16_t ts_voltage_2_temp_10x(float k, float b, uint16_t voltage);
float voltage_2_dBm(uint16_t mv, float min_dbm, float max_dbm);
float voltage_2_dBm_kb(const float kb[2],uint16_t mv, float min_dbm, float max_dbm);
float get_st_mcu_temp(uint16_t mv);

float compensate_amp(float dBm, float freq, const float kb[2]);

#endif
