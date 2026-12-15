/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/*  PURPOSE: ZBOSS osif NVRAM functions.
 */

#define ZB_TRACE_FILE_ID    21494
#include <stdint.h>
#include <string.h>

#include "r_flash_api.h"
#include "zb_common.h"
#include "zb_osif.h"
#include "common_data.h"

#ifdef ZB_USE_NVRAM

#define ZB_NVRAM_PAGE_BASE_ADDRESS(num)    (ZBOSS_PORT_CFG_STORAGE_FLASH_SETTINGS_START_ADDRESS + \
                                            (ZBOSS_PORT_CFG_STORAGE_FLASH_SWAP_PAGE_SIZE * (num)))

/* num_blocks value that erases one NVMC word. */
#define ZB_NVRAM_ERASE_ONE_WORD    (1U)

static struct
{
    uint32_t start_address;
    uint32_t block_size;
    uint32_t write_size;
} flash_characteristics;

__STATIC_INLINE zb_uint32_t align_to_word (zb_uint32_t address)
{
    return address / flash_characteristics.write_size * flash_characteristics.write_size;
}

__STATIC_INLINE zb_uint8_t get_pos_inside_word (zb_uint32_t address)
{
    /* Sanity check that the modulo to be returned will be not more than ZB_UINT8_MAX */
    ZB_ASSERT(flash_characteristics.write_size <= ZB_UINT8_MAX + 1U);
    return (uint8_t)(address % flash_characteristics.write_size);
}

void zb_osif_nvram_init (const zb_char_t * name)
{
    ZVUNUSED(name);
    fsp_err_t err;

    /* Open the flash instance. */
    err = gp_zboss_port_flash_instance->p_api->open(gp_zboss_port_flash_instance->p_ctrl,
                                                    gp_zboss_port_flash_instance->p_cfg);

    /* Some tests call this function before zb_init(), which calls it again. Keep the first init result. */
    if (FSP_ERR_ALREADY_OPEN == err)
    {
        return;
    }

    ZB_ASSERT(FSP_SUCCESS == err);

    flash_info_t flash_info;
    gp_zboss_port_flash_instance->p_api->infoGet(gp_zboss_port_flash_instance->p_ctrl, &flash_info);
    flash_characteristics.start_address = ZBOSS_PORT_CFG_STORAGE_FLASH_SETTINGS_START_ADDRESS;
    flash_characteristics.block_size    = flash_info.code_flash.p_block_array[0].block_size;
    flash_characteristics.write_size    = flash_info.code_flash.p_block_array[0].block_size_write;

    if (flash_characteristics.write_size > ZBOSS_PORT_CFG_STORAGE_FLASH_MAX_EXPECTED_WORD_SIZE)
    {
        TRACE_MSG(TRACE_ERROR, "Flash Word Size is not compatible with Porting Layer Buffer Size", (FMT__0));
        ZB_ASSERT(ZB_FALSE);
    }

    ZB_ASSERT(FSP_SUCCESS == err);
}

#ifdef ZB_ZBOSS_DEINIT
void zb_osif_nvram_deinit (void)
{
    TRACE_MSG(TRACE_COMMON3, "Dummy for: zb_osif_nvram_deinit page", (FMT__0));
}

#endif                                 /* ZB_ZBOSS_DEINIT */

zb_uint32_t zb_get_nvram_page_length (void)
{
    return ZBOSS_PORT_CFG_STORAGE_FLASH_SWAP_PAGE_SIZE;
}

zb_uint8_t zb_get_nvram_page_count (void)
{
    return ZBOSS_PORT_CFG_STORAGE_FLASH_SWAP_PAGE_NUM > 0xFFu ? 0xFFu : ZBOSS_PORT_CFG_STORAGE_FLASH_SWAP_PAGE_NUM;
}

