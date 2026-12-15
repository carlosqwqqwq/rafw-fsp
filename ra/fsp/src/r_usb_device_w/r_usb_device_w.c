/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/
#include "bsp_api.h"
#include "r_usb_device_w.h"
#include "r_usb_device_w_define.h"

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/
#define USBD_OPEN                (0x55534244) /* USBD in ASCII */

#define USB_EP_DIR_Msk           (0x80UL)
#define USB_EP_IN_DIR            (0x80UL)
#define USB_EP_OUT_DIR           (0UL)

#define USB_EP_IDX_Msk           (0x7FUL)
#define USB_EP_CONTROL_IN        (0x80UL)
#define USB_EP_CONTROL_OUT       (0UL)
#define USB_SETUP_PACKET_SIZE    (0x8UL)
#define EP0_FIFO_SIZE            64
#define EP_FIFO_SIZE             64

#define USB_GET_EP_DIR(ep_addr)      (ep_addr & USB_EP_DIR_Msk)
#define USB_GET_EP_IDX(ep_addr)      (ep_addr & USB_EP_IDX_Msk)
#define USB_GET_EP_ADDR(idx, dir)    ((idx & USB_EP_IDX_Msk) | (dir & USB_EP_DIR_Msk))

#define USB_HIGHSPEED_MPS_Msk           (0x7ffUL)
#define USB_FULLSPEED_MPS_Msk           (0x1ffUL)

#define USB_REQUEST_TYPE_SET_ADDRESS    (0x0500)

/*
 * Each mask combines the TX_DONE and TX_URUN event bits for one transmit FIFO.
 * Reading the corresponding TXSn register identifies and clears the event.
 */
#define USB_TXEV_FIFO1_EVENT_MASK       (0x11UL)
#define USB_TXEV_FIFO2_EVENT_MASK       (0x22UL)
#define USB_TXEV_FIFO3_EVENT_MASK       (0x44UL)
#define USB_TXEV_FIFO4_EVENT_MASK       (0x88UL)

/*
 * Register fields and bit mask are very long. Filed masks repeat register names.
 * Also, using dot notation or indirection when reading is dangerous since most USB
 * register fields are read to clear.
 * This convenience macro is a way to reduce complexity of register modification lines.
 */
#define GET_BIT(val, field)    (val & field ## _Msk) >> field ## _Pos
#define EVENT_QUEUE_SIZE                16U
#define USB_HSGND_OK_TIMEOUT_US         (10000U)
#define USB_DISCONNECT_TIME_MS          (10U)

#if USBD_CFG_SETUP_LOG_ENABLE
 #if (0U == USBD_CFG_SETUP_LOG_DEPTH) || (0U != (USBD_CFG_SETUP_LOG_DEPTH & (USBD_CFG_SETUP_LOG_DEPTH - 1U)))
  #error "USBD_CFG_SETUP_LOG_DEPTH must be a power of 2"
 #endif
 #define USB_SETUP_LOG_INDEX_MASK    (USBD_CFG_SETUP_LOG_DEPTH - 1U)
#endif

/***********************************************************************************************************************
 * Private constants
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/
typedef enum e_usb_device_w_xfer_type
{
    USB_XFER_TYPE_CONTROL = 0x0,
    USB_XFER_TYPE_ISO     = 0x1,
    USB_XFER_TYPE_BULK    = 0x2,
    USB_XFER_TYPE_INT     = 0x3,
} usb_device_w_xfer_type_t;

/* State transition events */
typedef enum e_usb_device_w_state_transition_events
{
    USB_STATE_TRANSITION_RESUME_DET      = 0x1,
    USB_STATE_TRANSITION_SET_RESET_START = 0x2,
    USB_STATE_TRANSITION_SET_RESET_STOP  = 0x3,
    USB_STATE_TRANSITION_SET_OPER        = 0x4,
    USB_STATE_TRANSITION_SET_SUSPEND     = 0x5,
    USB_STATE_TRANSITION_RESUME_COMPL    = 0x6,
    USB_STATE_TRANSITION_CLEAR_SUSPEND   = 0x7,
    USB_STATE_TRANSITION_SEND_SOF        = 0x8,
} usb_device_w_state_transition_events_t;

typedef struct
{
    union
    {
        __IOM uint32_t epc_in;
        __IOM uint32_t USB_EPC0_REG;   /*!< (@ 0x00000080) Endpoint Control 0 Register  */
        __IOM uint32_t USB_EPC1_REG;   /*!< (@ 0x000000A0) Endpoint Control Register 1  */
        __IOM uint32_t USB_EPC3_REG;   /*!< (@ 0x000000C0) Endpoint Control Register 3  */
        __IOM uint32_t USB_EPC5_REG;   /*!< (@ 0x000000E0) Endpoint Control Register 5  */
        __IOM uint32_t USB_EPC7_REG;   /*!< (@ 0x000000E0) Endpoint Control Register 7  */
    };
    union
    {
        __IOM uint32_t txd;
        __IOM uint32_t USB_TXD0_REG;   /*!< (@ 0x00000084) Transmit Data 0 Register     */
        __IOM uint32_t USB_TXD1_REG;   /*!< (@ 0x000000A4) Transmit Data Register 1     */
        __IOM uint32_t USB_TXD2_REG;   /*!< (@ 0x000000C4) Transmit Data Register 2     */
        __IOM uint32_t USB_TXD3_REG;   /*!< (@ 0x000000E4) Transmit Data Register 3     */
        __IOM uint32_t USB_TXD4_REG;   /*!< (@ 0x000000E4) Transmit Data Register 4     */
    };
    union
    {
        __IOM uint32_t txs;
        __IOM uint32_t USB_TXS0_REG;   /*!< (@ 0x00000088) Transmit Status 0 Register   */
        __IOM uint32_t USB_TXS1_REG;   /*!< (@ 0x000000A8) Transmit Status Register 1   */
        __IOM uint32_t USB_TXS2_REG;   /*!< (@ 0x000000C8) Transmit Status Register 2   */
        __IOM uint32_t USB_TXS3_REG;   /*!< (@ 0x000000E8) Transmit Status Register 3   */
        __IOM uint32_t USB_TXS4_REG;   /*!< (@ 0x000000E8) Transmit Status Register 4   */
    };
    union
    {
        __IOM uint32_t txc;
        __IOM uint32_t USB_TXC0_REG;   /*!< (@ 0x0000008C) Transmit command 0 Register  */
        __IOM uint32_t USB_TXC1_REG;   /*!< (@ 0x000000AC) Transmit Command Register 1  */
        __IOM uint32_t USB_TXC2_REG;   /*!< (@ 0x000000CC) Transmit Command Register 2  */
        __IOM uint32_t USB_TXC3_REG;   /*!< (@ 0x000000EC) Transmit Command Register 3  */
        __IOM uint32_t USB_TXC4_REG;   /*!< (@ 0x000000EC) Transmit Command Register 4  */
    };
    union
    {
        __IOM uint32_t epc_out;
        __IOM uint32_t USB_EP0_NAK_REG; /*!< (@ 0x00000090) EP0 INNAK and OUTNAK Register */
        __IOM uint32_t USB_EPC2_REG;    /*!< (@ 0x000000B0) Endpoint Control Register 2   */
        __IOM uint32_t USB_EPC4_REG;    /*!< (@ 0x000000D0) Endpoint Control Register 4   */
        __IOM uint32_t USB_EPC6_REG;    /*!< (@ 0x000000F0) Endpoint Control Register 6   */
        __IOM uint32_t USB_EPC8_REG;    /*!< (@ 0x000000F0) Endpoint Control Register 8   */
    };
    union
    {
        __IOM uint32_t rxd;
        __IOM uint32_t USB_RXD0_REG;   /*!< (@ 0x00000094) Receive Data 0 Register       */
        __IOM uint32_t USB_RXD1_REG;   /*!< (@ 0x000000B4) Receive Data Register,1       */
        __IOM uint32_t USB_RXD2_REG;   /*!< (@ 0x000000D4) Receive Data Register 2       */
        __IOM uint32_t USB_RXD3_REG;   /*!< (@ 0x000000F4) Receive Data Register 3       */
        __IOM uint32_t USB_RXD4_REG;   /*!< (@ 0x000000F4) Receive Data Register 4       */
    };
    union
    {
        __IOM uint32_t rxs;
        __IOM uint32_t USB_RXS0_REG;   /*!< (@ 0x00000098) Receive Status 0 Register     */
        __IOM uint32_t USB_RXS1_REG;   /*!< (@ 0x000000B8) Receive Status Register 1     */
        __IOM uint32_t USB_RXS2_REG;   /*!< (@ 0x000000D8) Receive Status Register 2     */
        __IOM uint32_t USB_RXS3_REG;   /*!< (@ 0x000000F8) Receive Status Register 3     */
        __IOM uint32_t USB_RXS4_REG;   /*!< (@ 0x000000F8) Receive Status Register 4     */
    };
    union
    {
        __IOM uint32_t rxc;
        __IOM uint32_t USB_RXC0_REG;   /*!< (@ 0x0000009C) Receive Command 0 Register    */
        __IOM uint32_t USB_RXC1_REG;   /*!< (@ 0x000000BC) Receive Command Register 1    */
        __IOM uint32_t USB_RXC2_REG;   /*!< (@ 0x000000DC) Receive Command Register 2    */
        __IOM uint32_t USB_RXC3_REG;   /*!< (@ 0x000000FC) Receive Command Register 3    */
        __IOM uint32_t USB_RXC4_REG;   /*!< (@ 0x000000FC) Receive Command Register 4    */
    };
} usb_device_w_epx_regs_t;

typedef struct
{
    uint8_t * buffer;

    /* Total length of current transfer */
    uint16_t total_len;

    /* Bytes transferred so far */
    uint16_t transferred;
    uint16_t max_packet_size;

    /*
     * Packet size sent or received so far. It is used to modify transferred field
     * after ACK is received or when filling ISO endpoint with size larger then
     * FIFO size.
     */
    uint16_t last_packet_size;
    uint8_t  ep_addr;

    /* DATA0/1 toggle bit 1 DATA1 is expected or transmitted */
    uint8_t data1 : 1;

    /* Endpoint is stalled */
    uint8_t stall : 1;

    /* ISO endpoint */
    uint8_t iso : 1;
} usb_device_w_xfer_ctl_t;

typedef struct usb_xfer_cfg
{
    uint8_t                 nfsr;
    usb_device_w_xfer_ctl_t xfer_ctl[EP_COUNT][2];
} usb_device_w_xfer_cfg_t;

/* Node functional states */
typedef enum e_usb_device_w_functional_states
{
    USB_DEVICE_W_FUNCTIONAL_STATE_NFSR_NODE_RESET       = 0x0,
    USB_DEVICE_W_FUNCTIONAL_STATE_NFSR_NODE_RESUME      = 0x1,
    USB_DEVICE_W_FUNCTIONAL_STATE_NFSR_NODE_OPERATIONAL = 0x2,
    USB_DEVICE_W_FUNCTIONAL_STATE_NFSR_NODE_SUSPEND     = 0x3,
    USB_DEVICE_W_FUNCTIONAL_STATE_NFSR_NODE_IDLE        = 0x6, /* IDLE is not an NFSR state and only serves as an initial state */
} usb_device_w_functional_state_t;

