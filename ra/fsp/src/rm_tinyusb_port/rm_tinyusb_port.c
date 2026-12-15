/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/***********************************************************************************************************************
 * Includes   <System Includes> , "Project Includes"
 **********************************************************************************************************************/

#include "device/dcd.h"
#include "rm_tinyusb_port.h"
#include "common/tusb_compiler.h"
#include "fsp_common_api.h"
#include "r_usb_device_api.h"
#include "tusb.h"
#include "device/usbd_pvt.h"

/**********************************************************************************************************************
 * Extern functions
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Private global variables and functions
 **********************************************************************************************************************/

static uint32_t open_edpts[TUP_DCD_ENDPOINT_MAX];
static uint8_t  ctr = 0;

static usbd_instance_t * p_usbd_instance;

/***********************************************************************************************************************
 * Exported global functions
 **********************************************************************************************************************/

/*******************************************************************************************************************//**
 *  USB instance get
 *
 * @param[in]  p_instance Pointer to TinyUSB instance control structure
 *
 **********************************************************************************************************************/
fsp_err_t rm_tinyusb_port_device_instance_set (usbd_instance_t * p_instance)
{
    if (p_instance == NULL)
    {
        return FSP_ERR_INVALID_POINTER;
    }

    if (p_usbd_instance == NULL)
    {
        p_usbd_instance = p_instance;

        return FSP_SUCCESS;
    }
    else
    {
        return FSP_ERR_IN_USE;
    }
}

/*******************************************************************************************************************//**
 *  USB speed get
 *
 * @retval The device speed according to TinyUSB enumeration
 **********************************************************************************************************************/
tusb_speed_t rm_tinyusb_port_get_speed (void)
{
    tusb_speed_t speed;
    switch (p_usbd_instance->p_cfg->usb_speed)
    {
        case USBD_SPEED_LS:
        {
            speed = TUSB_SPEED_LOW;
            break;
        }

        case USBD_SPEED_FS:
        {
            speed = TUSB_SPEED_FULL;
            break;
        }

        case USBD_SPEED_HS:
        {
            speed = TUSB_SPEED_HIGH;
            break;
        }

        case USBD_SPEED_INVALID:
        {
            speed = TUSB_SPEED_INVALID;
            break;
        }

        default:
            speed = TUSB_SPEED_AUTO;
    }

    return speed;
}

/*******************************************************************************************************************//**
 *  USB event handler
 *
 * @param[in]  p_args   Pointer to USB callback arguments
 *
 **********************************************************************************************************************/
void rm_tinyusb_port_event_handler (usbd_callback_args_t * p_args)
{
    switch (p_args->event.event_id)
    {
        case USBD_EVENT_ID_VBUS_RDY:
        {
            dcd_connect((uint8_t) p_args->module_number);
            break;
        }

        case USBD_EVENT_ID_VBUS_REMOVED:
        {
            dcd_edpt_close_all((uint8_t) p_args->module_number);
            dcd_disconnect((uint8_t) p_args->module_number);
            dcd_event_bus_signal((uint8_t) p_args->module_number, DCD_EVENT_UNPLUGGED, true);
            break;
        }

        case USBD_EVENT_ID_BUS_RESET:
        {
            tusb_speed_t speed = rm_tinyusb_port_get_speed();
            dcd_event_bus_reset((uint8_t) p_args->module_number, speed, true);
            break;
        }

        case USBD_EVENT_ID_SUSPEND:
        {
            dcd_event_bus_signal((uint8_t) p_args->module_number, DCD_EVENT_SUSPEND, true);
            break;
        }

        case USBD_EVENT_ID_XFER_COMPLETE:
        {
            xfer_result_t xfer_result = XFER_RESULT_SUCCESS;
            if (USBD_XFER_RESULT_FAILED == p_args->event.xfer_complete.result)
            {
                xfer_result = XFER_RESULT_FAILED;
            }
            else if (USBD_XFER_RESULT_STALLED == p_args->event.xfer_complete.result)
            {
                xfer_result = XFER_RESULT_STALLED;
            }

            dcd_event_xfer_complete((uint8_t) p_args->module_number,
                                    p_args->event.xfer_complete.ep_addr,
                                    p_args->event.xfer_complete.len,
                                    xfer_result,
                                    true);
            break;
        }

        case USBD_EVENT_ID_RESUME:
        {
            dcd_event_bus_signal((uint8_t) p_args->module_number, DCD_EVENT_RESUME, true);
            break;
        }

        case USBD_EVENT_ID_SETUP_RECEIVED:
        {
            dcd_event_setup_received((uint8_t) p_args->module_number, (uint8_t *) &p_args->event.setup_received, true);
            break;
        }

        case USBD_EVENT_ID_SOF:
        {
            dcd_event_sof((uint8_t) p_args->module_number, p_args->event.sof.frame_count, true);
            break;
        }

        case USBD_EVENT_ID_INVALID:
        {
            break;
        }
    }
}

/*------------------------------------------------------------
 * Implementation of board_get_unique_id called in board_api.h
 *------------------------------------------------------------*/

/* Fixed ID until R_BSP_UniqueIdGet() is supported, so the host sees the same serial number on every enumeration.
 * Kept by name (uid_bytes_1) for debug tools such as QE for USB, which read it through the debug probe. */
__USED static const uint8_t uid_bytes_1[sizeof(bsp_unique_id_t)] = "00TUSB_1";
size_t board_get_unique_id (uint8_t id[], size_t max_len) {
    max_len = tu_min32(max_len, sizeof(uid_bytes_1));
    memcpy(id, uid_bytes_1, max_len);

    return max_len;
}