zb_ret_t zb_osif_nvram_read (zb_uint8_t page, zb_uint32_t pos, zb_uint8_t * buf, zb_uint16_t len)
{
    if (page >= zb_get_nvram_page_count())
    {
        return RET_PAGE_NOT_FOUND;
    }

    if (pos + len > zb_get_nvram_page_length())
    {
        return RET_INVALID_PARAMETER;
    }

    TRACE_MSG(TRACE_COMMON1, "zb_osif_nvram_read %hd pos %d len %d", (FMT__H_D_D, page, pos, len));

    ZB_MEMCPY(buf, (void *) (ZB_NVRAM_PAGE_BASE_ADDRESS(page) + pos), len);

    return RET_OK;
}

static zb_ret_t word_erase (zb_uint32_t flash_address)
{
    fsp_err_t      err;
    flash_result_t blank_check_result;

    err = gp_zboss_port_flash_instance->p_api->blankCheck(gp_zboss_port_flash_instance->p_ctrl,
                                                          flash_address,
                                                          flash_characteristics.write_size,
                                                          &blank_check_result);
    ZB_ASSERT(FSP_SUCCESS == err);

    if (blank_check_result == FLASH_RESULT_NOT_BLANK)
    {
        err = gp_zboss_port_flash_instance->p_api->erase(gp_zboss_port_flash_instance->p_ctrl, flash_address, ZB_NVRAM_ERASE_ONE_WORD);
        ZB_ASSERT(FSP_SUCCESS == err);

        err = gp_zboss_port_flash_instance->p_api->blankCheck(gp_zboss_port_flash_instance->p_ctrl,
                                                              flash_address,
                                                              flash_characteristics.write_size,
                                                              &blank_check_result);
        ZB_ASSERT(FSP_SUCCESS == err);
    }

    return blank_check_result == FLASH_RESULT_BLANK ? RET_OK : RET_ERROR;
}

zb_ret_t zb_osif_nvram_write (zb_uint8_t page, zb_uint32_t pos, void * buf, zb_uint16_t len)
{
    fsp_err_t   err;
    zb_uint32_t head_word;
    zb_uint32_t tail_word;
    zb_uint8_t  head_pos;
    zb_uint8_t  tmp_word[ZBOSS_PORT_CFG_STORAGE_FLASH_MAX_EXPECTED_WORD_SIZE];

    if (page >= zb_get_nvram_page_count())
    {
        return RET_PAGE_NOT_FOUND;
    }

    if (pos + len > zb_get_nvram_page_length())
    {
        return RET_INVALID_PARAMETER;
    }

    pos += ZB_NVRAM_PAGE_BASE_ADDRESS(page);

    head_word = align_to_word(pos);
    tail_word = align_to_word(pos + len - 1);
    head_pos  = get_pos_inside_word(pos);

    if (head_word == tail_word)
    {
        ZB_MEMCPY(tmp_word, (uint8_t *) head_word, flash_characteristics.write_size);
        ZB_MEMCPY(tmp_word + head_pos, (uint8_t *) buf, len);

        /* Pre-write memory erasing */
        if (word_erase(head_word) != RET_OK)
        {
            return RET_ERROR;
        }

        err = gp_zboss_port_flash_instance->p_api->write(gp_zboss_port_flash_instance->p_ctrl,
                                                         (uint32_t) tmp_word,
                                                         head_word,
                                                         flash_characteristics.write_size);
        ZB_ASSERT(FSP_SUCCESS == err);
    }
    else
    {
        zb_uint8_t  head_len;
        zb_uint8_t  tail_len;
        zb_uint16_t full_words_block;
        head_len         = (ZB_U2B(head_pos)) ? (zb_uint8_t) (flash_characteristics.write_size - head_pos) : 0U;
        tail_len         = get_pos_inside_word(pos + len);
        full_words_block = (zb_uint16_t)(len - head_len - tail_len);
        ZB_ASSERT(full_words_block % flash_characteristics.write_size == 0U);

        if (ZB_U2B(head_pos))
        {
            ZB_MEMCPY(tmp_word, (uint8_t *) head_word, flash_characteristics.write_size);
            ZB_MEMCPY(tmp_word + head_pos, (uint8_t *) buf, head_len);

            /* Pre-write memory erasing */
            if (word_erase(head_word) != RET_OK)
            {
                return RET_ERROR;
            }

            err = gp_zboss_port_flash_instance->p_api->write(gp_zboss_port_flash_instance->p_ctrl,
                                                             (uint32_t) tmp_word,
                                                             head_word,
                                                             flash_characteristics.write_size);
            ZB_ASSERT(FSP_SUCCESS == err);
        }

        if (ZB_U2B(full_words_block))
        {
            zb_uint32_t idx = 0;
            head_word += ZB_U2B(head_len) ? flash_characteristics.write_size : 0U;

            /* Pre-write memory erasing */
            for (idx = 0; idx < full_words_block / flash_characteristics.write_size; idx++)
            {
                if (word_erase(head_word + idx * flash_characteristics.write_size) != RET_OK)
                {
                    return RET_ERROR;
                }
            }

            err = gp_zboss_port_flash_instance->p_api->write(gp_zboss_port_flash_instance->p_ctrl,
                                                             (uint32_t) buf + head_len,
                                                             head_word,
                                                             full_words_block);
            ZB_ASSERT(FSP_SUCCESS == err);
        }

        if (ZB_U2B(tail_len))
        {
            ZB_MEMCPY(tmp_word, (uint8_t *) tail_word, flash_characteristics.write_size);
            ZB_MEMCPY(tmp_word, (uint8_t *) ((uint32_t) buf + len - tail_len), tail_len);

            /* Pre-write memory erasing */
            if (word_erase(tail_word) != RET_OK)
            {
                return RET_ERROR;
            }

            err = gp_zboss_port_flash_instance->p_api->write(gp_zboss_port_flash_instance->p_ctrl,
                                                             (uint32_t) tmp_word,
                                                             tail_word,
                                                             flash_characteristics.write_size);
            ZB_ASSERT(FSP_SUCCESS == err);
        }
    }

    return (ZB_MEMCMP((uint8_t *) buf, (uint8_t *) pos, len) == 0U) ? RET_OK : RET_ERROR;
}

