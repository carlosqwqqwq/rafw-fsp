/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <strings.h>
#include <stdio.h>
#include "rm_ota_w.h"
#include "rm_ota_w_api.h"
#include "rm_ota_w_util_api.h"
#include "r_ospi_w.h"
#include "FreeRTOS.h"
#include "task.h"

#ifndef FLASH_SECTOR_SIZE
 #define FLASH_SECTOR_SIZE    (OSPI_W_FLASH_SECTOR_SIZE)
#endif

extern const ota_instance_t * p_ota_instance;

#define R_OTA_FLASH_CTRL      (((const spi_flash_instance_t *) p_ota_instance->p_cfg->p_spi_flash)->p_ctrl)
#define R_OTA_FLASH_CFG       (((const spi_flash_instance_t *) p_ota_instance->p_cfg->p_spi_flash)->p_cfg)
#define R_OTA_FLASH_API       (((const spi_flash_instance_t *) p_ota_instance->p_cfg->p_spi_flash)->p_api)

#define OTA_SFLASH_WRITE_RETRY  (3)

/***********************************************************************************************************************
 * Private global variables
 **********************************************************************************************************************/
static bool ota_sflash_open_flag = false;

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/
static bool rm_ota_w_util_in_region(uint32_t sflash_addr, uint32_t len, uint32_t start, uint32_t last_addr)
{
    return (sflash_addr >= start) && (sflash_addr <= last_addr) && (len <= (last_addr - sflash_addr + 1U));
}

static bool rm_ota_w_util_is_valid_addr(uint32_t sflash_addr, uint32_t len)
{
    /* NVRAM (all segments) holds device state and is never read, written or erased by OTA */
    uint32_t nvram_end = SF_NVRAM_AREA + SF_NVRAM_AREA_SIZE;

    if ((len == 0U) || ((sflash_addr < nvram_end) && ((sflash_addr + len) > SF_NVRAM_AREA)))
    {
        return false;
    }

    return rm_ota_w_util_in_region(sflash_addr, len, SF_BASE_ADDR, SF_RTOS_0_END)
           || rm_ota_w_util_in_region(sflash_addr, len, SF_TLS_CERT_BASE_ADDR, SF_TLS_CERT_BASE_ADDR_END)
           || rm_ota_w_util_in_region(sflash_addr, len, SF_RTOS_1, SF_RTOS_1_END)
           || rm_ota_w_util_in_region(sflash_addr, len, SF_USER_AREA, SF_USER_AREA_END);
}

static bool rm_ota_w_util_sflash_open(void)
{
    if (!ota_sflash_open_flag)
    {
        if (R_OTA_FLASH_API->open(R_OTA_FLASH_CTRL, R_OTA_FLASH_CFG) != FSP_SUCCESS)
        {
            printf("[%s:%d] Failed to open sflash\n", __func__, __LINE__);
            return false;
        }
        ota_sflash_open_flag = true;
    }

    return true;
}

bool rm_ota_w_util_api_sflash_read (uint32_t sflash_addr, void * rd_buf, uint32_t len)
{
    if (rd_buf == NULL 
        || !rm_ota_w_util_is_valid_addr(sflash_addr, len))
    {
        printf("[%s:%d] Out of range address or Null buffer\n", __func__, __LINE__);
        return false;
    }

    // RRQ61X runs on the XIP it can read the flash contents through the memcpy() function
    memcpy((void *) rd_buf, (void *) (sflash_addr | OSPI_W_DEVICE_START_ADDRESS_DATA), len);

    return true;
}

