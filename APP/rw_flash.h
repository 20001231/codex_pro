/*
 * @Author       : sansi
 * @Date         : 2021-11-04 19:29:12
 * @LastEditors  : sansi
 * @LastEditTime : 2022-12-08 11:54:21
 * @FilePath     : \BP085_C1\APP\rw_flash.h
 * @brief        :
 */
#ifndef __RW_FLASH_H
#define __RW_FLASH_H

#include "main.h"

#if defined(STM32F765xx)

/* Base address of the Flash sectors */
#define ADDR_FLASH_SECTOR_0 ((uint32_t)0x08000000) /* Base address of Sector 0, 32 Kbytes */
#define ADDR_FLASH_SECTOR_1 ((uint32_t)0x08008000) /* Base address of Sector 1, 32 Kbytes */
#define ADDR_FLASH_SECTOR_2 ((uint32_t)0x08010000) /* Base address of Sector 2, 32 Kbytes */
#define ADDR_FLASH_SECTOR_3 ((uint32_t)0x08018000) /* Base address of Sector 3, 32 Kbytes */
#define ADDR_FLASH_SECTOR_4 ((uint32_t)0x08020000) /* Base address of Sector 4, 128 Kbytes */
#define ADDR_FLASH_SECTOR_5 ((uint32_t)0x08040000) /* Base address of Sector 5, 256 Kbytes */
#define ADDR_FLASH_SECTOR_6 ((uint32_t)0x08080000) /* Base address of Sector 6, 256 Kbytes */
#define ADDR_FLASH_SECTOR_7 ((uint32_t)0x080C0000) /* Base address of Sector 7, 256 Kbytes */


#elif defined(GD32F30X_XD)

#define BANK1_FMC_PAGE_SIZE           ((uint16_t)0x1000U)
                              
#define FLASH_USER_START_ADDR (0X08000000 + (BANK1_FMC_PAGE_SIZE * 126))
#define FLASH_USER_END_ADDR (FLASH_USER_START_ADDR + BANK1_FMC_PAGE_SIZE)

#endif

#define FLASH_MAGICAL (0X111566EB)

#define STORAGE_VER (10)

typedef struct _dev_storage_info_t
{
    uint32_t w_flash_cnt;

    float pin_kb[2]; //输入  kx+b
    float fwd_kb[2]; //正向  kx+b
    float rev_kb[2]; //反向  kx+b
    float alc_kb[2]; //ALC  kx+b
    uint16_t protected_th[16]; //依次为过温、过驻波、过流 阈值10倍....

    uint8_t alc_th[2];  //[low_th,high_th], unit: 1 dBm
    uint8_t mgc_max[2]; //[max,max], unit : 1dB

    float fan_ctrl_kb[2];    // y=kx+b
    float fan_ctrl_ak[2];    // y=Ae^(kx)
    float temp_sensor_kb[2]; // y=kx+b

    uint32_t sys_ctrl_reg; //控制寄存器

    uint32_t reserved0[41];
    float att_2_adc[2];//衰减转换电压值
    uint16_t tx_delay_ms; //上报信息间隔
    float bin_2_dbm[2];//电压值转换功率值
    float P;
    float I;
    float D;
    
    float dbm_2_bin[2];//功率值转换电压值
    float Max_Limit;
    float ALC_Debug;
    int dac_data;
    // unused pass
    uint32_t reserved1[64];
    uint8_t vswr_sw;
    
    char SN_str[20];//SN字符
} dev_storage_info_t;

typedef struct _rw_flash_t
{
    uint32_t magical;

    uint32_t use_flag : 1;
    uint32_t init_flag : 1; // 1 未初始化 ，0 已初始化
    uint32_t data_len : 10;
    uint32_t version : 8;
    uint32_t :12;
    uint64_t data_field[32+(sizeof(dev_storage_info_t)/8)];
    uint32_t crc_check;
    uint64_t end_flag;

} rw_flash_t;


extern dev_storage_info_t *p_dev_storage_info;

#if defined(STM32F765xx)
HAL_StatusTypeDef write_info(void);
#elif defined(GD32F30X_XD)
fmc_state_enum write_info(void);
#endif

void init_flash_info(uint8_t force);

enum FLASH_USE_S
{
    TRASH = 0,
    USEFUL = 1
};

#endif