zb_ret_t zb_osif_nvram_erase_async (zb_uint8_t page)
{
    fsp_err_t      err;
    flash_result_t blank_check_result;

    if (page >= zb_get_nvram_page_count())
    {
        return RET_PAGE_NOT_FOUND;
    }

    for (uint16_t word_index = 0; word_index < ZBOSS_PORT_CFG_STORAGE_FLASH_SWAP_PAGE_SIZE / flash_characteristics.write_size; word_index++)
    {
        if (word_erase(ZB_NVRAM_PAGE_BASE_ADDRESS(page) + word_index * flash_characteristics.write_size) != RET_OK)
        {
            return RET_ERROR;
        }
    }

    err = gp_zboss_port_flash_instance->p_api->blankCheck(gp_zboss_port_flash_instance->p_ctrl,
                                                          ZB_NVRAM_PAGE_BASE_ADDRESS(page),
                                                          ZBOSS_PORT_CFG_STORAGE_FLASH_SWAP_PAGE_SIZE,
                                                          &blank_check_result);
    ZB_ASSERT(FSP_SUCCESS == err);

    if (blank_check_result != FLASH_RESULT_BLANK)
    {
        return RET_ERROR;
    }

    zb_nvram_erase_finished(page);

    return RET_OK;
}

void zb_osif_nvram_flush (void)
{
}

void * zb_osif_ota_open_storage (void)
{
    return NULL;
}

void zb_osif_ota_close_storage (void * dev)
{
    (void) dev;
}

void zb_osif_ota_erase_fw (void * dev, zb_uint_t offset, zb_uint_t size)
{
    (void) dev;
    (void) offset;
    (void) size;
}

zb_uint32_t zb_osif_ota_get_erase_portion (void)
{
    return 0;
}

void zb_osif_ota_write (void * dev, zb_uint8_t * data, zb_uint32_t off, zb_uint32_t block_size, zb_uint32_t image_size)
{
    (void) dev;
    (void) data;
    (void) off;
    (void) block_size;
    (void) image_size;
}

void zb_osif_ota_mark_fw_ready (void * ota_dev, zb_uint32_t size, zb_uint32_t revision)
{
    (void) ota_dev;
    (void) size;
    (void) revision;
}

