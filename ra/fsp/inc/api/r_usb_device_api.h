/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#ifndef R_USB_DEVICE_API_H
#define R_USB_DEVICE_API_H

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

/* Includes board and MCU related header files. */
#include "bsp_api.h"

/* Common macro for FSP header files. There is also a corresponding FSP_FOOTER macro at the end of this file. */
FSP_HEADER

/**********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/

/**********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/

/** USB setup packet */
typedef __PACKED_STRUCT st_usbd_setup
{
    uint16_t request_type;             ///< USB standard/class request type
    uint16_t request_value;            ///< Request value
    uint16_t request_index;            ///< Request index
    uint16_t request_length;           ///< Request length
} usbd_setup_t;

/** USB Endpoint Descriptor */
typedef __PACKED_STRUCT st_usbd_desc_endpoint
{
    uint8_t bLength;                   ///< Size of this descriptor in bytes
    uint8_t bDescriptorType;           ///< Descriptor type (ENDPOINT)
    uint8_t bEndpointAddress;          ///< Endpoint number and direction
    union
    {
        uint8_t bmAttributes;          ///< Endpoint attributes
        struct
        {
            uint8_t xfer  : 2;         ///< Transfer type
            uint8_t sync  : 2;         ///< Synchronization type
            uint8_t usage : 2;         ///< Usage type
            uint8_t       : 2;
        } Attributes;                  ///< Endpoint attributes bit fields
    };

    uint16_t wMaxPacketSize;           ///< Maximum packet size
    uint8_t  bInterval;                ///< Polling interval
} usbd_desc_endpoint_t;

/** USB speed */
typedef enum e_usbd_speed
{
    USBD_SPEED_LS = 0,                 ///< Low speed operation
    USBD_SPEED_FS,                     ///< Full speed operation
    USBD_SPEED_HS,                     ///< Hi speed operation
    USBD_SPEED_INVALID,                ///< Invalid speed
} usbd_speed_t;

/** USB event code */
typedef enum e_usbd_event_id
{
    USBD_EVENT_ID_INVALID = 0,         ///< Invalid event
    USBD_EVENT_ID_BUS_RESET,           ///< USB bus reset detected
    USBD_EVENT_ID_VBUS_RDY,            ///< VBUS detected
    USBD_EVENT_ID_VBUS_REMOVED,        ///< VBUS removed
    USBD_EVENT_ID_SOF,                 ///< Start of frame received
    USBD_EVENT_ID_SUSPEND,             ///< USB bus suspend detected
    USBD_EVENT_ID_RESUME,              ///< USB bus resume detected
    USBD_EVENT_ID_SETUP_RECEIVED,      ///< Setup packet received
    USBD_EVENT_ID_XFER_COMPLETE,       ///< Transfer complete
} usbd_event_id_t;

/** USB transfer result code */
typedef enum e_usbd_xfer_result
{
    USBD_XFER_RESULT_SUCCESS = 0,      ///< Transfer succeeded
    USBD_XFER_RESULT_FAILED,           ///< Transfer failed
    USBD_XFER_RESULT_STALLED,          ///< Endpoint stalled
    USBD_XFER_RESULT_TIMEOUT,          ///< Transfer timed out
    USBD_XFER_RESULT_INVALID           ///< Invalid result
} usbd_xfer_result_t;

/** USB bus reset event input argument */
typedef struct st_usbd_bus_reset_evt
{
    usbd_speed_t speed;                ///< USB speed after bus reset
} usbd_bus_reset_evt_t;

/** USB SOF detection event input argument */
typedef struct st_usbd_sof_evt
{
    uint32_t frame_count;              ///< Frame number
} usbd_sof_evt_t;

/** USB transfer complete event input argument */
typedef struct st_usbd_xfer_complete
{
    usbd_xfer_result_t result;         ///< Transfer result
    uint8_t            ep_addr;        ///< Endpoint address
    uint32_t           len;            ///< Number of bytes transferred
} usbd_xfer_complete_t;

