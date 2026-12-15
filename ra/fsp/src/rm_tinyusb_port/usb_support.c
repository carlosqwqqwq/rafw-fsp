/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#include "hal_data.h"
#include <dfu.h>
#include <tusb.h>
#include <usbd.h>
#include "usb_support.h"

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/
#define BOARD_TUD_RHPORT    0
#define TEST_TIMEOUT        20000

#define IOPORT_CFG_NAME     g_bsp_pin_cfg
#define IOPORT_CFG_CTRL     g_gpio_w_ctrl

#define VDD_LEVEL_0v80      0xC
#define VDD_LEVEL_0v65      0x6

/***********************************************************************************************************************
 * Private global variables and functions
 **********************************************************************************************************************/

extern size_t board_get_unique_id(uint8_t id[], size_t max_len);

extern usbd_cfg_t      g_usbd_cfg;
extern usbd_instance_t g_usbd_instance;

const char * upload_image[2] =
{
    "Hello world from TinyUSB DFU! - Partition 0",
    "Hello world from TinyUSB DFU! - Partition 1"
};

static dfu_download_status_cb_t dfu_download_status_cb = NULL;
static dfu_manifest_status_cb_t dfu_manifest_status_cb = NULL;
static dfu_upload_status_cb_t   dfu_upload_status_cb   = NULL;

void usb_hw_init(void);

__WEAK void ext_usb_hw_init (void) {
};
__WEAK void ext_tud_mount_cb (void) {
};
__WEAK void ext_tud_umount_cb (void) {
};
__WEAK void ext_tud_suspend_cb (bool remote_wakeup_en) {
};
__WEAK void ext_tud_resume_cb (void) {
};
__WEAK void ext_tud_dfu_download_cb (uint8_t alt, uint16_t block_num, const uint8_t * data, uint16_t length) {
};
__WEAK void ext_tud_dfu_manifest_cb (uint8_t alt) {
};
__WEAK uint16_t ext_tud_dfu_upload_cb (uint8_t alt, uint16_t block_num, uint8_t * data, uint16_t length) {
    return 0;
};
__WEAK void ext_tud_dfu_abort_cb (uint8_t alt) {
};
__WEAK void ext_tud_dfu_detach_cb (void) {
};
__WEAK void ext_tud_dfu_get_timeout_cb (uint8_t alt, uint8_t state) {
};

__WEAK size_t ext_usb_get_serial_str (uint16_t * p_desc_str, size_t max_chars)
{
    uint8_t uid[16] TU_ATTR_ALIGNED(4);
    size_t  uid_len = board_get_unique_id(uid, sizeof(uid));
    if (uid_len > max_chars / 2U)
    {
        uid_len = max_chars / 2U;
    }

    static const char hex[] = "0123456789ABCDEF";
    for (size_t i = 0; i < uid_len; i++)
    {
        p_desc_str[i * 2U + 0U] = (uint16_t) hex[(uid[i] >> 4U) & 0xFU];
        p_desc_str[i * 2U + 1U] = (uint16_t) hex[uid[i] & 0xFU];
    }

    return 2U * uid_len;
};

void usb_hw_init (void)
{
    rm_tinyusb_port_device_instance_set(&g_usbd_instance);
    ext_usb_hw_init();
}

// --------------------------------------------------------------------+
// Device callbacks
// --------------------------------------------------------------------+

// Invoked when device is mounted
void tud_mount_cb (void) {
    ext_tud_mount_cb();
}

// Invoked when device is unmounted
void tud_umount_cb (void) {
    ext_tud_umount_cb();
}

// Invoked when usb bus is suspended
// remote_wakeup_en : if host allow us  to perform remote wakeup
// Within 7ms, device must draw an average of current less than 2.5 mA from bus
void tud_suspend_cb (bool remote_wakeup_en) {
    ext_tud_suspend_cb(remote_wakeup_en);
}

// Invoked when usb bus is resumed
void tud_resume_cb (void) {
    ext_tud_resume_cb();
}

// Invoked when received DFU_DNLOAD (wLength>0) following by DFU_GETSTATUS (state=DFU_DNBUSY) requests
// This callback could be returned before flashing op is complete (async).
// Once finished flashing, application must call tud_dfu_finish_flashing()
void tud_dfu_download_cb (uint8_t alt, uint16_t block_num, const uint8_t * data, uint16_t length) {
    ext_tud_dfu_download_cb(alt, block_num, data, length);

    dfu_status_t status = DFU_STATUS_OK;

    dfu_download_status_cb_t download_cb = dfu_download_status_cb;
    if (NULL != download_cb)
    {
        status = download_cb(alt, block_num, data, length);
    }

    tud_dfu_finish_flashing(status);
}