typedef struct
{
    volatile uint32_t events[EVENT_QUEUE_SIZE];
    volatile uint8_t  head;
    volatile uint8_t  tail;
} usb_device_w_event_queue_t;

/***********************************************************************************************************************
 * Private function prototypes
 **********************************************************************************************************************/
static void r_usb_device_w_call_callback(usbd_w_instance_ctrl_t * const p_ctrl, usbd_event_t * event);

static void r_usb_device_w_state_idle(usbd_w_instance_ctrl_t               * p_ctrl,
                                      usb_device_w_state_transition_events_t transition_event);

static void r_usb_device_w_state_reset(usbd_w_instance_ctrl_t               * p_ctrl,
                                       usb_device_w_state_transition_events_t transition_event);

static void r_usb_device_w_state_operational(usbd_w_instance_ctrl_t               * p_ctrl,
                                             usb_device_w_state_transition_events_t transition_event);

static void r_usb_device_w_state_suspend(usbd_w_instance_ctrl_t               * p_ctrl,
                                         usb_device_w_state_transition_events_t transition_event);

static void r_usb_device_w_state_resume(usbd_w_instance_ctrl_t               * p_ctrl,
                                        usb_device_w_state_transition_events_t transition_event);

static void r_usb_device_w_handle_ep0_rx(usbd_w_instance_ctrl_t * const p_ctrl);

static void r_usb_device_w_handle_ep0_tx(usbd_w_instance_ctrl_t * p_ctrl);

static void r_usb_device_w_handle_epx_rx_ev(usbd_w_instance_ctrl_t * p_ctrl, uint8_t ep);

static void r_usb_device_w_handle_rx_ev(usbd_w_instance_ctrl_t * p_ctrl);

static void r_usb_device_w_handle_epx_tx_ev(usbd_w_instance_ctrl_t * p_ctrl, usb_device_w_xfer_ctl_t * xfer);

static void r_usb_device_w_handle_tx_ev(usbd_w_instance_ctrl_t * p_ctrl);

static void r_usb_device_w_handle_bus_reset(usbd_w_instance_ctrl_t * p_ctrl);

static void r_usb_device_w_handle_alt_ev(usbd_w_instance_ctrl_t * p_ctrl);

static void r_usb_device_w_handle_epx_tx_warn_ev(usbd_w_instance_ctrl_t * p_ctrl, uint8_t ep);

static void r_usb_device_w_handle_fifo_warning(usbd_w_instance_ctrl_t * p_ctrl);

static void r_usb_device_w_handle_ep0_nak(usbd_w_instance_ctrl_t * p_ctrl);

static void r_usb_device_w_event_queue_init(usb_device_w_event_queue_t * q);

static bool r_usb_device_w_event_queue_push(usb_device_w_event_queue_t * q, uint32_t event);

static bool r_usb_device_w_event_queue_pop(usb_device_w_event_queue_t * q, uint32_t * event);

static void r_usb_device_w_set_nfsr(usbd_w_instance_ctrl_t * p_ctrl, uint8_t val);

static void r_usb_device_w_fill_tx_fifo(usbd_w_instance_ctrl_t * p_ctrl, usb_device_w_xfer_ctl_t * xfer);

static void r_usb_device_w_start_rx_packet(usbd_w_instance_ctrl_t * p_ctrl, usb_device_w_xfer_ctl_t * xfer);

static void r_usb_device_w_start_tx_packet(usbd_w_instance_ctrl_t * p_ctrl, usb_device_w_xfer_ctl_t * xfer);

static uint16_t r_usb_device_w_read_rx_fifo(usb_device_w_xfer_ctl_t * xfer, uint16_t bytes_in_fifo);

static void r_usb_device_w_event_bus_signal(usbd_w_instance_ctrl_t * p_ctrl, usbd_event_id_t id);

static void r_usb_device_w_event_bus_reset(usbd_w_instance_ctrl_t * p_ctrl);

static void r_usb_device_w_event_xfer_complete(usbd_w_instance_ctrl_t  * p_ctrl,
                                               usb_device_w_xfer_ctl_t * xfer,
                                               usbd_xfer_result_t        result);

#if USBD_CFG_NOTIFY_SOF
static void r_usb_device_w_event_sof(usbd_w_instance_ctrl_t * p_ctrl, uint32_t frame_count);

#endif

static inline void r_usb_device_w_interrupt_configure(usbd_w_instance_ctrl_t * p_ctrl, usbd_cfg_t const * p_cfg);

static inline void r_usb_device_w_module_start(usbd_w_instance_ctrl_t * p_ctrl);

static inline void r_usb_device_w_module_stop(usbd_w_instance_ctrl_t * p_ctrl);

void r_usb_device_w_vusb_isr(void);

/***********************************************************************************************************************
 * Private global variables
 **********************************************************************************************************************/

void(*const state_node[]) (usbd_w_instance_ctrl_t * p_ctrl, usb_device_w_state_transition_events_t event) =
{
    [USB_DEVICE_W_FUNCTIONAL_STATE_NFSR_NODE_RESET]       = r_usb_device_w_state_reset,
    [USB_DEVICE_W_FUNCTIONAL_STATE_NFSR_NODE_RESUME]      = r_usb_device_w_state_resume,
    [USB_DEVICE_W_FUNCTIONAL_STATE_NFSR_NODE_OPERATIONAL] = r_usb_device_w_state_operational,
    [USB_DEVICE_W_FUNCTIONAL_STATE_NFSR_NODE_SUSPEND]     = r_usb_device_w_state_suspend,
    [USB_DEVICE_W_FUNCTIONAL_STATE_NFSR_NODE_IDLE]        = r_usb_device_w_state_idle,
};

static usb_device_w_xfer_cfg_t    g_xfer_cfg;
static usb_device_w_event_queue_t usb_alt_event_queue;
static bool wakeup_enabled         = false;
static bool ep0_status_out_pending = false;
static usb_device_w_epx_regs_t * const ep_regs[EP_COUNT] =
{
    (usb_device_w_epx_regs_t *) &USB->USB_EPC0_REG,
    (usb_device_w_epx_regs_t *) &USB->USB_EPC1_REG,
    (usb_device_w_epx_regs_t *) &USB->USB_EPC3_REG,
    (usb_device_w_epx_regs_t *) &USB->USB_EPC5_REG,
    (usb_device_w_epx_regs_t *) &USB->USB_EPC7_REG,
};

static usbd_desc_endpoint_t const ep0_out_desc =
{
    .bLength          = sizeof(usbd_desc_endpoint_t),
    .bDescriptorType  = 5,
    .bEndpointAddress = USB_EP_CONTROL_OUT,
    .wMaxPacketSize   = 64,
    .bInterval        = 0,
};
static usbd_desc_endpoint_t const ep0_in_desc =
{
    .bLength          = sizeof(usbd_desc_endpoint_t),
    .bDescriptorType  = 5,
    .bEndpointAddress = USB_EP_CONTROL_IN,
    .wMaxPacketSize   = 64,
    .bInterval        = 0,
};

static usb_device_w_functional_state_t current_state;

/***********************************************************************************************************************
 * Global variables
 **********************************************************************************************************************/

#if USBD_CFG_SETUP_LOG_ENABLE

/* Setup packet log, read by debug tools through the debug probe. */
usbd_setup_log_t g_usbd_setup_log =
{
    .version = USBD_SETUP_LOG_VERSION,
    .depth   = USBD_CFG_SETUP_LOG_DEPTH,
    .count   = 0U,
};
#endif

/* Implementation of USB interface. */
const usbd_api_t g_usbd_on_usbd_w =
{
    .open           = R_USBD_W_Open,
    .close          = R_USBD_W_Close,
    .setAddress     = R_USBD_W_SetAddress,
    .connect        = R_USBD_W_Connect,
    .disconnect     = R_USBD_W_Disconnect,
    .edptOpen       = R_USBD_W_EdptOpen,
    .edptClose      = R_USBD_W_EdptClose,
    .edptStall      = R_USBD_W_EdptStall,
    .edptClearStall = R_USBD_W_EdptClearStall,
    .xferStart      = R_USBD_W_XferStart,
    .xferAbort      = R_USBD_W_XferAbort,
    .remoteWakeup   = R_USBD_W_RemoteWakeup,
};

#define XFER_CTL_BASE(_ep_num, _dir)    & g_xfer_cfg.xfer_ctl[_ep_num][_dir >> 7]
#define EP_XFER(_ep)                    & g_xfer_cfg.xfer_ctl[_ep & 0xF][(_ep & USB_EP_IN_DIR) >> 7]
#define EP_REGS(_ep_num)                ep_regs[_ep_num]

/***********************************************************************************************************************
 * Public Functions
 **********************************************************************************************************************/

/**
 * @brief Start USB module, configure correct operate mode and default pipe0
 *
 * @param p_api_ctrl
 * @param p_cfg
 *
 * @retval FSP_SUCCESS on success
 */
fsp_err_t R_USBD_W_Open (usbd_ctrl_t * const p_api_ctrl, usbd_cfg_t const * const p_cfg)
{
    usbd_w_instance_ctrl_t * p_ctrl = (usbd_w_instance_ctrl_t *) p_api_ctrl;

#if USBD_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(p_ctrl);
    FSP_ASSERT(p_cfg);
    FSP_ERROR_RETURN(0 == p_ctrl->open, FSP_ERR_ALREADY_OPEN);

    /* Make sure this channel exists. */
    FSP_ERROR_RETURN(USB_NUM_USBIP > p_cfg->module_number, FSP_ERR_IP_CHANNEL_NOT_PRESENT);

    /* USBFS module only support FS operation */
    FSP_ERROR_RETURN((USBD_SPEED_FS == p_cfg->usb_speed), FSP_ERR_INVALID_ARGUMENT);
#endif

    p_ctrl->p_reg = USB;

    p_ctrl->p_cfg             = p_cfg;
    p_ctrl->p_context         = p_cfg->p_context;
    p_ctrl->p_callback_memory = NULL;

#if BSP_TZ_SECURE_BUILD

    /* The public API has no callback registration function. In a secure build,
     * callback configuration is therefore restricted to secure function pointers. */
    if (NULL != p_cfg->p_callback)
    {
        bool callback_is_secure =
            (NULL == cmse_check_address_range((void *) p_cfg->p_callback, sizeof(void *), CMSE_AU_NONSECURE));
        FSP_ERROR_RETURN(callback_is_secure, FSP_ERR_NO_CALLBACK_MEMORY);
    }
#endif

    p_ctrl->p_callback = p_cfg->p_callback;

    /* clear xfer config */
    memset(&g_xfer_cfg, 0, sizeof(g_xfer_cfg));
    r_usb_device_w_event_queue_init(&usb_alt_event_queue);
    ep0_status_out_pending = false;
    current_state          = USB_DEVICE_W_FUNCTIONAL_STATE_NFSR_NODE_IDLE;

    p_ctrl->open = USBD_OPEN;

    /* enable interrupt */
    r_usb_device_w_interrupt_configure(p_ctrl, p_cfg);

    /* module start */
    r_usb_device_w_module_start(p_ctrl);

    return FSP_SUCCESS;
}