/** USB event */
typedef struct st_usbd_event
{
    usbd_event_id_t event_id;                  ///< USB event code
    union
    {
        usbd_bus_reset_evt_t bus_reset;        ///< Bus reset event argument
        usbd_sof_evt_t       sof;              ///< SOF event argument
        usbd_setup_t         setup_received;   ///< Setup received event argument
        usbd_xfer_complete_t xfer_complete;    ///< Transfer complete event argument
    };
} usbd_event_t;

/** USB callback arguments */
typedef struct st_usbd_callback_args
{
    uint32_t     module_number;        ///< USB module number
    usbd_event_t event;                ///< USB event
    void const * p_context;            ///< Other Context
} usbd_callback_args_t;

/** USB configuration */
typedef struct st_usbd_cfg
{
    uint32_t     module_number;                         ///< USB module number
    usbd_speed_t usb_speed;                             ///< USB speed (USBD_SPEED_HS/USBD_SPEED_FS/USBD_SPEED_LS)
    IRQn_Type    irq;                                   ///< USBI dedicated interrupt number storage variable.
    IRQn_Type    vbus_irq;                              ///< VUSB dedicated interrupt number storage variable.
    IRQn_Type    irq_r;                                 ///< USBR dedicated interrupt number storage variable.
    IRQn_Type    irq_d0;                                ///< FS D0FIFO dedicated interrupt number storage variable.
    IRQn_Type    irq_d1;                                ///< FS D1FIFO dedicated interrupt number storage variable.
    IRQn_Type    hs_irq;                                ///< USBIR dedicated interrupt number storage variable.
    IRQn_Type    hsirq_d0;                              ///< HS D0FIFO dedicated interrupt number storage variable.
    IRQn_Type    hsirq_d1;                              ///< HS D1FIFO dedicated interrupt number storage variable.
    uint8_t      ipl;                                   ///< Variable to store the interrupt priority of USBI
    uint8_t      vbus_ipl;                              ///< Variable to store the interrupt priority of VUSB.
    uint8_t      ipl_r;                                 ///< Variable to store the interrupt priority of USBR.
    uint8_t      ipl_d0;                                ///< Variable to store the interrupt priority of FS D0FIFO.
    uint8_t      ipl_d1;                                ///< Variable to store the interrupt priority of FS D1FIFO.
    uint8_t      hsipl;                                 ///< Variable to store the interrupt priority of USBIR.
    uint8_t      hsipl_d0;                              ///< Variable to store the interrupt priority of HS D0FIFO.
    uint8_t      hsipl_d1;                              ///< Variable to store the interrupt priority of HS D1FIFO.
    void (* p_callback)(usbd_callback_args_t * p_args); ///< Application Callback
    void const * p_context;                             ///< Other Context
    void const * p_extend;                              ///< Pointer to extended configuration by instance of interface.
} usbd_cfg_t;

/** USB control block.  Allocate an instance specific control block to pass into the USB API calls.
 */
typedef void usbd_ctrl_t;