/*-----------------------------------------------
 * Implementation of functions declared in dcd.h
 *-----------------------------------------------*/

void dcd_int_handler (uint8_t rhport)
{
    /* Required by the TinyUSB DCD interface (referenced by tusb_int_handler). The USB IRQ is
     * serviced by the USB device driver ISR registered in the vector table, so nothing to do here. */
    FSP_PARAMETER_NOT_USED(rhport);
}

bool dcd_init (uint8_t rhport, const tusb_rhport_init_t * rh_init)
{
    FSP_PARAMETER_NOT_USED(rh_init);
    FSP_PARAMETER_NOT_USED(rhport);
    if (FSP_SUCCESS != p_usbd_instance->p_api->open(p_usbd_instance->p_ctrl, p_usbd_instance->p_cfg))
    {
        return false;
    }

    return true;
}

bool dcd_edpt_xfer_fifo (uint8_t rhport, uint8_t ep_addr, tu_fifo_t * ff, uint16_t total_bytes, bool is_isr)
{
    FSP_PARAMETER_NOT_USED(rhport);
    FSP_PARAMETER_NOT_USED(is_isr);
    if (FSP_SUCCESS != p_usbd_instance->p_api->xferStart(p_usbd_instance->p_ctrl, ep_addr, (uint8_t *) ff, total_bytes))
    {
        return false;
    }

    return true;
}

bool dcd_edpt_open (uint8_t rhport, tusb_desc_endpoint_t const * desc_edpt)
{
    FSP_PARAMETER_NOT_USED(rhport);
    const usbd_desc_endpoint_t * usbd_edpt = (const usbd_desc_endpoint_t *) desc_edpt; // The two typedefs are identical
    if (FSP_SUCCESS != p_usbd_instance->p_api->edptOpen(p_usbd_instance->p_ctrl, usbd_edpt))
    {
        return false;
    }

    if (ctr < TUP_DCD_ENDPOINT_MAX)
    {
        open_edpts[ctr++] = usbd_edpt->bEndpointAddress;
    }

    return true;
}

void dcd_edpt_close (uint8_t rhport, uint8_t ep_addr)
{
    FSP_PARAMETER_NOT_USED(rhport);
    g_usbd_on_usbd_w.edptClose(p_usbd_instance->p_ctrl, ep_addr);
}

void dcd_edpt_close_all (uint8_t rhport)
{
    FSP_PARAMETER_NOT_USED(rhport);
    for (uint8_t i = 0; i < ctr; i++)
    {
        dcd_edpt_close((uint8_t) p_usbd_instance->p_cfg->module_number, (uint8_t) open_edpts[i]);
    }

    ctr = 0;
}

bool dcd_edpt_xfer (uint8_t rhport, uint8_t ep_addr, uint8_t * buffer, uint16_t total_bytes, bool is_isr)
{
    FSP_PARAMETER_NOT_USED(rhport);
    FSP_PARAMETER_NOT_USED(is_isr);
    if (FSP_SUCCESS != p_usbd_instance->p_api->xferStart(p_usbd_instance->p_ctrl, ep_addr, buffer, total_bytes))
    {
        return false;
    }

    return true;
}

void dcd_edpt_clear_stall (uint8_t rhport, uint8_t ep_addr)
{
    FSP_PARAMETER_NOT_USED(rhport);
    p_usbd_instance->p_api->edptClearStall(p_usbd_instance->p_ctrl, ep_addr);
}

void dcd_edpt_stall (uint8_t rhport, uint8_t ep_addr)
{
    FSP_PARAMETER_NOT_USED(rhport);
    p_usbd_instance->p_api->edptStall(p_usbd_instance->p_ctrl, ep_addr);
}

void dcd_int_enable (uint8_t rhport)
{
    FSP_PARAMETER_NOT_USED(rhport);
    NVIC_ClearPendingIRQ(p_usbd_instance->p_cfg->irq);
    NVIC_EnableIRQ(p_usbd_instance->p_cfg->irq);
}

void dcd_set_address (uint8_t rhport, uint8_t dev_addr)
{
    p_usbd_instance->p_api->setAddress(p_usbd_instance->p_ctrl, dev_addr);
    dcd_edpt_xfer(rhport, tu_edpt_addr(0, TUSB_DIR_IN), NULL, 0, false);
}

void dcd_remote_wakeup (uint8_t rhport)
{
    FSP_PARAMETER_NOT_USED(rhport);
    p_usbd_instance->p_api->remoteWakeup(p_usbd_instance->p_ctrl);
}

void dcd_sof_enable (uint8_t rhport, bool en)
{
    FSP_PARAMETER_NOT_USED(rhport);
    FSP_PARAMETER_NOT_USED(en);
}

void dcd_connect (uint8_t rhport)
{
    FSP_PARAMETER_NOT_USED(rhport);
    p_usbd_instance->p_api->connect(p_usbd_instance->p_ctrl);
}

void dcd_disconnect (uint8_t rhport)
{
    FSP_PARAMETER_NOT_USED(rhport);
    p_usbd_instance->p_api->disconnect(p_usbd_instance->p_ctrl);
}

void dcd_int_disable (uint8_t rhport)
{
    FSP_PARAMETER_NOT_USED(rhport);
    NVIC_DisableIRQ((IRQn_Type) (p_usbd_instance->p_cfg->irq + rhport));
}