/**
 * @brief Shutdown USB device
 *
 * @param p_api_ctrl
 *
 * @retval FSP_SUCCESS on success
 */
fsp_err_t R_USBD_W_Close (usbd_ctrl_t * const p_api_ctrl)
{
    usbd_w_instance_ctrl_t * p_ctrl = (usbd_w_instance_ctrl_t *) p_api_ctrl;

#if USBD_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(p_ctrl);
    FSP_ERROR_RETURN(0 != p_ctrl->open, FSP_ERR_NOT_OPEN);
#endif

    /* disable interrupt */
    R_BSP_IrqDisable(p_ctrl->p_cfg->irq);

    /* module stop */
    r_usb_device_w_module_stop(p_ctrl);

    p_ctrl->open = 0;

    return FSP_SUCCESS;
}

/**
 * @brief Connect USB D+/D- pin to the USB data bus
 *
 * @param p_api_ctrl
 *
 * @retval FSP_SUCCESS on success
 */
fsp_err_t R_USBD_W_Connect (usbd_ctrl_t * const p_api_ctrl)
{
    usbd_w_instance_ctrl_t * p_ctrl = (usbd_w_instance_ctrl_t *) p_api_ctrl;
#if USBD_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(p_ctrl);
    FSP_ERROR_RETURN(0 != p_ctrl->open, FSP_ERR_NOT_OPEN);
#endif

    p_ctrl->p_reg->USB_MCTRL_REG = USB_USB_MCTRL_REG_USBEN_Msk;
    p_ctrl->p_reg->USB_NFSR_REG  = 0;
    p_ctrl->p_reg->USB_FAR_REG   = 0x80;
    p_ctrl->p_reg->USB_TXMSK_REG = 0;
    p_ctrl->p_reg->USB_RXMSK_REG = 0;

    p_ctrl->p_reg->USB_MAMSK_REG = USB_USB_MAMSK_REG_USB_M_INTR_Msk |
                                   USB_USB_MAMSK_REG_USB_M_ALT_Msk |
                                   USB_USB_MAMSK_REG_USB_M_WARN_Msk |
                                   USB_USB_MAMSK_REG_USB_M_FRAME_Msk;

    /* Enable RESET detection only. SD3 (suspend/no-SOF) is NOT enabled here because
     * the host has not started sending SOF frames yet and the SD3 condition is
     * persistent — enabling it now causes an ISR storm (ALT fires continuously until
     * cleared, immediately re-asserts, repeat). SD3 is enabled by the RESET_STOP
     * handler once the host confirms the bus reset has ended (SOF frames started). */
    p_ctrl->p_reg->USB_ALTMSK_REG |= USB_USB_ALTMSK_REG_USB_M_RESET_Msk;

    p_ctrl->p_reg->USB_MCTRL_REG = USB_USB_MCTRL_REG_USBEN_Msk | USB_USB_MCTRL_REG_USB_NAT_Msk;

    /* Setup Endpoint 0 */
    usb_device_w_xfer_ctl_t * p_xfer_0_out = EP_XFER(ep0_out_desc.bEndpointAddress);
    usb_device_w_xfer_ctl_t * p_xfer_0_in  = EP_XFER(ep0_in_desc.bEndpointAddress);
    p_xfer_0_out->max_packet_size = ep0_out_desc.wMaxPacketSize;
    p_xfer_0_out->ep_addr         = ep0_out_desc.bEndpointAddress;
    p_xfer_0_out->data1           = 0;
    p_xfer_0_out->iso             = 0;
    p_xfer_0_in->max_packet_size  = ep0_in_desc.wMaxPacketSize;
    p_xfer_0_in->ep_addr          = ep0_in_desc.bEndpointAddress;
    p_xfer_0_in->data1            = 0;
    p_xfer_0_in->iso              = 0;

    return FSP_SUCCESS;
}

/**
 * @brief Disconnect pin D+/D- to USB data bus
 *
 * @param p_api_ctrl
 *
 * @retval FSP_SUCCESS on success
 */
fsp_err_t R_USBD_W_Disconnect (usbd_ctrl_t * const p_api_ctrl)
{
    usbd_w_instance_ctrl_t * p_ctrl = (usbd_w_instance_ctrl_t *) p_api_ctrl;
#if USBD_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(p_ctrl);
    FSP_ERROR_RETURN(0 != p_ctrl->open, FSP_ERR_NOT_OPEN);
#endif

    /*
     * It's imperative that USB_NAT bit-field is updated with the
     * USBEN bit-field being set. As such, zeroing the control
     * register at once will result in leaving the USB transceivers
     * in a floating state. Such an action, will induce incorrect
     * behavior for subsequent charger detection operations and given
     * that the device does not enter the sleep state (thus powering off
     * PD_SYS and resetting the controller along with its transceivers).
     */
    p_ctrl->p_reg->USB_MCTRL_REG_b.USB_NAT = 0;
    p_ctrl->p_reg->USB_MCTRL_REG           = 0;

    return FSP_SUCCESS;
}

/**
 *
 * @param p_api_ctrl
 * @param addr
 * @retval FSP_SUCCESS on success
 */
fsp_err_t R_USBD_W_SetAddress (usbd_ctrl_t * const p_api_ctrl, uint8_t addr)
{
    usbd_w_instance_ctrl_t * p_ctrl = (usbd_w_instance_ctrl_t *) p_api_ctrl;
#if USBD_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(p_ctrl);
    FSP_ERROR_RETURN(0 != p_ctrl->open, FSP_ERR_NOT_OPEN);
    FSP_ERROR_RETURN(addr <= 127, FSP_ERR_INVALID_ARGUMENT);
#endif
    p_ctrl->p_reg->USB_EPC0_REG = USB_USB_EPC0_REG_USB_DEF_Msk;
    p_ctrl->p_reg->USB_FAR_REG  = (addr & USB_USB_FAR_REG_USB_AD_Msk) | USB_USB_FAR_REG_USB_AD_EN_Msk;

    return FSP_SUCCESS;
}

/**
 * @brief Configure an endpoint to make it ready to transfer
 *
 * @param p_api_ctrl
 * @param p_ep_desc
 *
 * @retval FSP_SUCCESS          on success
 * @retval FSP_ERR_USB_BUSY     if these is no available pipe can be used with this endpoint
 */
fsp_err_t R_USBD_W_EdptOpen (usbd_ctrl_t * const p_api_ctrl, usbd_desc_endpoint_t const * p_ep_desc)
{
    usbd_w_instance_ctrl_t * const p_ctrl = (usbd_w_instance_ctrl_t *) p_api_ctrl;

#if USBD_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(p_ctrl);
    FSP_ASSERT(p_ep_desc);
    FSP_ERROR_RETURN(0 != p_ctrl->open, FSP_ERR_NOT_OPEN);
#endif

    const uint8_t             ep_addr = p_ep_desc->bEndpointAddress;
    const uint8_t             ep_num  = USB_GET_EP_IDX(ep_addr);
    const uint8_t             dir     = USB_GET_EP_DIR(ep_addr);
    const uint8_t             xfer    = p_ep_desc->Attributes.xfer;
    usb_device_w_epx_regs_t * regs    = EP_REGS(ep_num);
    usb_device_w_xfer_ctl_t * p_xfer  = EP_XFER(ep_addr);
    uint8_t iso_mask = 0;

    /* setup endpoint */
    R_BSP_IrqDisable(p_ctrl->p_cfg->irq);

    p_xfer->max_packet_size = p_ep_desc->wMaxPacketSize;
    p_xfer->ep_addr         = ep_addr;
    p_xfer->data1           = 0;
    p_xfer->iso             = 0;
    if (ep_num == 0)
    {
        p_ctrl->p_reg->USB_MAMSK_REG |= USB_USB_MAMSK_REG_USB_M_EP0_RX_Msk |
                                        USB_USB_MAMSK_REG_USB_M_EP0_TX_Msk;
    }
    else
    {
        if (xfer == USB_XFER_TYPE_ISO)
        {
            iso_mask    = USB_USB_EPC1_REG_USB_ISO_Msk;
            p_xfer->iso = 1;
        }

        if (dir == USB_EP_OUT_DIR)
        {
            regs->epc_out                              = ep_num | USB_USB_EPC1_REG_USB_EP_EN_Msk | iso_mask;
            p_ctrl->p_reg->USB_RXMSK_REG              |= (uint32_t) (0x11 << (ep_num - 1));
            p_ctrl->p_reg->USB_MAMSK_REG_b.USB_M_RX_EV = 1;
        }
        else
        {
            regs->epc_in                               = ep_num | USB_USB_EPC1_REG_USB_EP_EN_Msk | iso_mask;
            p_ctrl->p_reg->USB_TXMSK_REG              |= (uint32_t) (0x11 << (ep_num - 1));
            p_ctrl->p_reg->USB_MAMSK_REG_b.USB_M_TX_EV = 1;
        }
    }

    R_BSP_IrqEnable(p_ctrl->p_cfg->irq);

    return FSP_SUCCESS;
}

/**
 * @brief Remove configuration for an endpoint
 *
 * @param p_api_ctrl
 * @param ep_addr
 *
 * @retval FSP_SUCCESS on success
 */
fsp_err_t R_USBD_W_EdptClose (usbd_ctrl_t * const p_api_ctrl, uint8_t ep_addr)
{
    usbd_w_instance_ctrl_t * p_ctrl = (usbd_w_instance_ctrl_t *) p_api_ctrl;
#if USBD_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(p_ctrl);
    FSP_ERROR_RETURN(0 != p_ctrl->open, FSP_ERR_NOT_OPEN);
#endif

    const uint8_t             ep_num = USB_GET_EP_IDX(ep_addr);
    const uint8_t             dir    = USB_GET_EP_DIR(ep_addr);
    usb_device_w_epx_regs_t * regs   = EP_REGS(ep_num);
    usb_device_w_xfer_ctl_t * p_xfer = EP_XFER(ep_addr);

    if (ep_num == 0)
    {
        p_ctrl->p_reg->USB_MAMSK_REG &= ~(USB_USB_MAMSK_REG_USB_M_EP0_RX_Msk |
                                          USB_USB_MAMSK_REG_USB_M_EP0_TX_Msk);
    }
    else
    {
        if (dir == USB_EP_OUT_DIR)
        {
            regs->rxc                     = USB_USB_RXC1_REG_USB_FLUSH_Msk;
            regs->epc_out                 = 0;
            p_ctrl->p_reg->USB_RXMSK_REG &= ~(0x11UL << (ep_num - 1U));
        }
        else
        {
            regs->txc                     = USB_USB_TXC1_REG_USB_FLUSH_Msk;
            regs->epc_in                  = 0;
            p_ctrl->p_reg->USB_TXMSK_REG &= ~(0x11UL << (ep_num - 1U));
        }
    }

    memset(p_xfer, 0, sizeof(*p_xfer));

    return FSP_SUCCESS;
}

