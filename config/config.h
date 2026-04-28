/*
 * @Author       : sansi
 * @Date         : 2021-09-27 15:08:46
 * @LastEditors  : sansi
 * @LastEditTime : 2025-07-25 16:33:21
 * @FilePath     : \BP255\config\config.h
 * @brief        :  
 */
#ifndef __CONFIG_H
#define __CONFIG_H

//-------- <<< Use Configuration Wizard in Context Menu >>> --------------------
#include "my_math.h"
/*****************************USART*****************************/

//   <o>USART RX BUFFER SIZE <256-4096>
//   <i> USART rx buffer size ,bytes
//   <i> Default: 512
#define USART_RXSIZE 512

#define DEBUG_UART huart3

#define COM_UART huart1

#define RS_485
#define PRINT_DEBUG 1
//#define SLAVE_UART huart6

//#define GUI_UART huart2

/*****************************USART*****************************/

// <h>System ADC Configuration
// =======================

//#define USE_TIM_TRIGGER   1

#define USE_CPU_ADC1
//   <o>ADC1 CH NUM <0-16>
//   <i> Defines the ADC1 channel num.
//   <i> Default: 0
#define ADC1_CH_NUM 7

//   <o>ADC2 CH NUM <0-16>
//   <i> Defines the ADC2 channel num.
//   <i> Default: 0
#define ADC2_CH_NUM 0

#if ADC2_CH_NUM > 0
#define USE_CPU_ADC2
#endif


//#define   USE_CPU_ADC3      1

// </h>

/******************* DEV DEFINED *******************/

#define DEV_CODE "BP122"
#define DEV_NUM 0x0deb


//------------- <<< end of configuration section >>> ---------------------------

/******************* DEV DEFINED *******************/
// 转换公式  k = k/10 , b = b
//#define DBM_2_BIN(dBm)  (((2.8284*(dBm))-669.71)*4096/3333)

// 功率公式类型
#define FUNCTYPE FUNC_LINEAR

//温度补偿限值
#define TEMP_LIMIT_HIGH  550
#define TEMP_LIMIT_LOW  0

//ALC限制值
#define ALC_LIMIT_DATA  520

//DAC输出倍数 
#define DAC_MAGN  1.51

//预衰减
#define ATT_PRESET (0*10)

//误差限制
#define ERR_LIMIT ((10 * 4096) / 3300)

// 转换公式  k = k , b = b
#define DBM_2_BIN(dBm,k,b)  (expf((dBm/10 - b)/k)/3300.0f*4096)//(((k*(dBm/10))+b)*4096/3300)

#define BIN_2_DBM(bin,k,b)  k*log(bin*3300/4096.0f) + b//(((k*(bin))+b)*4096/3300)

//衰减值限制值 x*10 = 315 x=31.5
#define ATT_LIMIT_DATA  350

//最大功率限制
#define MAX_POWER_LIMIT 560

//ALC DAC公式计算
//#define ALC_DAC(dBm,k,b)    (((k*(dBm))+b)*4096/3300)
#define ALC_DAC(dBm,k,b)    (((k*(dBm))+b))

#define DAC_OUT(data) 4096*(data)/3290

#define POWER_CONVERSION_K 1
#define POWER_CONVERSION_B 1

#ifndef NO_GUI

//#define USE_TFT_GUI

#endif


#define SET_FAN_DUTY(pulse)   TIMER_CH2CV(TIMER2) = (pulse)


//预衰减
#define ATT_PRESET (22*4)

//误差限制
#define ERR_LIMIT ((20 * 4096) / 3300)

//最大功率限制
#define MAX_POWER_LIMIT 560

#define DAC_OUT(data) 4096*(data)/3285

#endif