bool rm_ota_w_util_api_sflash_write (uint32_t sflash_addr, char * wr_buf, uint32_t len)
{
    uint32_t addr_offset = 0;
    char   * buff_ptr    = NULL;
    uint32_t tot_len     = 0;
    uint32_t write_len   = 0;
    char   * stash_buf   = NULL;
    uint32_t stash_len   = 0;
    uint32_t retrycnt    = 0;
    bool     result      = false;

    if (wr_buf == NULL 
        || !rm_ota_w_util_is_valid_addr(sflash_addr, len))
    {
        printf("[%s:%d] Out of range address or Null buffer\n", __func__, __LINE__);
        return false;
    }

    if (sflash_addr % FLASH_SECTOR_SIZE)
    {
        printf("[%s:%d] Flash address offset must be 4Kbyte-aligned\n", __func__, __LINE__);
        return false;
    }

    if (!rm_ota_w_util_sflash_open())
    {
        return false;
    }

    addr_offset = sflash_addr;
    buff_ptr    = wr_buf;
    tot_len     = len;

    while (tot_len > 0)
    {
        if (tot_len > FLASH_SECTOR_SIZE)
        {
            write_len = FLASH_SECTOR_SIZE;
        }
        else
        {
            write_len = tot_len;
        }

        // Stash buffer processing (only when smaller than sector size)
        stash_len = 0;
        if (write_len < FLASH_SECTOR_SIZE)
        {
            stash_len = FLASH_SECTOR_SIZE - write_len;
            stash_buf = (char *) pvPortMalloc(stash_len);
            if (stash_buf == NULL)
            {
                printf("[%s:%d] Failed to allocate buffer(%ld bytes)\n", __func__, __LINE__, stash_len);
                goto finish;
            }

            // Read data to preserve (before erase)
            memcpy((void *) stash_buf,
                   (void *) ((addr_offset + write_len) | OSPI_W_DEVICE_START_ADDRESS_DATA),
                   stash_len);
        }

        // Flash erase (always FLASH_SECTOR_SIZE)
        if (R_OTA_FLASH_API->erase(R_OTA_FLASH_CTRL, 
                                    (uint8_t *) (addr_offset | OSPI_W_DEVICE_START_ADDRESS_DATA),
                                   FLASH_SECTOR_SIZE) != FSP_SUCCESS)
        {
            printf("[%s:%d] Flash erase failed(addr=0x%lx, size=%d)\n",
                   __func__, __LINE__, addr_offset, FLASH_SECTOR_SIZE);
            goto finish;
        }

        // Writing user data
        retrycnt = OTA_SFLASH_WRITE_RETRY;
        while (retrycnt-- > 0)
        {
            if (R_OTA_FLASH_API->write(R_OTA_FLASH_CTRL, 
                                        (uint8_t *) buff_ptr,
                                        (uint8_t *) (addr_offset | OSPI_W_DEVICE_START_ADDRESS_DATA),
                                        (uint32_t) write_len) != FSP_SUCCESS)
            {
                if (retrycnt == 0)
                {
                    printf("[%s:%d] Flash write failed(addr=0x%lx, size=%ld)\n", 
                            __func__, __LINE__, addr_offset, write_len);
                    goto finish;
                }
                taskYIELD();    // For context switching
            }
            else
            {
                // Successfully wrote user data, break out of retry loop
                break;
            }
        }

        // Restoring Stash data (to the correct address)
        if (stash_len > 0)
        {
            retrycnt = OTA_SFLASH_WRITE_RETRY;
            while (retrycnt-- > 0)
            {
                if (R_OTA_FLASH_API->write(R_OTA_FLASH_CTRL, 
                                            (uint8_t *) stash_buf,
                                            (uint8_t *) ((addr_offset + write_len) | OSPI_W_DEVICE_START_ADDRESS_DATA),
                                            (uint32_t) stash_len) != FSP_SUCCESS)
                {
                    if (retrycnt == 0)
                    {
                        printf("[%s:%d] Flash stash write failed(addr=0x%lx, size=%ld)\n", 
                            __func__, __LINE__, addr_offset + write_len, stash_len);
                        goto finish;
                    }
                    taskYIELD();    // For context switching
                }
                else
                {
                    // Successfully wrote stash data, break out of retry loop
                    break;
                }
            }

            vPortFree(stash_buf);
            stash_buf = NULL;
        }

        // Move to the next sector
        addr_offset += FLASH_SECTOR_SIZE;
        buff_ptr    += write_len;
        tot_len     -= write_len;
        
        taskYIELD();    // For context switching
    }

    result = true;
    
finish:
    if (stash_buf)
    {
        vPortFree(stash_buf);
        stash_buf = NULL;
    }

    if (!result)
    {
        printf("[%s:%d] Failed (remaining size = %ld)\n", __func__, __LINE__, tot_len);
    }

    return result;
}