/**
 * @brief Wake up host
 *
 * @param p_api_ctrl
 *
 * @retval FSP_SUCCESS on success
 */
fsp_err_t R_USBD_W_RemoteWakeup (usbd_ctrl_t * const p_api_ctrl)
{
    usbd_w_instance_ctrl_t * p_ctrl = (usbd_w_instance_ctrl_t *) p_api_ctrl;
#if USBD_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(p_ctrl);
    FSP_ERROR_RETURN(0 != p_ctrl->open, FSP_ERR_NOT_OPEN);
#endif

    if (g_xfer_cfg.nfsr == USB_DEVICE_W_FUNCTIONAL_STATE_NFSR_NODE_SUSPEND)
    {
        wakeup_enabled                 = true;
        p_ctrl->p_reg->USB_ALTMSK_REG |= USB_USB_ALTEV_REG_USB_SD5_Msk;
    }

    return FSP_SUCCESS;
}

/**
 * @brief Trigger an endpoint transfer
 *
 * @param p_api_ctrl
 * @param ep_addr
 * @param buffer
 * @param total_bytes
 *
 * @retval FSP_SUCCESS              on success
 * @retval FSP_ERR_USB_NOT_OPEN     if input endpoint has not opened yet
 */
fsp_err_t R_USBD_W_XferStart (usbd_ctrl_t * const p_api_ctrl, uint8_t ep_addr, uint8_t * buffer, uint16_t total_bytes)
{
    usbd_w_instance_ctrl_t * p_ctrl = (usbd_w_instance_ctrl_t *) p_api_ctrl;
    fsp_err_t                err    = FSP_SUCCESS;

#if USBD_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(p_ctrl);
    FSP_ERROR_RETURN(0 != p_ctrl->open, FSP_ERR_NOT_OPEN);
#endif

    const uint8_t             dir  = USB_GET_EP_DIR(ep_addr);
    usb_device_w_xfer_ctl_t * xfer = EP_XFER(ep_addr);

    R_BSP_IrqDisable(p_ctrl->p_cfg->irq);

    xfer->buffer           = buffer;
    xfer->total_len        = total_bytes;
    xfer->last_packet_size = 0;
    xfer->transferred      = 0;

    if (dir == USB_EP_OUT_DIR)
    {
        if (USB_GET_EP_IDX(ep_addr) == 0)
        {
            usb_device_w_xfer_ctl_t * xfer_in = XFER_CTL_BASE(0, USB_EP_IN_DIR);

            if (xfer_in->total_len > xfer_in->transferred)
            {
                /* Status OUT queued before the Data IN stage ended; start it once IN completes. */
                ep0_status_out_pending = true;
            }
            else
            {
                r_usb_device_w_start_rx_packet(p_ctrl, xfer);
            }
        }
        else
        {
            r_usb_device_w_start_rx_packet(p_ctrl, xfer);
        }
    }
    else                               /* USB_EP_IN_DIR */
    {
        r_usb_device_w_start_tx_packet(p_ctrl, xfer);
    }

    R_BSP_IrqEnable(p_ctrl->p_cfg->irq);

    return err;
}

/**
 * @brief Abort on-going transfer
 *
 * @param p_api_ctrl
 * @param ep_addr
 *
 * @retval FSP_SUCCESS on success
 */
fsp_err_t R_USBD_W_XferAbort (usbd_ctrl_t * const p_api_ctrl, uint8_t ep_addr)
{
    usbd_w_instance_ctrl_t * p_ctrl = (usbd_w_instance_ctrl_t *) p_api_ctrl;

#if USBD_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(p_ctrl);
    FSP_ERROR_RETURN(0 != p_ctrl->open, FSP_ERR_NOT_OPEN);
#endif

    const uint8_t             dir  = USB_GET_EP_DIR(ep_addr);
    usb_device_w_epx_regs_t * regs = EP_REGS(USB_GET_EP_IDX(ep_addr));

    R_BSP_IrqDisable(p_ctrl->p_cfg->irq);

    if (dir == USB_EP_OUT_DIR)
    {
        regs->rxc |= USB_USB_RXC0_REG_USB_FLUSH_Msk;
        regs->rxc &= ~USB_USB_RXC0_REG_USB_FLUSH_Msk;
    }
    else
    {
        regs->txc |= USB_USB_TXC0_REG_USB_FLUSH_Msk;
        regs->txc &= ~USB_USB_TXC0_REG_USB_FLUSH_Msk;
    }

    R_BSP_IrqEnable(p_ctrl->p_cfg->irq);

    return FSP_SUCCESS;
}

/**
 * @brief Set a endpoint to halt and send a stall packet
 *
 * @param p_api_ctrl
 * @param ep_addr
 *
 * @retval FSP_SUCCESS on success
 */
fsp_err_t R_USBD_W_EdptStall (usbd_ctrl_t * const p_api_ctrl, uint8_t ep_addr)
{
    usbd_w_instance_ctrl_t * p_ctrl = (usbd_w_instance_ctrl_t *) p_api_ctrl;

#if USBD_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(p_ctrl);
    FSP_ERROR_RETURN(0 != p_ctrl->open, FSP_ERR_NOT_OPEN);
#endif

    const uint8_t             ep_num = USB_GET_EP_IDX(ep_addr);
    const uint8_t             dir    = USB_GET_EP_DIR(ep_addr);
    usb_device_w_epx_regs_t * regs   = EP_REGS(ep_num);
    usb_device_w_xfer_ctl_t * p_xfer = EP_XFER(ep_addr);

    R_BSP_IrqDisable(p_ctrl->p_cfg->irq);

    p_xfer->stall = 1;
    p_xfer->data1 = 0;

    if (ep_num == 0)
    {
        /* EP0 has just one registers to control stall for IN and OUT */
        p_ctrl->p_reg->USB_EPC0_REG_b.USB_STALL = 1;
        if (dir == USB_EP_OUT_DIR)
        {
            regs->USB_RXC0_REG = USB_USB_RXC0_REG_USB_RX_EN_Msk;
        }
        else
        {
            if (regs->USB_RXC0_REG & USB_USB_RXC0_REG_USB_RX_EN_Msk)
            {
                /*
                 * If RX is also enabled TX will not be stalled since RX has
                 * higher priority. Enable NAK interrupt to handle stall.
                 */
                p_ctrl->p_reg->USB_MAMSK_REG_b.USB_M_EP0_NAK = 1;
            }
            else
            {
                regs->USB_TXC0_REG |= USB_USB_TXC0_REG_USB_TX_EN_Msk;
            }
        }
    }
    else
    {
        if (dir == USB_EP_OUT_DIR)
        {
            regs->epc_out |= USB_USB_EPC1_REG_USB_STALL_Msk;
            regs->rxc     |= USB_USB_RXC1_REG_USB_RX_EN_Msk;
        }
        else
        {
            regs->epc_in |= USB_USB_EPC1_REG_USB_STALL_Msk;
        }
    }

    R_BSP_IrqEnable(p_ctrl->p_cfg->irq);

    return FSP_SUCCESS;
}

/**
 * @brief Reset halt state of an endpoint
 *
 * @param p_api_ctrl
 * @param ep_addr
 *
 * @retval FSP_SUCCESS on success
 */
fsp_err_t R_USBD_W_EdptClearStall (usbd_ctrl_t * const p_api_ctrl, uint8_t ep_addr)
{
    usbd_w_instance_ctrl_t * p_ctrl = (usbd_w_instance_ctrl_t *) p_api_ctrl;

#if USBD_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(p_ctrl);
    FSP_ERROR_RETURN(0 != p_ctrl->open, FSP_ERR_NOT_OPEN);
#endif

    const uint8_t             ep_num = USB_GET_EP_IDX(ep_addr);
    const uint8_t             dir    = USB_GET_EP_DIR(ep_addr);
    usb_device_w_epx_regs_t * regs   = EP_REGS(ep_num);
    usb_device_w_xfer_ctl_t * p_xfer = EP_XFER(ep_addr);

    R_BSP_IrqDisable(p_ctrl->p_cfg->irq);

    // Clear stall is called in response to Clear Feature ENDPOINT_HALT, reset toggle
    p_xfer->data1 = 0;
    p_xfer->stall = 0;

    if (dir == USB_EP_OUT_DIR)
    {
        regs->epc_out &= ~USB_USB_EPC1_REG_USB_STALL_Msk;
    }
    else
    {
        regs->epc_in &= ~USB_USB_EPC1_REG_USB_STALL_Msk;
        regs->txc    |= USB_USB_TXC1_REG_USB_TX_EN_Msk | USB_USB_TXC1_REG_USB_LAST_Msk;
    }

    if (ep_num == 0)
    {
        p_ctrl->p_reg->USB_MAMSK_REG_b.USB_M_EP0_NAK = 0;
    }

    R_BSP_IrqEnable(p_ctrl->p_cfg->irq);

    return FSP_SUCCESS;
}

/***********************************************************************************************************************
 * Private Functions
 **********************************************************************************************************************/

/** Initialize a circular event queue. */
static void r_usb_device_w_event_queue_init (usb_device_w_event_queue_t * q) {
    q->head = 0;
    q->tail = 0;
}

/** Push an event onto the queue. Returns false if the queue is full. */
static bool r_usb_device_w_event_queue_push (usb_device_w_event_queue_t * q, uint32_t event) {
    uint8_t const next = (uint8_t) ((q->head + 1U) % EVENT_QUEUE_SIZE);

    if (next == q->tail)
    {
        return false;                  // Queue full
    }

    q->events[q->head] = event;
    q->head            = next;

    return true;
}

/** Pop an event from the queue. Returns false if the queue is empty. */
static bool r_usb_device_w_event_queue_pop (usb_device_w_event_queue_t * q, uint32_t * event) {
    uint8_t head = q->head;
    if (head == q->tail)
    {
        return false;                  // Queue empty
    }

    *event  = q->events[q->tail];
    q->tail = (uint8_t) ((q->tail + 1U) % EVENT_QUEUE_SIZE);

    return true;
}

/** Update the current NFSR device state and the corresponding hardware register. */
static void r_usb_device_w_set_nfsr (usbd_w_instance_ctrl_t * p_ctrl, uint8_t val)
{
    g_xfer_cfg.nfsr = val;
    current_state   = (usb_device_w_functional_state_t) val;

    /*
     * Write only lower 2 bits to register, higher bits are used
     * to count down till OPERATIONAL state can be entered when
     * remote wakeup activated.
     */
    p_ctrl->p_reg->USB_NFSR_REG = val & 3;
}