// Invoked when download process is complete, received DFU_DNLOAD (wLength=0) following by DFU_GETSTATUS (state=Manifest)
// Application can do checksum, or actual flashing if buffered entire image previously.
// Once finished flashing, application must call tud_dfu_finish_flashing()
void tud_dfu_manifest_cb (uint8_t alt) {
    ext_tud_dfu_manifest_cb(alt);

    dfu_status_t status = DFU_STATUS_OK;

    dfu_manifest_status_cb_t manifest_cb = dfu_manifest_status_cb;
    if (NULL != manifest_cb)
    {
        status = manifest_cb(alt);
    }

    tud_dfu_finish_flashing(status);
}

// Invoked when received DFU_UPLOAD request
// Application must populate data with up to length bytes and
// Return the number of written bytes
uint16_t tud_dfu_upload_cb (uint8_t alt, uint16_t block_num, uint8_t * data, uint16_t length) {
    uint16_t number_of_bytes_read = ext_tud_dfu_upload_cb(alt, block_num, data, length);

    dfu_status_t status = DFU_STATUS_OK;

    dfu_upload_status_cb_t upload_cb = dfu_upload_status_cb;
    if (NULL != upload_cb)
    {
        status = upload_cb(alt, block_num, data, length);
    }

    // For the upload case there isn't any official way to report an error. If an error
    // occurs a zero is returned to stop the transfer immediately
    const uint16_t xfer_len = (DFU_STATUS_OK == status) ? number_of_bytes_read : (0);

    return xfer_len;
}

// Invoked when the Host has terminated a download or upload transfer
void tud_dfu_abort_cb (uint8_t alt) {
    ext_tud_dfu_abort_cb(alt);
}

// Invoked when a DFU_DETACH request is received
void tud_dfu_detach_cb (void) {
    ext_tud_dfu_detach_cb();
}

// Invoked right before tud_dfu_download_cb() (state=DFU_DNBUSY) or tud_dfu_manifest_cb() (state=DFU_MANIFEST)
// Application return timeout in milliseconds (bwPollTimeout) for the next download/manifest operation.
// During this period, USB host won't try to communicate with us.
uint32_t tud_dfu_get_timeout_cb (uint8_t alt, uint8_t state) {
    ext_tud_dfu_get_timeout_cb(alt, state);

    if (state == DFU_DNBUSY)
    {
        // For this example
        // - Atl0 Flash is fast : 1   ms

        // - Alt1 EEPROM is slow: 100 ms
        return (alt == 0) ? 1 : 100;
    }
    else if (state == DFU_MANIFEST)
    {

        // since we don't buffer entire image and do any flashing in manifest stage
        return 0;
    }
    else
    {
        // nothing to do
    }

    return 0;
}

void usb_register_dfu_download_status_cb (dfu_download_status_cb_t download_status_cb)
{
    if (NULL != download_status_cb)
    {
        dfu_download_status_cb = download_status_cb;
    }
}

void usb_register_dfu_manifest_status_cb (dfu_manifest_status_cb_t manifest_status_cb)
{
    if (NULL != manifest_status_cb)
    {
        dfu_manifest_status_cb = manifest_status_cb;
    }
}

void usb_register_dfu_upload_status_cb (dfu_upload_status_cb_t upload_status_cb)
{
    if (NULL != upload_status_cb)
    {
        dfu_upload_status_cb = upload_status_cb;
    }
}

// ============================================================================
// MSC (Mass Storage Class) Callbacks
// ============================================================================

#if (CFG_TUD_MSC)

__WEAK uint8_t ext_tud_msc_get_maxlun_cb (void)
{
    return 1U;
}

__WEAK bool ext_tud_msc_test_unit_ready_cb (uint8_t lun)
{
    FSP_PARAMETER_NOT_USED(lun);

    return false;
}

__WEAK void ext_tud_msc_capacity_cb (uint8_t lun, uint32_t * p_block_count, uint16_t * p_block_size)
{
    FSP_PARAMETER_NOT_USED(lun);

    if ((NULL == p_block_count) || (NULL == p_block_size))
    {
        return;
    }

    *p_block_count = 0U;
    *p_block_size  = 0U;
}

__WEAK int32_t ext_tud_msc_read10_cb (uint8_t lun, uint32_t lba, uint32_t offset, void * p_buffer, uint32_t bufsize)
{
    FSP_PARAMETER_NOT_USED(lun);
    FSP_PARAMETER_NOT_USED(lba);
    FSP_PARAMETER_NOT_USED(offset);
    FSP_PARAMETER_NOT_USED(p_buffer);
    FSP_PARAMETER_NOT_USED(bufsize);

    return -1;
}

