/*
 * @Author       : sansi
 * @Date         : 2021-09-15 09:47:29
 * @LastEditors  : sansi
 * @LastEditTime : 2022-04-11 09:34:06
 * @FilePath     : \MDK-ARMd:\hqf\code\BP107_SPA\BSP\my_define.h
 * @brief        :
 */
#ifndef __MY_DEFINE_H
#define __MY_DEFINE_H

/*
*********************************************************************************************************
*                                          常用宏定义
*********************************************************************************************************
*/

#ifndef ARR_SIZE
#define ARR_SIZE(a) (sizeof((a)) / sizeof((a[0])))
#endif

#ifndef VALUE_IN_RNG
#define VALUE_IN_RNG(value, set, rng) ((((set) - (rng)) <= (value)) && ((value) <= ((set) + (rng))))
#endif

#ifndef GET_VOLTAGE_SCALE
#define GET_VOLTAGE_SCALE(R_GND, R_VCC, ERR) ((((R_VCC) + (R_GND)) / (R_GND)) * (1 + ERR))
#endif

//获取两者之中最大值
#ifndef MAX_VALUE
#define MAX_VALUE(a, b) ((a) > (b) ? (a) : (b))
#endif

//获取两者之中最小值
#ifndef MIN_VALUE
#define MIN_VALUE(a, b) ((a) < (b) ? (a) : (b))
#endif

#define SWAP16(x) (((x & 0xff00) >> 8) | ((x & 0xff) << 8))

#define BigLittleSwap32(A) ((((uint32_t)(A)&0xff000000) >> 24) | \
                            (((uint32_t)(A)&0x00ff0000) >> 8) |  \
                            (((uint32_t)(A)&0x0000ff00) << 8) |  \
                            (((uint32_t)(A)&0x000000ff) << 24))

#ifndef ADDR_AT
#define ADDR_AT(addr) __attribute__((section(".ARM.__at_" #addr)))
#endif

#endif