/** Fill the TX FIFO of an endpoint with pending transfer data. */
static void r_usb_device_w_fill_tx_fifo (usbd_w_instance_ctrl_t * p_ctrl, usb_device_w_xfer_ctl_t * xfer)
{
    int                       left_to_send;
    uint8_t const           * src;
    uint8_t const             ep_num = USB_GET_EP_IDX(xfer->ep_addr);
    usb_device_w_epx_regs_t * regs   = EP_REGS(ep_num);

    src          = &xfer->buffer[xfer->transferred];
    left_to_send = xfer->total_len - xfer->transferred;
    if (left_to_send > xfer->max_packet_size - xfer->last_packet_size)
    {
        left_to_send = xfer->max_packet_size - xfer->last_packet_size;
    }

    while ((regs->txs & USB_USB_TXS1_REG_USB_TCOUNT_Msk) > 0 && left_to_send > 0)
    {
        regs->txd = *src++;
        xfer->last_packet_size++;
        left_to_send--;
    }

    if (ep_num != 0)
    {
        if (left_to_send > 0)
        {
            /*
             * Max packet size is set to value greater then FIFO. Enable fifo level warning
             * to handle larger packets.
             */
            regs->txc |= (3 << USB_USB_TXC1_REG_USB_TFWL_Pos);
            p_ctrl->p_reg->USB_FWMSK_REG |= 1 << (ep_num - 1 + USB_USB_FWMSK_REG_USB_M_TXWARN31_Pos);
        }
        else
        {
            regs->txc &= ~USB_USB_TXC1_REG_USB_TFWL_Msk;
            p_ctrl->p_reg->USB_FWMSK_REG &= ~(1UL << (ep_num - 1U + USB_USB_FWMSK_REG_USB_M_TXWARN31_Pos));

            /* Whole packet already in fifo, no need to refill it later.  Mark last. */
            regs->txc |= USB_USB_TXC1_REG_USB_LAST_Msk;
        }
    }
}

/** Enable reception on an endpoint for the next packet. */
static void r_usb_device_w_start_rx_packet (usbd_w_instance_ctrl_t * p_ctrl, usb_device_w_xfer_ctl_t * xfer)
{
    uint8_t const             ep_num    = USB_GET_EP_IDX(xfer->ep_addr);
    uint16_t                  remaining = xfer->total_len - xfer->transferred;
    usb_device_w_epx_regs_t * regs      = EP_REGS(ep_num);

    xfer->last_packet_size = 0;
    if ((xfer->max_packet_size > EP_FIFO_SIZE) && (remaining > EP_FIFO_SIZE))
    {
        /*
         * Other endpoint is using DMA in that direction, fall back to interrupts.
         * For endpoint size greater than FIFO size enable FIFO level warning interrupt
         * when FIFO has less than 17 bytes free.
         */
        regs->rxc |= USB_USB_RXC1_REG_USB_RFWL_Msk;
        p_ctrl->p_reg->USB_FWMSK_REG |= 1 << (ep_num - 1 + USB_USB_FWMSK_REG_USB_M_RXWARN31_Pos);
    }
    else if (ep_num != 0)
    {
        /* If max_packet_size would fit in FIFO no need for FIFO level warning interrupt. */
        regs->rxc &= ~USB_USB_RXC1_REG_USB_RFWL_Msk;
        p_ctrl->p_reg->USB_FWMSK_REG &= ~(1UL << (ep_num - 1U + USB_USB_FWMSK_REG_USB_M_RXWARN31_Pos));
    }

    regs->rxc |= USB_USB_RXC1_REG_USB_RX_EN_Msk;
}

/** Prepare and enable transmission of the next packet on an endpoint. */
static void r_usb_device_w_start_tx_packet (usbd_w_instance_ctrl_t * p_ctrl, usb_device_w_xfer_ctl_t * xfer)
{
    uint8_t const             ep_num = USB_GET_EP_IDX(xfer->ep_addr);
    usb_device_w_epx_regs_t * regs   = EP_REGS(ep_num);

    xfer->last_packet_size = 0;

    if (ep_num == 0)
    {
        /* EP0 RX has priority over TX, so disable RX while the IN data stage is sent. */
        p_ctrl->p_reg->USB_RXC0_REG_b.USB_RX_EN = 0;
    }

    regs->txc = USB_USB_TXC1_REG_USB_FLUSH_Msk;
    regs->txc = USB_USB_TXC1_REG_USB_IGN_ISOMSK_Msk;

    if (xfer->data1)
    {
        regs->txc |= USB_USB_TXC1_REG_USB_TOGGLE_TX_Msk;
    }

    r_usb_device_w_fill_tx_fifo(p_ctrl, xfer);

    regs->txc |= USB_USB_TXC1_REG_USB_TX_EN_Msk;
}

/** Drain the RX FIFO into the transfer buffer. Returns any bytes left unread. */
static uint16_t r_usb_device_w_read_rx_fifo (usb_device_w_xfer_ctl_t * xfer, uint16_t bytes_in_fifo)
{
    uint8_t const             ep_num = USB_GET_EP_IDX(xfer->ep_addr);
    usb_device_w_epx_regs_t * regs   = EP_REGS(ep_num);
    uint16_t  remaining              = (uint16_t) (xfer->total_len - xfer->transferred - xfer->last_packet_size);
    uint16_t  receive_this_time      = bytes_in_fifo;
    uint8_t * buf;

    if (remaining < bytes_in_fifo)
    {
        receive_this_time = remaining;
    }

    buf = xfer->buffer + xfer->transferred + xfer->last_packet_size;

    for (uint32_t byte_index = 0U; byte_index < receive_this_time; ++byte_index)
    {
        buf[byte_index] = (uint8_t) regs->rxd;
    }

    xfer->last_packet_size += receive_this_time;

    return (uint16_t) (bytes_in_fifo - receive_this_time);
}

/** Raise a bus-level USBD event with no additional payload. */
static void r_usb_device_w_event_bus_signal (usbd_w_instance_ctrl_t * p_ctrl, usbd_event_id_t id)
{
    usbd_event_t event =
    {
        .event_id = id,
    };
    r_usb_device_w_call_callback(p_ctrl, &event);
}

/** Raise a USBD_EVENT_ID_BUS_RESET event. */
static void r_usb_device_w_event_bus_reset (usbd_w_instance_ctrl_t * p_ctrl)
{
    usbd_event_t event =
    {
        .event_id  = USBD_EVENT_ID_BUS_RESET,
        .bus_reset =
        {
            .speed = USBD_SPEED_FS,
        }
    };
    r_usb_device_w_call_callback(p_ctrl, &event);
}

/** Raise a USBD_EVENT_ID_XFER_COMPLETE event for a finished transfer. */
static void r_usb_device_w_event_xfer_complete (usbd_w_instance_ctrl_t  * p_ctrl,
                                                usb_device_w_xfer_ctl_t * xfer,
                                                usbd_xfer_result_t        result)
{
    usbd_event_t event =
    {
        .event_id      = USBD_EVENT_ID_XFER_COMPLETE,
        .xfer_complete =
        {
            .result  = result,
            .ep_addr = xfer->ep_addr,
            .len     = xfer->transferred,
        },
    };
    r_usb_device_w_call_callback(p_ctrl, &event);
}

#if USBD_CFG_NOTIFY_SOF

/** Raise a USBD_EVENT_ID_SOF event with the current frame count. */
static void r_usb_device_w_event_sof (usbd_w_instance_ctrl_t * p_ctrl, uint32_t frame_count)
{
    usbd_event_t event =
    {
        .event_id = USBD_EVENT_ID_SOF,
        .sof      =
        {
            .frame_count = frame_count
        }
    };
    r_usb_device_w_call_callback(p_ctrl, &event);
}

#endif

/** Configure and enable the USB interrupt. */
static inline void r_usb_device_w_interrupt_configure (usbd_w_instance_ctrl_t * p_ctrl, usbd_cfg_t const * p_cfg)
{
    R_BSP_IrqCfgEnable(p_cfg->irq, p_cfg->ipl, p_ctrl);
}

/** Power up the USB PLL/transceiver and enable VBUS IRQ detection. */
static inline void r_usb_device_w_module_start (usbd_w_instance_ctrl_t * p_ctrl)
{
    CRG_AON->HIBERN_CTRL_REG_b.USB_AVAIL_EN = 1; /* enable VBUS availability detector */
    PMU_ANA->POWER_CTRL_REG_b.EN_HSGNDUSB   = 1U;
    GPREG->USBPAD_REG = 0;

    /* Wait for PHY ground regulator to stabilize. When VBUS is already present
     * at open() time EN_HSGNDUSB was just set, so the regulator needs settle time
     * before D+ can be pulled up cleanly. Bounded to USB_HSGND_OK_TIMEOUT_US so a
     * slow HSGND_USB_OK cannot block open() indefinitely. */
    for (uint32_t i = USB_HSGND_OK_TIMEOUT_US; i > 0U && !PMU_ANA->ANA_STATUS_REG_b.HSGND_USB_OK; i--)
    {
        R_BSP_SoftwareDelay(1U, BSP_DELAY_UNITS_MICROSECONDS);
    }

    /* If VBUS is already present fire RDY now; the rise edge won't fire again. */
    if (PMU_ANA->ANA_STATUS_REG_b.VUSB_AVAILABLE)
    {
        bsp_clock_usbpll_enable(true);

        /* After a reset with VBUS present, D+ stays pulled up while the controller is off, so a host that
         * enumerated the device before the reset does not see a disconnect. Disconnect explicitly (USBEN set,
         * USB_NAT cleared) so the host detects it and enumerates the device again. */
        p_ctrl->p_reg->USB_MCTRL_REG = USB_USB_MCTRL_REG_USBEN_Msk;
        R_BSP_SoftwareDelay(USB_DISCONNECT_TIME_MS, BSP_DELAY_UNITS_MILLISECONDS);

        r_usb_device_w_event_bus_signal(p_ctrl, USBD_EVENT_ID_VBUS_RDY);
        PMU_ANA->VUSB_IRQ_MASK_REG_b.VUSB_IRQ_EN_FALL = 1;
    }
    else
    {
        PMU_ANA->VUSB_IRQ_MASK_REG_b.VUSB_IRQ_EN_RISE = 1;
    }

    R_BSP_IrqCfgEnable(p_ctrl->p_cfg->vbus_irq, p_ctrl->p_cfg->vbus_ipl, p_ctrl);
}

/** Power down the USB PLL/transceiver. */
static inline void r_usb_device_w_module_stop (usbd_w_instance_ctrl_t * p_ctrl)
{
    R_BSP_IrqDisable(p_ctrl->p_cfg->vbus_irq);
    PMU_ANA->VUSB_IRQ_MASK_REG_b.VUSB_IRQ_EN_RISE = 0;
    PMU_ANA->VUSB_IRQ_MASK_REG_b.VUSB_IRQ_EN_FALL = 0;

    GPREG->USBPAD_REG_b.USBPHY_RX_EN = 0;
    bsp_clock_usbpll_enable(false);
    PMU_ANA->POWER_CTRL_REG_b.EN_HSGNDUSB   = 0;
    CRG_AON->HIBERN_CTRL_REG_b.USB_AVAIL_EN = 0; /* disable VBUS availability detector */
}