bool rm_ota_w_util_api_sflash_erase (uint32_t sflash_addr, uint32_t len)
{
    uint32_t  addr_offset = 0;
    uint32_t  tot_len     = 0;
    uint32_t  write_len   = 0;
    uint8_t * stash_buf   = NULL;
    uint32_t  stash_len   = 0;
    uint32_t  retrycnt    = 0;
    bool      result      = false;

    if (!rm_ota_w_util_is_valid_addr(sflash_addr, len))
    {
        printf("[%s:%d] Out of range\n", __func__, __LINE__);
        return false;
    }

    if (sflash_addr % FLASH_SECTOR_SIZE)
    {
        printf("[%s:%d] Flash address offset must be 4Kbyte-aligned\n", __func__, __LINE__);
        return false;
    }

    if (!rm_ota_w_util_sflash_open())
    {
        return false;
    }

    addr_offset = sflash_addr;
    tot_len     = (unsigned int) len;

    while (tot_len > 0)
    {
        // Calculating the length to process in the current sector
        if (tot_len > FLASH_SECTOR_SIZE)
        {
            write_len = FLASH_SECTOR_SIZE;
        }
        else
        {
            write_len = tot_len;
        }

        // Handling Stash buffer (only when smaller than sector size)
        stash_len = 0;
        if (write_len < FLASH_SECTOR_SIZE)
        {
            stash_len = FLASH_SECTOR_SIZE - write_len;
            stash_buf = (unsigned char *) pvPortMalloc(stash_len);
            if (stash_buf == NULL)
            {
                printf("[%s:%d] Failed to allocate buffer(%ld bytes)\n", __func__, __LINE__, stash_len);
                goto finish;
            }

            // Read data to preserve (before erase)
            memcpy((void *) stash_buf,
                   (void *) ((addr_offset + write_len) | OSPI_W_DEVICE_START_ADDRESS_DATA),
                   stash_len);
        }

        // Flash erase (FLASH_SECTOR_SIZE)
        if (R_OTA_FLASH_API->erase(R_OTA_FLASH_CTRL, 
                                    (uint8_t *) (addr_offset | OSPI_W_DEVICE_START_ADDRESS_DATA),
                                   FLASH_SECTOR_SIZE) != FSP_SUCCESS)
        {
            printf("[%s:%d] Flash erase failed(addr=0x%lx, size=%d)\n",
                   __func__, __LINE__, addr_offset, FLASH_SECTOR_SIZE);
            goto finish;
        }

        // Restoring Stash data (after erase)
        if (stash_len > 0)
        {
            retrycnt = OTA_SFLASH_WRITE_RETRY;
            while (retrycnt-- > 0)
            {
                if (R_OTA_FLASH_API->write(R_OTA_FLASH_CTRL, 
                                            (uint8_t *) stash_buf,
                                            (uint8_t *) ((addr_offset + write_len) | OSPI_W_DEVICE_START_ADDRESS_DATA),
                                            (uint32_t) stash_len) != FSP_SUCCESS)
                {
                    if (retrycnt == 0)
                    {
                        printf("[%s:%d] Flash stash write failed(addr=0x%lx, size=%ld)\n", 
                            __func__, __LINE__, addr_offset + write_len, stash_len);
                        goto finish;
                    }
                    taskYIELD();    // For context switching
                }
                else
                {
                    // Successfully wrote stash data, break out of retry loop
                    break;
                }
            }

            vPortFree(stash_buf);
            stash_buf = NULL;
        }

        addr_offset += FLASH_SECTOR_SIZE;
        tot_len -= write_len;
        
        taskYIELD();    // For context switching
    }

    result = true;
    
finish:
    if (stash_buf)
    {
        vPortFree(stash_buf);
        stash_buf = NULL;
    }

    if (!result)
    {
        printf("[%s:%d] Failed (remaining size = %ld)\n", __func__, __LINE__, tot_len);
    }

    return result;
}

bool rm_ota_w_util_api_sflash_copy (uint32_t dest_addr, uint32_t src_addr, uint32_t len)
{
    uint32_t offset   = 0;
    uint32_t loop_cnt = 0;
    uint32_t copy_len = 0;
    uint32_t tmp_len  = 0;
    char   * buf      = NULL;
    bool     result   = false;

    if (!rm_ota_w_util_is_valid_addr(dest_addr, len) 
        || !rm_ota_w_util_is_valid_addr(src_addr, len))
    {
        printf("[%s:%d] Flash address out of range\n", __func__, __LINE__);
        return false;
    }

    if ((dest_addr % FLASH_SECTOR_SIZE) || (src_addr % FLASH_SECTOR_SIZE))
    {
        printf("[%s:%d] Flash address offset must be 4Kbyte-aligned\n", __func__, __LINE__);
        return false;
    }

    if ((dest_addr < src_addr + len) && (src_addr < dest_addr + len))
    {
        printf("[%s:%d] Source and destination address ranges overlap\n", __func__, __LINE__);
        return false;
    }

    copy_len = len;
    loop_cnt = len / FLASH_SECTOR_SIZE;

    if (len % FLASH_SECTOR_SIZE)
    {
        loop_cnt = loop_cnt + 1;
    }

    buf = (char *) pvPortMalloc(FLASH_SECTOR_SIZE + 1);
    if (buf == NULL)
    {
        printf("[%s:%d] Fail to alloc memory(%d bytes)\n", __func__, __LINE__, FLASH_SECTOR_SIZE + 1);
        return false;
    }

    while (loop_cnt--)
    {
        // Calculate remaining length
        tmp_len = (copy_len - offset > FLASH_SECTOR_SIZE) ? FLASH_SECTOR_SIZE : (copy_len - offset);
        
        // Read from src_addr + offset
        if (!rm_ota_w_util_api_sflash_read(src_addr + offset, buf, tmp_len))
        {
            printf("[%s:%d] Read failed at offset %ld\n", __func__, __LINE__, offset);
            goto finish;
        }

        if (!rm_ota_w_util_api_sflash_write(dest_addr + offset, buf, tmp_len))
        {
            printf("[%s:%d] Write failed at offset %ld\n", __func__, __LINE__, offset);
            goto finish;
        }

        offset += tmp_len;

        taskYIELD();    // For context switching
    }

    result = true;
    
finish:
    if (buf != NULL)
    {
        vPortFree(buf);
        buf = NULL;
    }

    return result;
}