/** Shared Interface definition for USB Device */
typedef struct st_usb_api
{
    /**
     * @brief Start USB module, configure operate mode and control endpoint
     *
     * @param[in]  p_api_ctrl   Pointer to control structure.
     * @param[in]  p_cfg        Pointer to configuration structure.
     *
     * @retval FSP_SUCCESS on success
     */
    fsp_err_t (* open)(usbd_ctrl_t * const p_api_ctrl, usbd_cfg_t const * const p_cfg);

    /**
     * @brief Stop USB module and release resources
     *
     * @param[in]  p_ctrl       Pointer to control structure.
     *
     * @retval FSP_SUCCESS on success
     */
    fsp_err_t (* close)(usbd_ctrl_t * const p_ctrl);

    /**
     * @brief Set address, called in response to SET_ADDRESS request
     *
     * @param[in]  p_api_ctrl   Pointer to control structure.
     * @param[in]  addr         Device address assigned by the host.
     *
     * @retval FSP_SUCCESS on success
     */
    fsp_err_t (* setAddress)(usbd_ctrl_t * const p_api_ctrl, uint8_t addr);

    /**
     * @brief Connect USB D+/D- pin to the USB data bus
     *
     * @param[in]  p_api_ctrl   Pointer to control structure.
     *
     * @retval FSP_SUCCESS on success
     */
    fsp_err_t (* connect)(usbd_ctrl_t * const p_api_ctrl);

    /**
     * @brief Disconnect pin D+/D- to USB data bus
     *
     * @param[in]  p_api_ctrl   Pointer to control structure.
     *
     * @retval FSP_SUCCESS on success
     */
    fsp_err_t (* disconnect)(usbd_ctrl_t * const p_api_ctrl);

    /**
     * @brief Configure an endpoint to make it ready to transfer
     *
     * @param[in]  p_api_ctrl   Pointer to control structure.
     * @param[in]  p_ep_desc    Pointer to endpoint descriptor.
     *
     * @retval FSP_SUCCESS          on success
     * @retval FSP_ERR_USB_BUSY     if these is no available pipe can be used with this endpoint
     */
    fsp_err_t (* edptOpen)(usbd_ctrl_t * const p_api_ctrl, usbd_desc_endpoint_t const * p_ep_desc);

    /**
     * @brief Remove configuration for an endpoint
     *
     * @param[in]  p_api_ctrl   Pointer to control structure.
     * @param[in]  ep_addr      Endpoint address.
     *
     * @retval FSP_SUCCESS on success
     */
    fsp_err_t (* edptClose)(usbd_ctrl_t * const p_api_ctrl, uint8_t ep_addr);

    /**
     * @brief Set a endpoint to halt and send a stall packet
     *
     * @param[in]  p_api_ctrl   Pointer to control structure.
     * @param[in]  ep_addr      Endpoint address.
     *
     * @retval FSP_SUCCESS on success
     */
    fsp_err_t (* edptStall)(usbd_ctrl_t * const p_api_ctrl, uint8_t ep_addr);

    /**
     * @brief Reset halt state of an endpoint
     *
     * @param[in]  p_api_ctrl   Pointer to control structure.
     * @param[in]  ep_addr      Endpoint address.
     *
     * @retval FSP_SUCCESS on success
     */
    fsp_err_t (* edptClearStall)(usbd_ctrl_t * const p_api_ctrl, uint8_t ep_addr);

    /**
     * @brief Trigger an endpoint transfer
     *
     * @param[in]  p_api_ctrl   Pointer to control structure.
     * @param[in]  ep_addr      Endpoint address.
     * @param[in]  buffer       Pointer to area that stores transfer data.
     * @param[in]  total_bytes  Transfer request size.
     *
     * @retval FSP_SUCCESS              on success
     * @retval FSP_ERR_USB_NOT_OPEN     if input endpoint has not opened yet
     */
    fsp_err_t (* xferStart)(usbd_ctrl_t * const p_api_ctrl, uint8_t ep_addr, uint8_t * buffer, uint16_t total_bytes);

    /**
     * @brief Abort on-going transfer
     *
     * @param[in]  p_api_ctrl   Pointer to control structure.
     * @param[in]  ep_addr      Endpoint address.
     *
     * @retval FSP_SUCCESS on success
     */
    fsp_err_t (* xferAbort)(usbd_ctrl_t * const p_api_ctrl, uint8_t ep_addr);

    /**
     * @brief Wake up host
     *
     * @param[in]  p_api_ctrl   Pointer to control structure.
     *
     * @retval FSP_SUCCESS on success
     */
    fsp_err_t (* remoteWakeup)(usbd_ctrl_t * const p_api_ctrl);
} usbd_api_t;

/** This structure encompasses everything that is needed to use an instance of this interface. */
typedef struct st_usbd_instance
{
    usbd_ctrl_t      * p_ctrl;         ///< Pointer to the control structure for this instance
    usbd_cfg_t const * p_cfg;          ///< Pointer to the configuration structure for this instance
    usbd_api_t const * p_api;          ///< Pointer to the API structure for this instance
} usbd_instance_t;

/* Common macro for FSP header files. There is also a corresponding FSP_HEADER macro at the top of this file. */
FSP_FOOTER

#endif /* R_USB_DEVICE_API_H */