/** Invoke the user callback with the given event, preserving nested-interrupt state. */
static void r_usb_device_w_call_callback (usbd_w_instance_ctrl_t * p_ctrl, usbd_event_t * event)
{
    usbd_callback_args_t   args;
    usbd_callback_args_t * p_args = &args;

    if (NULL == p_ctrl->p_callback)
    {
        return;
    }

    p_args->module_number = p_ctrl->p_cfg->module_number;
    p_args->p_context     = p_ctrl->p_context;
    memcpy(&p_args->event, event, sizeof(usbd_event_t));

    p_ctrl->p_callback(p_args);
}

/** Handle an EP0 OUT/setup reception event. */
static void r_usb_device_w_handle_ep0_rx (usbd_w_instance_ctrl_t * const p_ctrl)
{
    uint16_t fifo_bytes;
    uint32_t rxs0 = p_ctrl->p_reg->USB_RXS0_REG;

    usb_device_w_xfer_ctl_t * xfer = XFER_CTL_BASE(0, USB_EP_OUT_DIR);

    fifo_bytes = (uint16_t) GET_BIT(rxs0, USB_USB_RXS0_REG_USB_RCOUNT);
    if (rxs0 & USB_USB_RXS0_REG_USB_SETUP_Msk)
    {
        usb_device_w_xfer_ctl_t * xfer_in = XFER_CTL_BASE(0, USB_EP_IN_DIR);
        usbd_event_t              event   =
        {
            .event_id = USBD_EVENT_ID_SETUP_RECEIVED,
        };
        uint8_t * setup_packet = (uint8_t *) &event + offsetof(usbd_event_t, setup_received.request_type);

        /* Setup packet is in */
        for (uint32_t byte_index = 0U; byte_index < USB_SETUP_PACKET_SIZE; ++byte_index)
        {
            setup_packet[byte_index] = (uint8_t) p_ctrl->p_reg->USB_RXD0_REG;
        }

#if USBD_CFG_SETUP_LOG_ENABLE
        uint32_t log_count = g_usbd_setup_log.count;
        memcpy(&g_usbd_setup_log.entry[log_count & USB_SETUP_LOG_INDEX_MASK], &event.setup_received,
               sizeof(usbd_setup_log_entry_t));

        /* Publish the new count only after the entry is written, so a debugger never reads an incomplete entry. */
        __DMB();
        g_usbd_setup_log.count = log_count + 1U;
#endif

        xfer->stall    = 0;
        xfer->data1    = 1;
        xfer_in->stall = 0;
        xfer_in->data1 = 1;

        /* Discard any unfinished IN data stage so it cannot defer the next OUT stage. */
        xfer_in->total_len        = 0;
        xfer_in->transferred      = 0;
        xfer_in->last_packet_size = 0;
        ep0_status_out_pending    = false;
        p_ctrl->p_reg->USB_TXC0_REG_b.USB_TOGGLE_TX0 = 1;
        p_ctrl->p_reg->USB_EPC0_REG_b.USB_STALL      = 0;

        r_usb_device_w_call_callback(p_ctrl, &event);
    }
    else
    {
        if (GET_BIT(rxs0, USB_USB_RXS0_REG_USB_TOGGLE_RX0) != xfer->data1)
        {
            /* Toggle bit does not match discard packet */
            p_ctrl->p_reg->USB_RXC0_REG_b.USB_FLUSH = 1;
            xfer->last_packet_size = 0;
        }
        else
        {
            r_usb_device_w_read_rx_fifo(xfer, fifo_bytes);
            if (rxs0 & USB_USB_RXS0_REG_USB_RX_LAST_Msk)
            {
                xfer->transferred += xfer->last_packet_size;
                xfer->data1       ^= 1;

                if ((xfer->total_len == xfer->transferred) || (xfer->last_packet_size < xfer->max_packet_size))
                {
                    r_usb_device_w_event_xfer_complete(p_ctrl, xfer, USBD_XFER_RESULT_SUCCESS);
                }
                else
                {
                    /* Re-enable reception */
                    p_ctrl->p_reg->USB_RXC0_REG_b.USB_RX_EN = 1;
                }

                xfer->last_packet_size = 0;
            }
        }
    }
}

/** Handle an EP0 IN transmission complete event. */
static void r_usb_device_w_handle_ep0_tx (usbd_w_instance_ctrl_t * p_ctrl)
{
    uint32_t txs0;
    usb_device_w_xfer_ctl_t * xfer = XFER_CTL_BASE(0, USB_EP_IN_DIR);

    txs0 = p_ctrl->p_reg->USB_TXS0_REG;

    if (GET_BIT(txs0, USB_USB_TXS0_REG_USB_TX_DONE))
    {
        /* ACK received */
        if (GET_BIT(txs0, USB_USB_TXS0_REG_USB_ACK_STAT))
        {
            xfer->transferred     += xfer->last_packet_size;
            xfer->last_packet_size = 0;
            xfer->data1           ^= 1;
            p_ctrl->p_reg->USB_TXC0_REG_b.USB_TOGGLE_TX0 = xfer->data1;
            if (xfer->transferred == xfer->total_len)
            {
                /* The queued status OUT stage may now be accepted. */
                if (ep0_status_out_pending)
                {
                    ep0_status_out_pending = false;
                    r_usb_device_w_start_rx_packet(p_ctrl, XFER_CTL_BASE(0, USB_EP_OUT_DIR));
                }

                r_usb_device_w_event_xfer_complete(p_ctrl, xfer, USBD_XFER_RESULT_SUCCESS);

                return;
            }
        }
        else
        {
            /* Start from the beginning */
            xfer->last_packet_size = 0;
        }

        r_usb_device_w_start_tx_packet(p_ctrl, xfer);
    }
}

/** Handle a reception event on a non-control endpoint. */
static void r_usb_device_w_handle_epx_rx_ev (usbd_w_instance_ctrl_t * p_ctrl, uint8_t ep)
{
    uint32_t rxs;
    uint16_t fifo_bytes;
    usb_device_w_xfer_ctl_t * xfer = XFER_CTL_BASE(ep, USB_EP_OUT_DIR);
    usb_device_w_epx_regs_t * regs = EP_REGS(ep);

    do
    {
        rxs = regs->rxs;

        if (GET_BIT(rxs, USB_USB_RXS1_REG_USB_RX_ERR))
        {
            /* Media error such as bit-stuffing or CRC*/
            regs->rxc             |= USB_USB_RXC1_REG_USB_FLUSH_Msk;
            xfer->last_packet_size = 0;
            r_usb_device_w_event_xfer_complete(p_ctrl, xfer, USBD_XFER_RESULT_FAILED);
            break;
        }
        else
        {
            fifo_bytes = (uint16_t) GET_BIT(rxs, USB_USB_RXS1_REG_USB_RCOUNT);

            /* FIFO maybe empty if DMA read it before or it's final iteration and function already read all that was to read. */
            if (fifo_bytes > 0)
            {
                fifo_bytes = r_usb_device_w_read_rx_fifo(xfer, (uint16_t) fifo_bytes);
            }

            if (GET_BIT(rxs, USB_USB_RXS1_REG_USB_RX_LAST))
            {
                if (!xfer->iso && (GET_BIT(rxs, USB_USB_RXS1_REG_USB_TOGGLE_RX) != xfer->data1))
                {
                    /* Toggle bit does not match discard packet */
                    regs->rxc |= USB_USB_RXC1_REG_USB_FLUSH_Msk;
                }
                else
                {
                    xfer->data1       ^= 1;
                    xfer->transferred += xfer->last_packet_size;
                    if ((xfer->total_len == xfer->transferred) || (xfer->last_packet_size < xfer->max_packet_size) ||
                        xfer->iso)
                    {
                        if (fifo_bytes)
                        {
                            /* There are extra bytes in the FIFO just flush them */
                            regs->rxc |= USB_USB_RXC1_REG_USB_FLUSH_Msk;
                            fifo_bytes = 0;
                        }

                        r_usb_device_w_event_xfer_complete(p_ctrl, xfer, USBD_XFER_RESULT_SUCCESS);
                    }
                    else
                    {
                        /* Re-enable reception */
                        r_usb_device_w_start_rx_packet(p_ctrl, xfer);
                    }
                }

                xfer->last_packet_size = 0;
            }
        }
    } while (fifo_bytes > 15);
}

/** Dispatch pending reception events to the affected endpoints. */
static void r_usb_device_w_handle_rx_ev (usbd_w_instance_ctrl_t * p_ctrl)
{
    uint32_t rxev = p_ctrl->p_reg->USB_RXEV_REG;
    if (rxev & 1)
    {
        r_usb_device_w_handle_epx_rx_ev(p_ctrl, 1);
    }

    if (rxev & 2)
    {
        r_usb_device_w_handle_epx_rx_ev(p_ctrl, 2);
    }

    if (rxev & 4)
    {
        r_usb_device_w_handle_epx_rx_ev(p_ctrl, 3);
    }

    if (rxev & 8)
    {
        r_usb_device_w_handle_epx_rx_ev(p_ctrl, 4);
    }
}

/** Handle a transmission event on a non-control endpoint. */
static void r_usb_device_w_handle_epx_tx_ev (usbd_w_instance_ctrl_t * p_ctrl, usb_device_w_xfer_ctl_t * xfer)
{
    uint8_t ep_num                 = USB_GET_EP_IDX(xfer->ep_addr);
    usb_device_w_epx_regs_t * regs = EP_REGS(ep_num);
    uint32_t txs;

    txs = regs->txs;

    if (GET_BIT(txs, USB_USB_TXS1_REG_USB_TX_DONE))
    {
        if (GET_BIT(txs, USB_USB_TXS1_REG_USB_ACK_STAT))
        {
            /* ACK received, update transfer state and DATA0/1 bit */
            xfer->transferred     += xfer->last_packet_size;
            xfer->last_packet_size = 0;
            xfer->data1           ^= 1;

            if (xfer->transferred == xfer->total_len)
            {
                r_usb_device_w_event_xfer_complete(p_ctrl, xfer, USBD_XFER_RESULT_SUCCESS);

                return;
            }
        }
        else if (xfer->stall)
        {
            /*
             * TX_DONE also indicates that STALL packet was just sent, there is
             * no point to put anything into transmit FIFO. It could result in
             * empty packet being scheduled.
             */
            r_usb_device_w_event_xfer_complete(p_ctrl, xfer, USBD_XFER_RESULT_STALLED);

            return;
        }
    }

    if (txs & USB_USB_TXS1_REG_USB_TX_URUN_Msk)
    {
        /* Transmit FIFO underrun occurred */
        xfer->last_packet_size = 0;
        r_usb_device_w_event_xfer_complete(p_ctrl, xfer, USBD_XFER_RESULT_FAILED);

        return;
    }

    /* Start next or repeated packet.*/
    r_usb_device_w_start_tx_packet(p_ctrl, xfer);
}

