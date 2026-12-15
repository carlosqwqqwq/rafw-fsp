/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#ifndef R_USB_DEVICE_W_H
#define R_USB_DEVICE_W_H

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/
#include "r_usb_device_api.h"
#include "r_usb_device_w_cfg.h"

/* Common macro for FSP header files. There is also a corresponding FSP_FOOTER macro at the end of this file. */
FSP_HEADER

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/

/* Number of endpoints in one directions (including EP0) */
#define EP_COUNT    5

/* Layout version of usbd_setup_log_t. Incremented only when the structure layout changes. */
#define USBD_SETUP_LOG_VERSION    (1U)

/**********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/

#if USBD_CFG_SETUP_LOG_ENABLE

/** bmRequestType field of a setup packet. */
typedef union u_usbd_setup_request_type
{
    uint8_t value;                     ///< Request characteristics
    __PACKED_STRUCT st_usbd_setup_request_type_bit
    {
        uint8_t recipient : 5;         ///< 0: device, 1: interface, 2: endpoint, 3: other
        uint8_t type      : 2;         ///< 0: standard, 1: class, 2: vendor
        uint8_t direction : 1;         ///< 0: host-to-device (OUT), 1: device-to-host (IN)
    } bit;                             ///< Request characteristics bit fields
} usbd_setup_request_type_t;

/** Setup packet stored in the setup log, with the fields named as in the USB specification. */
typedef __PACKED_STRUCT st_usbd_setup_log_entry
{
    usbd_setup_request_type_t bmRequestType; ///< Request characteristics
    uint8_t  bRequest;                       ///< Request code
    uint16_t wValue;                         ///< Request value
    uint16_t wIndex;                         ///< Request index
    uint16_t wLength;                        ///< Number of bytes in the data stage
} usbd_setup_log_entry_t;

/** Log of received setup packets, read by debug tools through the debug probe while the target runs. */
typedef struct st_usbd_setup_log
{
    uint32_t               version;                         ///< Layout version, USBD_SETUP_LOG_VERSION
    uint32_t               depth;                           ///< Number of entries, USBD_CFG_SETUP_LOG_DEPTH
    volatile uint32_t      count;                           ///< Total packets received, packet n is in entry[n % depth]
    usbd_setup_log_entry_t entry[USBD_CFG_SETUP_LOG_DEPTH]; ///< Most recent setup packets
} usbd_setup_log_t;
#endif

typedef struct st_usbd_instance_ctrl
{
    uint32_t           open;
    USB_Type         * p_reg;
    usbd_cfg_t const * p_cfg;
    void (* p_callback)(usbd_callback_args_t * p_args);
    usbd_callback_args_t * p_callback_memory;
    void const           * p_context;
} usbd_w_instance_ctrl_t;

/**********************************************************************************************************************
 * Exported global variables
 **********************************************************************************************************************/

#if USBD_CFG_SETUP_LOG_ENABLE
extern usbd_setup_log_t g_usbd_setup_log;
#endif

/***********************************************************************************************************************
 * Public APIs
 **********************************************************************************************************************/

fsp_err_t R_USBD_W_Open(usbd_ctrl_t * const p_api_ctrl, usbd_cfg_t const * const p_cfg);
fsp_err_t R_USBD_W_Close(usbd_ctrl_t * const p_api_ctrl);
fsp_err_t R_USBD_W_SetAddress(usbd_ctrl_t * const p_api_ctrl, uint8_t addr);
fsp_err_t R_USBD_W_Connect(usbd_ctrl_t * const p_api_ctrl);
fsp_err_t R_USBD_W_Disconnect(usbd_ctrl_t * const p_api_ctrl);
fsp_err_t R_USBD_W_EdptOpen(usbd_ctrl_t * const p_api_ctrl, usbd_desc_endpoint_t const * p_ep_desc);
fsp_err_t R_USBD_W_EdptClose(usbd_ctrl_t * const p_api_ctrl, uint8_t ep_addr);
fsp_err_t R_USBD_W_EdptStall(usbd_ctrl_t * const p_api_ctrl, uint8_t ep_addr);
fsp_err_t R_USBD_W_EdptClearStall(usbd_ctrl_t * const p_api_ctrl, uint8_t ep_addr);
fsp_err_t R_USBD_W_XferStart(usbd_ctrl_t * const p_api_ctrl, uint8_t ep_addr, uint8_t * buffer, uint16_t total_bytes);
fsp_err_t R_USBD_W_XferAbort(usbd_ctrl_t * const p_api_ctrl, uint8_t ep_addr);
fsp_err_t R_USBD_W_RemoteWakeup(usbd_ctrl_t * const p_api_ctrl);

extern usbd_api_t const g_usbd_on_usbd_w;

/* Common macro for FSP header files. There is also a corresponding FSP_HEADER macro at the top of this file. */
FSP_FOOTER

#endif                                 /* R_USB_DEVICE_W_H */
