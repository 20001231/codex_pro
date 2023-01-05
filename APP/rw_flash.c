/*
 * @Author       : sansi
 * @Date         : 2021-11-04 19:29:04
 * @LastEditors  : sansi
 * @LastEditTime : 2022-10-11 16:01:00
 * @FilePath     : \MDK-ARMd:\hqf\code\BP085_C1\APP\rw_flash.c
 * @brief        :
 */
#define LOG_TAG "flash"
#include "rw_flash.h"
#include "string.h"
#include <elog.h>

//#define FLASH_USER_START_ADDR ADDR_FLASH_SECTOR_7 /* Start @ of user Flash area */

//#define FLASH_USER_END_ADDR (ADDR_FLASH_SECTOR_7 + (0x40000 - 1)) /* End @ of user Flash area */



fmc_state_enum erase_flash_page(uint32_t page_address)
{
    /* unlock the flash program/erase controller */
    fmc_unlock();

    /* clear all pending flags */
    fmc_flag_clear(FMC_FLAG_BANK1_END);
    fmc_flag_clear(FMC_FLAG_BANK1_WPERR);
    fmc_flag_clear(FMC_FLAG_BANK1_PGERR);

    fmc_state_enum status = fmc_page_erase(page_address);

    if (status != FMC_READY)
    {
        log_e("erase flash error.err code %d.", status);
    }

    fmc_flag_clear(FMC_FLAG_BANK1_END);
    fmc_flag_clear(FMC_FLAG_BANK1_WPERR);
    fmc_flag_clear(FMC_FLAG_BANK1_PGERR);

    /* lock the main FMC after the erase operation */
    fmc_lock();

    return status;
}

fmc_state_enum write_flash(uint32_t addr, uint32_t *data, uint16_t size)
{
    fmc_state_enum status;
    uint32_t Address = 0;

    Address = addr;
    fmc_unlock();

    for (size_t i = 0; i < size; i++)
    {

        status = fmc_word_program(Address, *(data + i));
        if (status == FMC_READY)
        {
            Address = Address + 4;
            fmc_flag_clear(FMC_FLAG_BANK1_END);
            fmc_flag_clear(FMC_FLAG_BANK1_END);
            fmc_flag_clear(FMC_FLAG_BANK1_END);
        }
        else
        {
            fmc_lock();
            log_e("write flash error.err code %d.", status);
            return status;
        }
    }

    fmc_lock();
    return FMC_READY;
}


static rw_flash_t g_flash_info = {0};
dev_storage_info_t *p_dev_storage_info;

void read_info(rw_flash_t *info)
{
    __IO rw_flash_t *p_read = (__IO rw_flash_t *)FLASH_USER_START_ADDR;

    if ((p_read->magical == FLASH_MAGICAL))
    {
        memcpy(info, (void *)p_read, sizeof(rw_flash_t));
    }
    else
    {
        log_e("read flash error,flash maybe not init.");
    }
}

/**
 * @brief    保存数据到Flsah
 * @param    {*}
 * @return   {*}
 * @author   sansi
 */
fmc_state_enum write_info(void)
{
    const char *status_str[] = {"ERR", "OK"};

    fmc_state_enum status;
    uint16_t size = (sizeof(rw_flash_t) / sizeof(uint32_t));

    rw_flash_t *p_read = (rw_flash_t *)FLASH_USER_START_ADDR;

    if (p_read->magical == FLASH_MAGICAL) //已经有数据
    {
        p_dev_storage_info->w_flash_cnt++;
        status = erase_flash_page(FLASH_USER_START_ADDR);
        log_i("erase_flash_page: %s ", status_str[!status]);
        status = write_flash(FLASH_USER_START_ADDR, (uint32_t *)&g_flash_info, size);
        log_i("write_flash: %s ", status_str[!status]);
    }
    else
    {
        status = erase_flash_page(FLASH_USER_START_ADDR);
        log_i("erase_flash_page: %s ", status_str[!status]);
        g_flash_info.init_flag = 0;
        status = write_flash(FLASH_USER_START_ADDR, (uint32_t *)&g_flash_info, size);
        log_i("write_flash: %s ", status_str[!status]);
    }

    return status;
}

void init_flash_info(uint8_t force)
{
    read_info(&g_flash_info);

    if (g_flash_info.magical != FLASH_MAGICAL || (force == 'y')) // flash未初始化
    {
        g_flash_info.magical = FLASH_MAGICAL;
        g_flash_info.end_flag = 0x69736e61733a7942;
        g_flash_info.version = STORAGE_VER;
        
        p_dev_storage_info = (dev_storage_info_t *)g_flash_info.data_field;
        //初始化数据
        p_dev_storage_info->w_flash_cnt = 0;
        extern void init_flash_param();
        init_flash_param();
        log_d("init default parameter.");
        //初始化数据
        write_info();
    }
    else
    {
        // read storage info
        p_dev_storage_info = (dev_storage_info_t *)g_flash_info.data_field;
    }
}