__WEAK int32_t ext_tud_msc_write10_cb (uint8_t lun, uint32_t lba, uint32_t offset, uint8_t * p_buffer, uint32_t bufsize)
{
    FSP_PARAMETER_NOT_USED(lun);
    FSP_PARAMETER_NOT_USED(lba);
    FSP_PARAMETER_NOT_USED(offset);
    FSP_PARAMETER_NOT_USED(p_buffer);
    FSP_PARAMETER_NOT_USED(bufsize);

    return -1;
}

__WEAK int32_t ext_tud_msc_scsi_cb (uint8_t lun, const uint8_t scsi_cmd[16], void * p_buffer, uint16_t bufsize)
{
    FSP_PARAMETER_NOT_USED(lun);
    FSP_PARAMETER_NOT_USED(scsi_cmd);
    FSP_PARAMETER_NOT_USED(p_buffer);
    FSP_PARAMETER_NOT_USED(bufsize);

    return -1;
}

__WEAK bool ext_tud_msc_is_writable_cb (uint8_t lun)
{
    FSP_PARAMETER_NOT_USED(lun);

    return false;
}

bool tud_msc_test_unit_ready_cb (uint8_t lun)
{
    return ext_tud_msc_test_unit_ready_cb(lun);
}

uint8_t tud_msc_get_maxlun_cb (void)
{
    return ext_tud_msc_get_maxlun_cb();
}

void tud_msc_capacity_cb (uint8_t lun, uint32_t * block_count, uint16_t * block_size)
{
    ext_tud_msc_capacity_cb(lun, block_count, block_size);
}

int32_t tud_msc_read10_cb (uint8_t lun, uint32_t lba, uint32_t offset, void * buffer, uint32_t bufsize)
{
    return ext_tud_msc_read10_cb(lun, lba, offset, buffer, bufsize);
}

int32_t tud_msc_write10_cb (uint8_t lun, uint32_t lba, uint32_t offset, uint8_t * buffer, uint32_t bufsize)
{
    return ext_tud_msc_write10_cb(lun, lba, offset, buffer, bufsize);
}

int32_t tud_msc_scsi_cb (uint8_t lun, const uint8_t scsi_cmd[16], void * buffer, uint16_t bufsize)
{
    return ext_tud_msc_scsi_cb(lun, scsi_cmd, buffer, bufsize);
}

bool tud_msc_is_writable_cb (uint8_t lun)
{
    return ext_tud_msc_is_writable_cb(lun);
}

#endif                                 /* CFG_TUD_MSC */

// ============================================================================
// HID (Human Interface Device) Callbacks
// ============================================================================

#if (CFG_TUD_HID)

__WEAK uint8_t const * ext_tud_hid_descriptor_report_cb (uint8_t instance)
{
    FSP_PARAMETER_NOT_USED(instance);

    return NULL;
}

__WEAK uint16_t ext_tud_hid_get_report_cb (uint8_t           instance,
                                           uint8_t           report_id,
                                           hid_report_type_t report_type,
                                           uint8_t         * buffer,
                                           uint16_t          reqlen)
{
    FSP_PARAMETER_NOT_USED(instance);
    FSP_PARAMETER_NOT_USED(report_id);
    FSP_PARAMETER_NOT_USED(report_type);
    FSP_PARAMETER_NOT_USED(buffer);
    FSP_PARAMETER_NOT_USED(reqlen);

    return 0;
}

__WEAK void ext_tud_hid_set_report_cb (uint8_t           instance,
                                       uint8_t           report_id,
                                       hid_report_type_t report_type,
                                       uint8_t const   * buffer,
                                       uint16_t          bufsize)
{
    FSP_PARAMETER_NOT_USED(instance);
    FSP_PARAMETER_NOT_USED(report_id);
    FSP_PARAMETER_NOT_USED(report_type);
    FSP_PARAMETER_NOT_USED(buffer);
    FSP_PARAMETER_NOT_USED(bufsize);
}

// Invoked when received GET REPORT DESCRIPTOR request
uint8_t const * tud_hid_descriptor_report_cb (uint8_t instance)
{
    return ext_tud_hid_descriptor_report_cb(instance);
}

// Invoked when received GET_REPORT control request
uint16_t tud_hid_get_report_cb (uint8_t           instance,
                                uint8_t           report_id,
                                hid_report_type_t report_type,
                                uint8_t         * buffer,
                                uint16_t          reqlen)
{
    return ext_tud_hid_get_report_cb(instance, report_id, report_type, buffer, reqlen);
}

// Invoked when received SET_REPORT control request or data on OUT endpoint
void tud_hid_set_report_cb (uint8_t           instance,
                            uint8_t           report_id,
                            hid_report_type_t report_type,
                            uint8_t const   * buffer,
                            uint16_t          bufsize)
{
    ext_tud_hid_set_report_cb(instance, report_id, report_type, buffer, bufsize);
}

#endif                                 /* CFG_TUD_HID */