void zb_osif_ota_mark_fw_absent (void)
{
}

void zb_osif_ota_mark_fw_updated (void)
{
}

zb_bool_t zb_osif_ota_verify_integrity (void * dev, zb_uint32_t raw_len)
{
    (void) dev;
    (void) raw_len;

    return ZB_FALSE;
}

zb_bool_t zb_osif_ota_verify_integrity_async (void * dev, zb_uint32_t raw_len)
{
    (void) dev;
    (void) raw_len;

    return ZB_FALSE;
}

void zb_osif_ota_verify_integrity_done (zb_uint8_t integrity_is_ok)
{
    (void) integrity_is_ok;
}

void zb_osif_ota_read (void * dev, zb_uint8_t * data, zb_uint32_t addr, zb_uint32_t size)
{
    (void) dev;
    (void) data;
    (void) addr;
    (void) size;
}

zb_bool_t zb_osif_ota_fw_size_ok (zb_uint32_t image_size)
{
    (void) image_size;

    return ZB_FALSE;
}

zb_uint8_t * zb_osif_ota_srv_get_image (void * dev, zb_uint32_t offset, zb_uint32_t len)
{
    (void) dev;
    (void) offset;
    (void) len;

    return (zb_uint8_t *) dev;
}

zb_uint8_t * zb_osif_ota_srv_get_image_header (void * dev)
{
    return (zb_uint8_t *) dev;
}

#ifdef ZB_PRODUCTION_CONFIG

 #define ZB_OSIF_PRODUCTION_CONFIG_BLOCK_ADDRESS    (ZBOSS_PORT_CFG_STORAGE_FLASH_PROD_CONFIG_START_ADDRESS)

 #define ZB_OSIF_PRODUCTION_CONFIG_MAGIC            {0xE7, 0x37, 0xDD, 0xF6}
 #define ZB_OSIF_PRODUCTION_CONFIG_MAGIC_SIZE       (4)

 #define ZB_OSIF_PRODUCTION_CONFIG_HEADER_POS       (ZB_OSIF_PRODUCTION_CONFIG_BLOCK_ADDRESS + \
                                                     ZB_OSIF_PRODUCTION_CONFIG_MAGIC_SIZE)

static zb_ret_t nvram_addr_read (zb_uint32_t address, zb_uint16_t len, zb_uint8_t * buf)
{
    if (!len)
    {
        return RET_INVALID_PARAMETER_2;
    }

    if (!buf)
    {
        return RET_INVALID_PARAMETER_3;
    }

    ZB_MEMCPY(buf, ((uint8_t *) address), len);

    return RET_OK;
}

zb_bool_t zb_osif_prod_cfg_check_presence (void)
{
    zb_uint8_t hdr[] = ZB_OSIF_PRODUCTION_CONFIG_MAGIC;
    zb_uint8_t buffer[ZB_OSIF_PRODUCTION_CONFIG_MAGIC_SIZE];
    zb_ret_t   ret = nvram_addr_read(ZB_OSIF_PRODUCTION_CONFIG_BLOCK_ADDRESS,
                                     ZB_OSIF_PRODUCTION_CONFIG_MAGIC_SIZE,
                                     buffer);

    return (RET_OK == ret) ? (ZB_MEMCMP(buffer, hdr, sizeof(buffer)) == 0) : ZB_FALSE;
}

zb_ret_t zb_osif_prod_cfg_read_header (zb_uint8_t * prod_cfg_hdr, zb_uint16_t hdr_len)
{
    return nvram_addr_read(ZB_OSIF_PRODUCTION_CONFIG_HEADER_POS, hdr_len, prod_cfg_hdr);
}

zb_ret_t zb_osif_prod_cfg_read (zb_uint8_t * buffer, zb_uint16_t len, zb_uint16_t offset)
{
    return nvram_addr_read(ZB_OSIF_PRODUCTION_CONFIG_HEADER_POS + offset, len, buffer);
}

#endif                                 /* ZB_PRODUCTION_CONFIG */

#endif /* ZB_USE_NVRAM */
