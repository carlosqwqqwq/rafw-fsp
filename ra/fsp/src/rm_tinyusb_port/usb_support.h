/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#ifndef USB_SUPPORT
#define USB_SUPPORT

#include "r_usb_device_api.h"
#include "class/dfu/dfu.h"

typedef dfu_status_t (* dfu_download_status_cb_t)(uint8_t alt, uint16_t block_num, const uint8_t * data,
                                                  uint16_t length);

typedef dfu_status_t (* dfu_manifest_status_cb_t)(uint8_t alt);

typedef dfu_status_t (* dfu_upload_status_cb_t)(uint8_t alt, uint16_t block_num, uint8_t * data, uint16_t length);

void usb_hw_init(void);

__WEAK void     ext_usb_hw_init(void);
__WEAK void     ext_tud_mount_cb(void);
__WEAK void     ext_tud_umount_cb(void);
__WEAK void     ext_tud_suspend_cb(bool remote_wakeup_en);
__WEAK void     ext_tud_resume_cb(void);
__WEAK void     ext_tud_dfu_download_cb(uint8_t alt, uint16_t block_num, const uint8_t * data, uint16_t length);
__WEAK void     ext_tud_dfu_manifest_cb(uint8_t alt);
__WEAK uint16_t ext_tud_dfu_upload_cb(uint8_t alt, uint16_t block_num, uint8_t * data, uint16_t length);
__WEAK void     ext_tud_dfu_abort_cb(uint8_t alt);
__WEAK void     ext_tud_dfu_detach_cb(void);
__WEAK void     ext_tud_dfu_get_timeout_cb(uint8_t alt, uint8_t state);

/* Called from tud_descriptor_string_cb() to build the USB serial number string
 * descriptor (STRID_SERIAL). The default implementation formats the chip unique
 * ID returned by board_get_unique_id() as a UTF-16-LE hex string.
 * Override this function in application code to provide a custom serial string. */
__WEAK size_t ext_usb_get_serial_str(uint16_t * p_desc_str, size_t max_chars);

#if (CFG_TUD_MSC)
__WEAK uint8_t ext_tud_msc_get_maxlun_cb(void);
__WEAK bool    ext_tud_msc_test_unit_ready_cb(uint8_t lun);
__WEAK void    ext_tud_msc_capacity_cb(uint8_t lun, uint32_t * p_block_count, uint16_t * p_block_size);
__WEAK int32_t ext_tud_msc_read10_cb(uint8_t lun, uint32_t lba, uint32_t offset, void * p_buffer, uint32_t bufsize);
__WEAK int32_t ext_tud_msc_write10_cb(uint8_t lun, uint32_t lba, uint32_t offset, uint8_t * p_buffer, uint32_t bufsize);
__WEAK int32_t ext_tud_msc_scsi_cb(uint8_t lun, const uint8_t scsi_cmd[16], void * p_buffer, uint16_t bufsize);
__WEAK bool    ext_tud_msc_is_writable_cb(uint8_t lun);

#endif

#if __has_include("fsp_cfg/tinyusb_hid_class_cfg.h") || __has_include("tinyusb_hid_class_cfg.h")
 #include "class/hid/hid_device.h"
__WEAK uint8_t const * ext_tud_hid_descriptor_report_cb(uint8_t instance);
__WEAK uint16_t        ext_tud_hid_get_report_cb(uint8_t           instance,
                                                 uint8_t           report_id,
                                                 hid_report_type_t report_type,
                                                 uint8_t         * buffer,
                                                 uint16_t          reqlen);
__WEAK void ext_tud_hid_set_report_cb(uint8_t           instance,
                                      uint8_t           report_id,
                                      hid_report_type_t report_type,
                                      uint8_t const   * buffer,
                                      uint16_t          bufsize);

/* Default report descriptor used by usb_hid_callbacks.c and usb_descriptors.c.
 * Both files reference the same macro so the length in the configuration
 * descriptor always matches the actual bytes returned to the host.
 * Override by defining CFG_TUD_HID_x_REPORT_DESC_DEFAULT before this header
 * is included (e.g. via a compiler flag or in usb_hid_callbacks.c). */
 #ifndef CFG_TUD_HID_1_REPORT_DESC_DEFAULT
  #define CFG_TUD_HID_1_REPORT_DESC_DEFAULT    TUD_HID_REPORT_DESC_MOUSE()
 #endif
 #ifndef CFG_TUD_HID_2_REPORT_DESC_DEFAULT
  #define CFG_TUD_HID_2_REPORT_DESC_DEFAULT    TUD_HID_REPORT_DESC_MOUSE()
 #endif
#endif

void usb_register_dfu_download_status_cb(dfu_download_status_cb_t download_status_cb);

void usb_register_dfu_manifest_status_cb(dfu_manifest_status_cb_t manifest_status_cb);

void usb_register_dfu_upload_status_cb(dfu_upload_status_cb_t dfu_upload_status_cb);

#endif