/** Dispatch pending transmission events to the affected endpoints. */
static void r_usb_device_w_handle_tx_ev (usbd_w_instance_ctrl_t * p_ctrl)
{
    if (p_ctrl->p_reg->USB_TXEV_REG & USB_TXEV_FIFO1_EVENT_MASK)
    {
        r_usb_device_w_handle_epx_tx_ev(p_ctrl, XFER_CTL_BASE(1, USB_EP_IN_DIR));
    }

    if (p_ctrl->p_reg->USB_TXEV_REG & USB_TXEV_FIFO2_EVENT_MASK)
    {
        r_usb_device_w_handle_epx_tx_ev(p_ctrl, XFER_CTL_BASE(2, USB_EP_IN_DIR));
    }

    if (p_ctrl->p_reg->USB_TXEV_REG & USB_TXEV_FIFO3_EVENT_MASK)
    {
        r_usb_device_w_handle_epx_tx_ev(p_ctrl, XFER_CTL_BASE(3, USB_EP_IN_DIR));
    }

    if (p_ctrl->p_reg->USB_TXEV_REG & USB_TXEV_FIFO4_EVENT_MASK)
    {
        r_usb_device_w_handle_epx_tx_ev(p_ctrl, XFER_CTL_BASE(4, USB_EP_IN_DIR));
    }
}

/** Reset USB registers and state in response to a bus reset condition. */
static void r_usb_device_w_handle_bus_reset (usbd_w_instance_ctrl_t * p_ctrl)
{
    p_ctrl->p_reg->USB_NFSR_REG   = 0;
    p_ctrl->p_reg->USB_FAR_REG    = 0x80;
    p_ctrl->p_reg->USB_ALTMSK_REG = 0;
    p_ctrl->p_reg->USB_NFSR_REG   = USB_DEVICE_W_FUNCTIONAL_STATE_NFSR_NODE_RESET;
    p_ctrl->p_reg->USB_TXMSK_REG  = 0;
    p_ctrl->p_reg->USB_RXMSK_REG  = 0;

    p_ctrl->p_reg->USB_DMA_CTRL_REG = 0;

    p_ctrl->p_reg->USB_MAMSK_REG = USB_USB_MAMSK_REG_USB_M_INTR_Msk |
                                   USB_USB_MAMSK_REG_USB_M_FRAME_Msk |
                                   USB_USB_MAMSK_REG_USB_M_WARN_Msk |
                                   USB_USB_MAMSK_REG_USB_M_ALT_Msk;
    p_ctrl->p_reg->USB_ALTMSK_REG |= USB_USB_ALTMSK_REG_USB_M_RESUME_Msk;

    /* Enable RX path early so the D+ pullup correctly signals J-state to the host
     * once it releases D+/D- after the reset. Without this the PHY may hold D+
     * low (SE0), making ALTEV.RESET appear stuck high indefinitely. */
    GPREG->USBPAD_REG_b.USBPHY_RX_EN = 1;
    r_usb_device_w_event_bus_reset(p_ctrl);
}

/** Handle state transitions while in the IDLE functional state. */
static void r_usb_device_w_state_idle (usbd_w_instance_ctrl_t               * p_ctrl,
                                       usb_device_w_state_transition_events_t transition_event)
{
    switch (transition_event)
    {
        case USB_STATE_TRANSITION_SET_RESET_START:
        {
            /* Same handling as OPERATIONAL/SUSPEND/RESUME: clear ALTMSK to stop the
             * RESET-active ISR storm, enable FRAME to detect end of reset, fire BUS_RESET. */
            r_usb_device_w_handle_bus_reset(p_ctrl);
            r_usb_device_w_set_nfsr(p_ctrl, USB_DEVICE_W_FUNCTIONAL_STATE_NFSR_NODE_RESET);
            break;
        }

        default:
        {
            break;
        }
    }
}

/** Handle state transitions while in the RESET functional state. */
static void r_usb_device_w_state_reset (usbd_w_instance_ctrl_t               * p_ctrl,
                                        usb_device_w_state_transition_events_t transition_event)
{
    switch (transition_event)
    {
        case USB_STATE_TRANSITION_SET_RESET_START:
        {
            break;
        }

        case USB_STATE_TRANSITION_SET_RESET_STOP:
        {
            /* ALTEV.RESET is a live level signal — stays high while host holds D+/D- low.
             * USBPHY_RX_EN (set in handle_bus_reset) enables the D+ pullup path so the
             * host sees J-state and releases D+/D- after its 10ms timer expires.
             * At that point ALTEV.RESET clears and we can safely transition. */
            if (p_ctrl->p_reg->USB_ALTEV_REG & USB_USB_ALTMSK_REG_USB_M_RESET_Msk)
            {
                break;
            }

            p_ctrl->p_reg->USB_MAMSK_REG |= USB_USB_MAMSK_REG_USB_M_EP0_RX_Msk |
                                            USB_USB_MAMSK_REG_USB_M_EP0_TX_Msk;
            p_ctrl->p_reg->USB_ALTMSK_REG |= USB_USB_ALTMSK_REG_USB_M_RESET_Msk |
                                             USB_USB_ALTEV_REG_USB_SD3_Msk;
            r_usb_device_w_set_nfsr(p_ctrl, USB_DEVICE_W_FUNCTIONAL_STATE_NFSR_NODE_OPERATIONAL);
            r_usb_device_w_event_bus_reset(p_ctrl);
            break;
        }

        case USB_STATE_TRANSITION_SET_OPER:
        {
            break;
        }

        default:
        {
            break;
        }
    }
}

/** Handle state transitions while in the OPERATIONAL functional state. */
static void r_usb_device_w_state_operational (usbd_w_instance_ctrl_t               * p_ctrl,
                                              usb_device_w_state_transition_events_t transition_event)
{
    switch (transition_event)
    {
        case USB_STATE_TRANSITION_SET_RESET_START:
        {
            r_usb_device_w_handle_bus_reset(p_ctrl);
            r_usb_device_w_set_nfsr(p_ctrl, USB_DEVICE_W_FUNCTIONAL_STATE_NFSR_NODE_RESET);
            break;
        }

        case USB_STATE_TRANSITION_SET_OPER:
        {
            break;
        }

        case USB_STATE_TRANSITION_SET_SUSPEND:
        {
            p_ctrl->p_reg->USB_ALTMSK_REG |= USB_USB_ALTMSK_REG_USB_M_RESET_Msk |
                                             USB_USB_ALTMSK_REG_USB_M_RESUME_Msk;
            p_ctrl->p_reg->USB_ALTMSK_REG &= ~USB_USB_ALTMSK_REG_USB_M_SD3_Msk; /* disable SD3 to prevent storm */
            r_usb_device_w_set_nfsr(p_ctrl, USB_DEVICE_W_FUNCTIONAL_STATE_NFSR_NODE_SUSPEND);
            r_usb_device_w_event_bus_signal(p_ctrl, USBD_EVENT_ID_SUSPEND);
            break;
        }

        case USB_STATE_TRANSITION_RESUME_DET:
        {
            break;
        }

        default:
        {
            break;
        }
    }
}

/** Handle state transitions while in the SUSPEND functional state. */
static void r_usb_device_w_state_suspend (usbd_w_instance_ctrl_t               * p_ctrl,
                                          usb_device_w_state_transition_events_t transition_event)
{
    switch (transition_event)
    {
        case USB_STATE_TRANSITION_SET_RESET_START:
        {
            r_usb_device_w_handle_bus_reset(p_ctrl);
            r_usb_device_w_set_nfsr(p_ctrl, USB_DEVICE_W_FUNCTIONAL_STATE_NFSR_NODE_RESET);
            break;
        }

        case USB_STATE_TRANSITION_RESUME_DET:
        {
            p_ctrl->p_reg->USB_ALTMSK_REG = USB_USB_ALTMSK_REG_USB_M_RESET_Msk |
                                            USB_USB_ALTMSK_REG_USB_M_SD3_Msk;

            /* Re-enable reception of endpoint with pending transfer */
            for (int epnum = 1; epnum < EP_COUNT; ++epnum)
            {
                usb_device_w_xfer_ctl_t * xfer = XFER_CTL_BASE(epnum, USB_EP_OUT_DIR);
                if (xfer->total_len > xfer->transferred)
                {
                    r_usb_device_w_start_rx_packet(p_ctrl, xfer);
                }
            }

            r_usb_device_w_set_nfsr(p_ctrl, USB_DEVICE_W_FUNCTIONAL_STATE_NFSR_NODE_OPERATIONAL);
            r_usb_device_w_event_bus_signal(p_ctrl, USBD_EVENT_ID_RESUME);
            break;
        }

        case USB_STATE_TRANSITION_CLEAR_SUSPEND:
        {
            p_ctrl->p_reg->USB_ALTMSK_REG &= ~(USB_USB_ALTEV_REG_USB_SD5_Msk);
            p_ctrl->p_reg->USB_MAMSK_REG  |= USB_USB_MAMSK_REG_USB_M_FRAME_Msk;
            p_ctrl->p_reg->USB_ALTMSK_REG |= USB_USB_ALTEV_REG_USB_EOP_Msk;
            r_usb_device_w_set_nfsr(p_ctrl, USB_DEVICE_W_FUNCTIONAL_STATE_NFSR_NODE_RESUME);
            break;
        }

        case USB_STATE_TRANSITION_SET_SUSPEND:
        {
            p_ctrl->p_reg->USB_ALTMSK_REG |= USB_USB_ALTMSK_REG_USB_M_RESET_Msk |
                                             USB_USB_ALTMSK_REG_USB_M_RESUME_Msk;
            r_usb_device_w_set_nfsr(p_ctrl, USB_DEVICE_W_FUNCTIONAL_STATE_NFSR_NODE_SUSPEND);
            r_usb_device_w_event_bus_signal(p_ctrl, USBD_EVENT_ID_SUSPEND);
            break;
        }

        default:
        {
            break;
        }
    }
}

/** Handle state transitions while in the RESUME functional state. */
static void r_usb_device_w_state_resume (usbd_w_instance_ctrl_t               * p_ctrl,
                                         usb_device_w_state_transition_events_t transition_event)
{
    switch (transition_event)
    {
        case USB_STATE_TRANSITION_SET_RESET_START:
        {
            r_usb_device_w_handle_bus_reset(p_ctrl);
            r_usb_device_w_set_nfsr(p_ctrl, USB_DEVICE_W_FUNCTIONAL_STATE_NFSR_NODE_RESET);
            break;
        }

        case USB_STATE_TRANSITION_RESUME_DET:
        {
            break;
        }

        case USB_STATE_TRANSITION_RESUME_COMPL:
        {
            wakeup_enabled                 = false;
            p_ctrl->p_reg->USB_ALTMSK_REG &= ~(USB_USB_ALTEV_REG_USB_EOP_Msk);
            r_usb_device_w_set_nfsr(p_ctrl, USB_DEVICE_W_FUNCTIONAL_STATE_NFSR_NODE_OPERATIONAL);
            r_usb_device_w_event_bus_signal(p_ctrl, USBD_EVENT_ID_RESUME);
            break;
        }

        default:
        {
            break;
        }
    }
}

/** Queue node state transition events based on ALTEV register flags. */
static void r_usb_device_w_handle_alt_ev (usbd_w_instance_ctrl_t * p_ctrl)
{
    uint32_t active_events = p_ctrl->p_reg->USB_ALTEV_REG;
    active_events &= p_ctrl->p_reg->USB_ALTMSK_REG;

    /* W1C: clear the latched ALT event bits we are about to process.
     * Without this, ALTEV.RESET stays set forever after the first reset
     * is detected, causing RESET_STOP (re-enabling altmsk.RESET) to
     * immediately re-fire another RESET_START. */
    p_ctrl->p_reg->USB_ALTEV_REG = active_events;
    if ((active_events & USB_USB_ALTMSK_REG_USB_M_RESUME_Msk) && !wakeup_enabled)
    {
        r_usb_device_w_event_queue_push(&usb_alt_event_queue, USB_STATE_TRANSITION_RESUME_DET);
    }

    if (active_events & USB_USB_ALTMSK_REG_USB_M_RESET_Msk)
    {
        r_usb_device_w_event_queue_push(&usb_alt_event_queue, USB_STATE_TRANSITION_SET_RESET_START);
    }

    if (active_events & USB_USB_ALTMSK_REG_USB_M_SD3_Msk)
    {
        r_usb_device_w_event_queue_push(&usb_alt_event_queue, USB_STATE_TRANSITION_SET_SUSPEND);
    }

    if (active_events & USB_USB_ALTMSK_REG_USB_M_SD5_Msk)
    {
        r_usb_device_w_event_queue_push(&usb_alt_event_queue, USB_STATE_TRANSITION_CLEAR_SUSPEND);
    }

    if (active_events & USB_USB_ALTMSK_REG_USB_M_EOP_Msk)
    {
        r_usb_device_w_event_queue_push(&usb_alt_event_queue, USB_STATE_TRANSITION_RESUME_COMPL);
    }
}

/** Refill the TX FIFO for an endpoint that raised a FIFO warning. */
static void r_usb_device_w_handle_epx_tx_warn_ev (usbd_w_instance_ctrl_t * p_ctrl, uint8_t ep)
{
    r_usb_device_w_fill_tx_fifo(p_ctrl, XFER_CTL_BASE(ep, USB_EP_IN_DIR));
}

/** Dispatch pending TX/RX FIFO warning events to the affected endpoints. */
static void r_usb_device_w_handle_fifo_warning (usbd_w_instance_ctrl_t * p_ctrl)
{
    uint32_t fifo_warning = p_ctrl->p_reg->USB_FWEV_REG;

    if (fifo_warning & 0x01)
    {
        r_usb_device_w_handle_epx_tx_warn_ev(p_ctrl, 1);
    }

    if (fifo_warning & 0x02)
    {
        r_usb_device_w_handle_epx_tx_warn_ev(p_ctrl, 2);
    }

    if (fifo_warning & 0x04)
    {
        r_usb_device_w_handle_epx_tx_warn_ev(p_ctrl, 3);
    }

    if (fifo_warning & 0x08)
    {
        r_usb_device_w_handle_epx_tx_warn_ev(p_ctrl, 4);
    }

    if (fifo_warning & 0x10)
    {
        r_usb_device_w_handle_epx_rx_ev(p_ctrl, 1);
    }

    if (fifo_warning & 0x20)
    {
        r_usb_device_w_handle_epx_rx_ev(p_ctrl, 2);
    }

    if (fifo_warning & 0x40)
    {
        r_usb_device_w_handle_epx_rx_ev(p_ctrl, 3);
    }

    if (fifo_warning & 0x80)
    {
        r_usb_device_w_handle_epx_rx_ev(p_ctrl, 4);
    }
}

/** Handle an EP0 NAK event to manage stalled endpoint 0 transfers. */
static void r_usb_device_w_handle_ep0_nak (usbd_w_instance_ctrl_t * p_ctrl)
{
    uint32_t ep0_nak = p_ctrl->p_reg->USB_EP0_NAK_REG;
    if (p_ctrl->p_reg->USB_EPC0_REG_b.USB_STALL)
    {
        if (GET_BIT(ep0_nak, USB_USB_EP0_NAK_REG_USB_EP0_INNAK))
        {
            /*
             * EP0 is stalled and NAK was sent, it means that RX is enabled
             * Disable RX for now.
             */
            p_ctrl->p_reg->USB_RXC0_REG_b.USB_RX_EN = 0;
            p_ctrl->p_reg->USB_TXC0_REG_b.USB_TX_EN = 1;
        }

        if (GET_BIT(ep0_nak, USB_USB_EP0_NAK_REG_USB_EP0_OUTNAK))
        {
            p_ctrl->p_reg->USB_RXC0_REG_b.USB_RX_EN = 1;
        }
    }
    else
    {
        p_ctrl->p_reg->USB_MAMSK_REG_b.USB_M_EP0_NAK = 0;
    }
}

/***********************************************************************************************************************
 * VBUS presence ISR — fires on VBUS rise (cable inserted) and fall (cable removed)
 **********************************************************************************************************************/
void r_usb_device_w_vusb_isr (void)
{
    FSP_CONTEXT_SAVE;

    IRQn_Type irq = R_FSP_CurrentIrqGet();
    R_BSP_IrqStatusClear(irq);
    usbd_w_instance_ctrl_t * p_ctrl = R_FSP_IsrContextGet(irq);

    if (PMU_ANA->ANA_STATUS_REG_b.VUSB_AVAILABLE)
    {
        bsp_clock_usbpll_enable(true);
        PMU_ANA->VUSB_IRQ_MASK_REG_b.VUSB_IRQ_EN_RISE = 0;
        PMU_ANA->VUSB_IRQ_MASK_REG_b.VUSB_IRQ_EN_FALL = 1;
        r_usb_device_w_event_bus_signal(p_ctrl, USBD_EVENT_ID_VBUS_RDY);
    }
    else
    {
        PMU_ANA->VUSB_IRQ_MASK_REG_b.VUSB_IRQ_EN_FALL = 0;
        PMU_ANA->VUSB_IRQ_MASK_REG_b.VUSB_IRQ_EN_RISE = 1;
        r_usb_device_w_event_bus_signal(p_ctrl, USBD_EVENT_ID_VBUS_REMOVED);

        /* Disable the PLL only after the callback, which still accesses USB registers. */
        bsp_clock_usbpll_enable(false);
    }

    FSP_CONTEXT_RESTORE;
}

/***********************************************************************************************************************
 * USB device isr
 **********************************************************************************************************************/
void r_usb_device_w_isr (void)
{
    /* Save context if RTOS is used */
    FSP_CONTEXT_SAVE;

    IRQn_Type irq = R_FSP_CurrentIrqGet();

    usbd_w_instance_ctrl_t * p_ctrl = R_FSP_IsrContextGet(irq);

    uint32_t int_status = p_ctrl->p_reg->USB_MAEV_REG;
    int_status &= p_ctrl->p_reg->USB_MAMSK_REG;
    uint32_t event;
    if (GET_BIT(int_status, USB_USB_MAEV_REG_USB_WARN))
    {
        r_usb_device_w_handle_fifo_warning(p_ctrl);
    }

    if (GET_BIT(int_status, USB_USB_MAEV_REG_USB_CH_EV))
    {
        /* Just clear interrupt */
        (void) p_ctrl->p_reg->USB_CHARGER_STAT_REG;
    }

    if (GET_BIT(int_status, USB_USB_MAEV_REG_USB_EP0_NAK))
    {
        r_usb_device_w_handle_ep0_nak(p_ctrl);
    }

    if (GET_BIT(int_status, USB_USB_MAEV_REG_USB_EP0_RX))
    {
        r_usb_device_w_handle_ep0_rx(p_ctrl);
    }

    if (GET_BIT(int_status, USB_USB_MAEV_REG_USB_EP0_TX))
    {
        r_usb_device_w_handle_ep0_tx(p_ctrl);
    }

    if (GET_BIT(int_status, USB_USB_MAEV_REG_USB_RX_EV))
    {
        r_usb_device_w_handle_rx_ev(p_ctrl);
    }

    if (GET_BIT(int_status, USB_USB_MAEV_REG_USB_NAK))
    {
        (void) p_ctrl->p_reg->USB_NAKEV_REG;
    }

    if (GET_BIT(int_status, USB_USB_MAEV_REG_USB_FRAME))
    {
        if (g_xfer_cfg.nfsr == USB_DEVICE_W_FUNCTIONAL_STATE_NFSR_NODE_RESET)
        {
            /*
             * During reset FRAME interrupt is enabled to periodically
             * check when reset state ends.
             * FRAME interrupt is generated every 1ms without host sending
             * actual SOF.
             */
            r_usb_device_w_event_queue_push(&usb_alt_event_queue, USB_STATE_TRANSITION_SET_RESET_STOP);
        }
        else if (g_xfer_cfg.nfsr == USB_DEVICE_W_FUNCTIONAL_STATE_NFSR_NODE_RESUME)
        {
            r_usb_device_w_event_queue_push(&usb_alt_event_queue, USB_STATE_TRANSITION_RESUME_COMPL);
        }
        else
        {
#if USBD_CFG_NOTIFY_SOF
            r_usb_device_w_event_sof(p_ctrl,
                                     (p_ctrl->p_reg->USB_FNH_REG_b.USB_FN_10_8 << 8) |
                                     p_ctrl->p_reg->USB_FNL_REG_b.USB_FN);
#else

            /*
             * FRAME interrupt was used to re-enable reset detection or remote
             * wakeup no need to keep it enabled when USBD_CFG_NOTIFY_SOF is off.
             */
            p_ctrl->p_reg->USB_MAMSK_REG &= ~USB_USB_MAMSK_REG_USB_M_FRAME_Msk;
#endif
        }
    }

    if (GET_BIT(int_status, USB_USB_MAEV_REG_USB_TX_EV))
    {
        r_usb_device_w_handle_tx_ev(p_ctrl);
    }

    if (GET_BIT(int_status, USB_USB_MAEV_REG_USB_ALT))
    {
        r_usb_device_w_handle_alt_ev(p_ctrl);
    }

    if (r_usb_device_w_event_queue_pop(&usb_alt_event_queue, &event))
    {
        state_node[current_state](p_ctrl, (usb_device_w_state_transition_events_t) event);
    }

    /* Clear pending IRQ to make sure it doesn't fire again after exiting */
    R_BSP_IrqStatusClear(irq);

    /* Restore context if RTOS is used */
    FSP_CONTEXT_RESTORE;
}
