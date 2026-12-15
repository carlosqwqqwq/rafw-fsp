/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/
#include "r_i3c_w.h"
#include "r_i3c_w_cfg.h"

#if (I3C_W_CFG_TRANSFER_API_SUPPORT == 1)
 #include "r_dmac_w_b.h"
#elif (I3C_W_CFG_TRANSFER_API_SUPPORT == 2)
 #include "r_dtc_w.h"
#endif

/***********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/

/* I3C device's internal state. */
typedef enum e_i3c_w_internal_state
{
    I3C_W_INTERNAL_STATE_DISABLED,
    I3C_W_INTERNAL_STATE_MASTER_IDLE,
    I3C_W_INTERNAL_STATE_MASTER_ENTDAA        = I3C_EVENT_ADDRESS_ASSIGNMENT_COMPLETE,
    I3C_W_INTERNAL_STATE_MASTER_WRITE         = I3C_EVENT_WRITE_COMPLETE,
    I3C_W_INTERNAL_STATE_MASTER_READ          = I3C_EVENT_READ_COMPLETE,
    I3C_W_INTERNAL_STATE_MASTER_SDA_WRITE     = I3C_EVENT_SDA_WRITE_COMPLETE,
    I3C_W_INTERNAL_STATE_MASTER_COMMAND_WRITE = I3C_EVENT_COMMAND_COMPLETE,
    I3C_W_INTERNAL_STATE_MASTER_COMMAND_READ  = (I3C_EVENT_COMMAND_COMPLETE | (0x80U)),
} i3c_w_internal_state_t;

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/
#define I3C_W_OPEN                                (('I' << 16U) | ('3' << 8U) | ('C' << 0U))

/* Definitions for Queue & FIFO thresholds. */
#define I3C_W_CMD_EMPTY_QUEUE_TL_0                (0U)
#define I3C_W_RESP_QUEUE_TL_1                     (0U)
#define I3C_W_RX_TX_FIFO_TL_1                     (0U)
#define I3C_W_RX_TX_FIFO_TL_4                     (1U)
#define I3C_W_RX_TX_FIFO_TL_8                     (2U)
#define I3C_W_RX_TX_FIFO_TL_32                    (4U)
#define I3C_W_TX_START_THLD_1                     (0U)
#define I3C_W_IBI_STATUS_QUEUE_TL_1               (0U)
#define I3C_W_IBI_DATA_QUEUE_TL_31                (31U)

/* Bitfield definitions for Transfer Command Descriptor fields. */
#define I3C_W_COMMAND_PORT_TOC_Pos                (30U)
#define I3C_W_COMMAND_PORT_TOC_Msk                (1U << I3C_W_COMMAND_PORT_TOC_Pos)
#define I3C_W_COMMAND_PORT_READ_TRANSFER_Pos      (28U)
#define I3C_W_COMMAND_PORT_READ_TRANSFER_Msk      (1U << I3C_W_COMMAND_PORT_READ_TRANSFER_Pos)
#define I3C_W_COMMAND_PORT_SDAP_Pos               (27U)
#define I3C_W_COMMAND_PORT_SDAP_Msk               (1U << I3C_W_COMMAND_PORT_SDAP_Pos)
#define I3C_W_COMMAND_PORT_ROC_Pos                (26U)
#define I3C_W_COMMAND_PORT_ROC_Msk                (1U << I3C_W_COMMAND_PORT_ROC_Pos)
#define I3C_W_COMMAND_PORT_SPEED_Pos              (21U)
#define I3C_W_COMMAND_PORT_SPEED_Msk              (0x7)
#define I3C_W_COMMAND_PORT_DEV_INDEX_Pos          (16U)
#define I3C_W_COMMAND_PORT_DEV_INDEX_Msk          (0x1F)
#define I3C_W_COMMAND_PORT_CP_Pos                 (15U)
#define I3C_W_COMMAND_PORT_CP_Msk                 (1U << I3C_W_COMMAND_PORT_CP_Pos)
#define I3C_W_COMMAND_PORT_CMD_Pos                (7U)
#define I3C_W_COMMAND_PORT_CMD_Msk                (0xFF)
#define I3C_W_COMMAND_PORT_TID_Pos                (3U)
#define I3C_W_COMMAND_PORT_TID_Msk                (0x7)

/* Bitfield definitions for Transfer Argument Descriptor fields. */
#define I3C_W_COMMAND_PORT_ARG_DATA_LEN_Pos       (16U)

/* Command Descriptor definitions for Address Assign Commands. */
#define I3C_W_COMMAND_PORT_DEV_COUNT_Pos          (21U)
#define I3C_W_COMMAND_PORT_DEV_COUNT_Msk          (0x1F)

/* Bitfield definitions for Short Data Argument fields. */
#define I3C_W_COMMAND_PORT_SDA_BYTE_STRB_1_Pos    (3U)
#define I3C_W_COMMAND_PORT_SDA_BYTE_STRB_1_Msk    (1U << I3C_W_COMMAND_PORT_SDA_BYTE_STRB_1_Pos)
#define I3C_W_COMMAND_PORT_SDA_BYTE_STRB_2_Pos    (4U)
#define I3C_W_COMMAND_PORT_SDA_BYTE_STRB_2_Msk    (1U << I3C_W_COMMAND_PORT_SDA_BYTE_STRB_2_Pos)
#define I3C_W_COMMAND_PORT_SDA_BYTE_STRB_3_Pos    (5U)
#define I3C_W_COMMAND_PORT_SDA_BYTE_STRB_3_Msk    (1U << I3C_W_COMMAND_PORT_SDA_BYTE_STRB_3_Pos)
#define I3C_W_COMMAND_PORT_SDA_BYTE_1_Pos         (8U)
#define I3C_W_COMMAND_PORT_SDA_BYTE_2_Pos         (16U)
#define I3C_W_COMMAND_PORT_SDA_BYTE_3_Pos         (24U)

/* Bitfield definitions for the Response Status Descriptor fields. */
#define I3C_W_RESP_TID_Pos                        (24U)
#define I3C_W_RESP_TID_Msk                        (0xF)
#define I3C_W_RESP_ERR_TYPE_Pos                   (28U)
#define I3C_W_RESP_ERR_TYPE_Msk                   (0xFU)
#define I3C_W_RESP_DATA_LEN_Pos                   (0U)
#define I3C_W_RESP_DATA_LEN_Msk                   (0xFFFF)

/* Bitfield definitions for IBI Status Descriptor fields. */
#define I3C_W_IBI_PORT_RNW_Pos                    (8U)
#define I3C_W_IBI_PORT_ID_Pos                     (9U)
#define I3C_W_IBI_PORT_STS_Pos                    (31U)
#define I3C_W_IBI_PORT_LAST_STS_Pos               (24U)
#define I3C_W_IBI_PORT_LAST_STS_Msk               (0x1000000)

/* Size (in bytes) of each location inside the Data Buffer. */
#define I3C_W_DATA_BUFFER_LOCATION_SIZE           (4)

/* Mask for enabling status update for all interrupt sources. */
#define I3C_W_INTR_STATUS_EN_ALL_MASK             (0x23f)

/* Mask for converting the internal state into an I3C event. */
#define I3C_W_INTERNAL_EVENT_MASK                 (0x7FU)

#if I3C_W_CFG_TRANSFER_API_SUPPORT

 #define I3C_W_RX_TRANSFER_SETTINGS               ((TRANSFER_MODE_NORMAL << TRANSFER_SETTINGS_MODE_BITS) |         \
                                                   (TRANSFER_SIZE_4_BYTE << TRANSFER_SETTINGS_SIZE_BITS) |         \
                                                   (TRANSFER_ADDR_MODE_FIXED << TRANSFER_SETTINGS_SRC_ADDR_BITS) | \
                                                   (TRANSFER_ADDR_MODE_INCREMENTED <<                              \
                                                    TRANSFER_SETTINGS_DEST_ADDR_BITS) |                            \
                                                   (TRANSFER_IRQ_END << TRANSFER_SETTINGS_IRQ_BITS))
 #define I3C_W_TX_TRANSFER_SETTINGS               ((TRANSFER_MODE_NORMAL << TRANSFER_SETTINGS_MODE_BITS) |               \
                                                   (TRANSFER_SIZE_4_BYTE << TRANSFER_SETTINGS_SIZE_BITS) |               \
                                                   (TRANSFER_ADDR_MODE_INCREMENTED << TRANSFER_SETTINGS_SRC_ADDR_BITS) | \
                                                   (TRANSFER_ADDR_MODE_FIXED << TRANSFER_SETTINGS_DEST_ADDR_BITS) |      \
                                                   (TRANSFER_IRQ_END << TRANSFER_SETTINGS_IRQ_BITS))

#endif

/***********************************************************************************************************************
 * Function Prototypes
 **********************************************************************************************************************/

/* ISR function prototypes. */
void i3c_w_generic_isr(void);
void i3c_w_dedicated_isr(void);

__STATIC_INLINE uint8_t  r_i3c_w_address_parity(uint8_t address);
__STATIC_INLINE uint32_t r_i3c_w_mask_response(uint32_t response, uint32_t mask, uint8_t pos);
static void              r_i3c_w_scl_timing_config(I3C_Type * i3c_base_reg, i3c_w_scl_config_t i3c_scl_cfg);
__STATIC_INLINE void     r_i3c_w_send_sda_argument(I3C_Type * i3c_base_reg, const uint8_t * out_buf, uint32_t len);
__STATIC_INLINE void     r_i3c_w_send_transfer_command(i3c_w_instance_ctrl_t * p_ctrl);
__STATIC_INLINE void     r_i3c_w_send_transfer_argument(I3C_Type * i3c_base_reg, uint32_t len);
static void              r_i3c_w_private_write_read_buf(i3c_w_instance_ctrl_t * p_ctrl);
static uint32_t          r_i3c_w_next_data_word_calculate(i3c_w_write_buffer_descriptor_t * p_buffer_descriptor);
static void              r_i3c_w_read_buffer_store(i3c_w_instance_ctrl_t * const    p_ctrl,
                                                   i3c_w_read_buffer_descriptor_t * p_buffer_descriptor,
                                                   uint32_t                         data_word,
                                                   uint32_t                         num_bytes,
                                                   i3c_event_t                      buffer_full_event);
__STATIC_INLINE void r_i3c_w_enable_irq_sources(I3C_Type * i3c_base_reg, IRQn_Type irqn, uint32_t irq_sources);
__STATIC_INLINE void r_i3c_w_call_callback(i3c_w_instance_ctrl_t * p_ctrl);
static void          r_i3c_w_isr_rx_read(i3c_w_instance_ctrl_t * p_ctrl);
static void          r_i3c_w_isr_tx_write(i3c_w_instance_ctrl_t * p_ctrl);
static void          r_i3c_w_isr_cmd_send(i3c_w_instance_ctrl_t * p_ctrl);
static void          r_i3c_w_isr_resp_get(i3c_w_instance_ctrl_t * p_ctrl);
static void          r_i3c_w_isr_ibi_handle(i3c_w_instance_ctrl_t * p_ctrl);
static void          r_i3c_w_isr_error_handle(i3c_w_instance_ctrl_t * p_ctrl, i3c_w_intr_source_t mask);
static void          r_i3c_w_master_error_recovery(I3C_Type             * i3c_base_reg,
                                                   uint32_t               error_response,
                                                   i3c_w_internal_state_t internal_state);

#if I3C_W_CFG_TRANSFER_API_SUPPORT
static fsp_err_t r_i3c_w_transfer_open(i3c_cfg_t const * const p_cfg);
static fsp_err_t r_i3c_w_transfer_configure(transfer_instance_t const * p_transfer, i3c_w_internal_state_t direction);

#endif

/***********************************************************************************************************************
 * Global Variables
 **********************************************************************************************************************/

/* I3C implementation of I3C API. */
const i3c_api_t g_i3c_on_i3c_w =
{
    .open                          = R_I3C_W_Open,
    .enable                        = R_I3C_W_Enable,
    .deviceCfgSet                  = R_I3C_W_DeviceCfgSet,
    .masterDeviceTableSet          = R_I3C_W_MasterDeviceTableSet,
    .slaveStatusSet                = R_I3C_W_SlaveStatusSet,
    .deviceSelect                  = R_I3C_W_DeviceSelect,
    .dynamicAddressAssignmentStart = R_I3C_W_DynamicAddressAssignmentStart,
    .commandSend                   = R_I3C_W_CommandSend,
    .write                         = R_I3C_W_Write,
    .read                          = R_I3C_W_Read,
    .ibiWrite                      = R_I3C_W_IbiWrite,
    .ibiRead                       = R_I3C_W_IbiRead,
    .close                         = R_I3C_W_Close,
};

/*******************************************************************************************************************//**
 * @addtogroup I3C_W
 * @{
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

/*******************************************************************************************************************//**
 * Configure an I3C instance. Implements @ref i3c_api_t::open.
 *
 * @retval FSP_SUCCESS                    Open successful.
 * @retval FSP_ERR_ASSERTION              An argument was invalid.
 * @retval FSP_ERR_INVALID_HW_CONDITION   Hardware is not properly initialized. PD_COM is down.
 * @retval FSP_ERR_INVALID_CHANNEL        Selected channel does not exist.
 * @retval FSP_ERR_ALREADY_OPEN           Open has already been called for this instance.
 * @retval FSP_ERR_UNSUPPORTED            A selected feature is not supported with the current configuration.
 **********************************************************************************************************************/
fsp_err_t R_I3C_W_Open (i3c_ctrl_t * const p_api_ctrl, i3c_cfg_t const * const p_cfg)
{
    i3c_w_instance_ctrl_t * p_ctrl = (i3c_w_instance_ctrl_t *) p_api_ctrl;

#if I3C_W_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_api_ctrl);
    FSP_ASSERT(NULL != p_cfg);
    FSP_ASSERT(NULL != p_cfg->p_callback);
    FSP_ASSERT(NULL != p_cfg->p_extend);
    FSP_ERROR_RETURN(CRG_TOP->SYS_STAT_REG_b.COM_IS_UP, FSP_ERR_INVALID_HW_CONDITION);
    FSP_ERROR_RETURN(I3C_W_OPEN != p_ctrl->open, FSP_ERR_ALREADY_OPEN);
    FSP_ERROR_RETURN(I3C_DEVICE_TYPE_SLAVE != p_cfg->device_type, FSP_ERR_UNSUPPORTED);
    FSP_ERROR_RETURN(BSP_FEATURE_I3C_NUM_CHANNELS > p_cfg->channel, FSP_ERR_INVALID_CHANNEL);

    i3c_w_extended_cfg_t const * p_extend = (i3c_w_extended_cfg_t const *) p_cfg->p_extend;
    FSP_ASSERT(0 <= p_extend->gen_irq);
#else
    i3c_w_extended_cfg_t const * p_extend = (i3c_w_extended_cfg_t const *) p_cfg->p_extend;
#endif

#if I3C_W_CFG_TRANSFER_API_SUPPORT

    /* Open the I3C transfer interface if available */
    fsp_err_t err = r_i3c_w_transfer_open(p_cfg);
    if (FSP_SUCCESS != err)
    {
        return err;
    }
#endif

    /* Initialize the internal state of the driver. */
    memset(p_ctrl, 0, sizeof(i3c_w_instance_ctrl_t));

    p_ctrl->open  = I3C_W_OPEN;
    p_ctrl->p_cfg = p_cfg;

    /* Get a pointer to the I3C registers for this channel. */
#if BSP_FEATURE_I3C_NUM_CHANNELS > 1
    p_ctrl->p_reg = (I3C_Type *) ((uint32_t) I3C0 + (p_cfg->channel * ((uint32_t) I3C1 - (uint32_t) I3C0)));
#else
    p_ctrl->p_reg = I3C;
#endif

    /* Enable Clock for I3C. */
    if (p_extend->select_divn)
    {
        CRG_COM->RESET_CLK_COM_REG = CRG_COM_RESET_CLK_COM_REG_I3C_CLK_SEL_Msk;

        CRG_COM->SET_CLK_COM_REG = CRG_COM_SET_CLK_COM_REG_I3C_ENABLE_Msk;
    }
    else
    {
        CRG_COM->SET_CLK_COM_REG = CRG_COM_SET_CLK_COM_REG_I3C_CLK_SEL_Msk | CRG_COM_SET_CLK_COM_REG_I3C_ENABLE_Msk;
    }

    /* Reset the I3C Peripheral so that it is in a known state during initialization. */
    p_ctrl->p_reg->I3C_RESET_CTRL_REG = I3C_I3C_RESET_CTRL_REG_SOFT_RST_Msk;

    /* The register will be cleared automatically upon reset completion. */
    FSP_HARDWARE_REGISTER_WAIT(p_ctrl->p_reg->I3C_RESET_CTRL_REG, 0U);

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Enable the I3C device.
 *
 * @retval FSP_SUCCESS                    Enable successful.
 * @retval FSP_ERR_ASSERTION              An argument was NULL.
 * @retval FSP_ERR_NOT_OPEN               This instance has not been opened yet.
 * @retval FSP_ERR_INVALID_MODE           This instance is already enabled.
 **********************************************************************************************************************/
fsp_err_t R_I3C_W_Enable (i3c_ctrl_t * const p_api_ctrl)
{
    i3c_w_instance_ctrl_t * p_ctrl = (i3c_w_instance_ctrl_t *) p_api_ctrl;

#if I3C_W_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_api_ctrl);
    FSP_ERROR_RETURN(I3C_W_OPEN == p_ctrl->open, FSP_ERR_NOT_OPEN);
    FSP_ERROR_RETURN(I3C_W_INTERNAL_STATE_DISABLED == p_ctrl->internal_state, FSP_ERR_INVALID_MODE);
#endif

    i3c_w_extended_cfg_t const * p_extend = (i3c_w_extended_cfg_t const *) p_ctrl->p_cfg->p_extend;

    /* Set the Initial State Idle. */
    p_ctrl->internal_state = I3C_W_INTERNAL_STATE_MASTER_IDLE;

    /* Configure SCL timings for I3C and I2C mode. */
    r_i3c_w_scl_timing_config(p_ctrl->p_reg, p_extend->scl_cfg);

    /* Set Command, Response & IBI Queue thresholds. */
    uint32_t queue_thld_reg_val = 0;
    FSP_REG_VAR_FIELD_SET(I3C,
                          I3C_QUEUE_THLD_CTRL_REG,
                          CMD_EMPTY_BUF_THLD,
                          queue_thld_reg_val,
                          I3C_W_CMD_EMPTY_QUEUE_TL_0);
    FSP_REG_VAR_FIELD_SET(I3C, I3C_QUEUE_THLD_CTRL_REG, RESP_BUF_THLD, queue_thld_reg_val, I3C_W_RESP_QUEUE_TL_1);
    FSP_REG_VAR_FIELD_SET(I3C, I3C_QUEUE_THLD_CTRL_REG, IBI_STATUS_THLD, queue_thld_reg_val,
                          I3C_W_IBI_STATUS_QUEUE_TL_1);
    FSP_REG_VAR_FIELD_SET(I3C, I3C_QUEUE_THLD_CTRL_REG, IBI_DATA_THLD, queue_thld_reg_val, I3C_W_IBI_DATA_QUEUE_TL_31);
    p_ctrl->p_reg->I3C_QUEUE_THLD_CTRL_REG = queue_thld_reg_val;

    /* Enable/Disable notification on SIR/HJ rejection. */
    uint32_t ibiq_ctrl_reg_val = 0;

    if (p_extend->ibi_control.notify_rejected_interrupt_requests)
    {
        ibiq_ctrl_reg_val |= I3C_I3C_IBI_QUEUE_CTRL_REG_NOTIFY_SIR_REJECTED_Msk;
    }

    if (p_extend->ibi_control.notify_rejected_hot_join_requests)
    {
        ibiq_ctrl_reg_val |= I3C_I3C_IBI_QUEUE_CTRL_REG_NOTIFY_HJ_REJECTED_Msk;
    }

    p_ctrl->p_reg->I3C_IBI_QUEUE_CTRL_REG = ibiq_ctrl_reg_val;

    /* Enable interrupt status update for all interrupt sources. */
    p_ctrl->p_reg->I3C_INTR_STATUS_EN_REG = I3C_W_INTR_STATUS_EN_ALL_MASK;

    /* Write Bus Free Condition Detection Register. */
    p_ctrl->p_reg->I3C_BUS_FREE_AVAIL_TIMING_REG = p_extend->bus_free_detection_time;

    /* Configure & enable the Generic interrupt only for IBI events. */
    R_BSP_IrqCfg(p_extend->gen_irq, p_extend->gen_ipl, p_ctrl);
    r_i3c_w_enable_irq_sources(p_ctrl->p_reg, p_extend->gen_irq, I3C_W_INT_IBI_THLD_STS);

    if (p_extend->txr_irq >= 0)
    {
        /* Configure and enable the TXR dedicated interrupt on NVIC. */
        R_BSP_IrqCfgEnable(p_extend->txr_irq, p_extend->ipl, p_ctrl);
    }

    /* Enable only the IBI threshold dedicated HW event. */
    p_ctrl->p_reg->I3C_MASK_REG = I3C_I3C_MASK_REG_IB_IRQ_MASK_Msk;

#if (I3C_W_CFG_TRANSFER_API_SUPPORT == 2)
    if (NULL != p_ctrl->p_cfg->p_transfer_rx)
    {
        R_BSP_IrqCfgEnable(p_extend->rx_irq, p_extend->ipl, p_ctrl);
    }

    if (NULL != p_ctrl->p_cfg->p_transfer_tx)
    {
        /* If DTC is used, configure TX FIFO threshold to "completely empty" and TX start threshold to 1 entry. */
        uint32_t data_buf_thld_val = 0;
        FSP_REG_VAR_FIELD_SET(I3C,
                              I3C_DATA_BUFFER_THLD_CTRL_REG,
                              TX_START_THLD,
                              data_buf_thld_val,
                              I3C_W_TX_START_THLD_1);
        FSP_REG_VAR_FIELD_SET(I3C,
                              I3C_DATA_BUFFER_THLD_CTRL_REG,
                              TX_EMPTY_BUF_THLD,
                              data_buf_thld_val,
                              I3C_W_RX_TX_FIFO_TL_32);
        p_ctrl->p_reg->I3C_DATA_BUFFER_THLD_CTRL_REG = data_buf_thld_val;

        R_BSP_IrqCfgEnable(p_extend->tx_irq, p_extend->ipl, p_ctrl);
    }
#endif

    uint32_t dev_ctrl_reg_val = 0;

#if (I3C_W_CFG_TRANSFER_API_SUPPORT == 1)

    /* Enable the DMA Handshake Interface */
    dev_ctrl_reg_val |= I3C_I3C_DEVICE_CTRL_REG_DMA_ENABLE_I3C_Msk;
#endif

    /* Include I3C Broadcast Address (0x7E) for private transfers. */
    if (p_extend->iba)
    {
        dev_ctrl_reg_val |= I3C_I3C_DEVICE_CTRL_REG_IBA_INCLUDE_Msk;
    }

    /* Set Hot-Join Ack/Nack Control in I3C Device Control Register. */
    if (!p_extend->ibi_control.hot_join_acknowledge)
    {
        dev_ctrl_reg_val |= I3C_I3C_DEVICE_CTRL_REG_HOT_JOIN_CTRL_Msk;
    }

    /* Enable the I3C Bus. */
    dev_ctrl_reg_val |= I3C_I3C_DEVICE_CTRL_REG_I3C_EN_Msk;

    p_ctrl->p_reg->I3C_DEVICE_CTRL_REG = dev_ctrl_reg_val;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Set the configuration for this device.
 *
 * @retval FSP_SUCCESS                    Device configured successfully.
 * @retval FSP_ERR_ASSERTION              An argument was NULL.
 * @retval FSP_ERR_NOT_OPEN               This instance has not been opened yet.
 **********************************************************************************************************************/
fsp_err_t R_I3C_W_DeviceCfgSet (i3c_ctrl_t * const p_api_ctrl, i3c_device_cfg_t const * const p_device_cfg)
{
    i3c_w_instance_ctrl_t * p_ctrl = (i3c_w_instance_ctrl_t *) p_api_ctrl;

#if I3C_W_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_api_ctrl);
    FSP_ERROR_RETURN(I3C_W_OPEN == p_ctrl->open, FSP_ERR_NOT_OPEN);
    FSP_ASSERT(NULL != p_device_cfg);
#endif

    /* Configure the master dynamic address and set it to valid. */
    uint32_t msdvad = (uint32_t) p_device_cfg->dynamic_address << I3C_I3C_DEVICE_ADDR_REG_DYNAMIC_ADDR_Pos;
    msdvad |= I3C_I3C_DEVICE_ADDR_REG_DYNAMIC_ADDR_VALID_Msk;
    p_ctrl->p_reg->I3C_DEVICE_ADDR_REG = msdvad;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Configure an entry in the master device table. This function is called in master mode in order to configure
 * the devices on the I3C bus.
 *
 * @retval FSP_SUCCESS                    Device Table setting successful.
 * @retval FSP_ERR_ASSERTION              An argument was NULL.
 * @retval FSP_ERR_NOT_OPEN               This instance has not been opened yet.
 * @retval FSP_ERR_UNSUPPORTED            Mastership requests must be rejected as slave support is disabled.
 **********************************************************************************************************************/
fsp_err_t R_I3C_W_MasterDeviceTableSet (i3c_ctrl_t * const                   p_api_ctrl,
                                        uint32_t                             device_index,
                                        i3c_device_table_cfg_t const * const p_device_table_cfg)
{
#if I3C_W_CFG_PARAM_CHECKING_ENABLE
    i3c_w_instance_ctrl_t * p_ctrl = (i3c_w_instance_ctrl_t *) p_api_ctrl;
    FSP_ASSERT(NULL != p_api_ctrl);
    FSP_ERROR_RETURN(I3C_W_OPEN == p_ctrl->open, FSP_ERR_NOT_OPEN);
    FSP_ASSERT(NULL != p_device_table_cfg);
    FSP_ASSERT(BSP_FEATURE_I3C_MAX_DEV_COUNT > device_index);
#else
    FSP_PARAMETER_NOT_USED(p_api_ctrl);
#endif

    /* The driver does not support accepting mastership requests. */
    FSP_ERROR_RETURN(!p_device_table_cfg->master_request_accept, FSP_ERR_UNSUPPORTED);

    /* Configure Device Address Table for the given device. */
    volatile uint32_t * i3c_dev_addr_table_loc_x_reg;
    uint32_t            dev_addr_table_val;

    /* Look up I3C_DEV_ADDR_TABLE_LOCX_REG address. */
    i3c_dev_addr_table_loc_x_reg =
        FSP_REG_ADDR_GET_INDEXED(I3C, I3C_DEV_ADDR_TABLE1_LOC1_REG, 4, (uint8_t) (device_index));
    dev_addr_table_val = *i3c_dev_addr_table_loc_x_reg;

    /*
     * Set static address and dynamic address, whether the master will accept this slave's interrupt requests or not
     * and if IBI data payload is accepted.
     */
    dev_addr_table_val &=
        ~(I3C_I3C_DEV_ADDR_TABLE1_LOC1_REG_STATIC_ADDRESS_Msk | I3C_I3C_DEV_ADDR_TABLE1_LOC1_REG_DEV_DYNAMIC_ADDR_Msk |
          I3C_I3C_DEV_ADDR_TABLE1_LOC1_REG_IBI_WITH_DATA_Msk | I3C_I3C_DEV_ADDR_TABLE1_LOC1_REG_SIR_REJECT_Msk);
    dev_addr_table_val |=
        ((p_device_table_cfg->static_address) & I3C_I3C_DEV_ADDR_TABLE1_LOC1_REG_STATIC_ADDRESS_Msk);
    dev_addr_table_val |=
        (((uint32_t) r_i3c_w_address_parity(p_device_table_cfg->dynamic_address) <<
            I3C_I3C_DEV_ADDR_TABLE1_LOC1_REG_DEV_DYNAMIC_ADDR_Pos) &
         I3C_I3C_DEV_ADDR_TABLE1_LOC1_REG_DEV_DYNAMIC_ADDR_Msk);
    dev_addr_table_val |=
        (((uint32_t) p_device_table_cfg->ibi_payload <<
            I3C_I3C_DEV_ADDR_TABLE1_LOC1_REG_IBI_WITH_DATA_Pos) & I3C_I3C_DEV_ADDR_TABLE1_LOC1_REG_IBI_WITH_DATA_Msk);
    dev_addr_table_val |=
        ((uint32_t) (!p_device_table_cfg->ibi_accept <<
                     I3C_I3C_DEV_ADDR_TABLE1_LOC1_REG_SIR_REJECT_Pos) &
         I3C_I3C_DEV_ADDR_TABLE1_LOC1_REG_SIR_REJECT_Msk);

    /* Mastership requests must be rejected as slave support is disabled. */
    dev_addr_table_val |= I3C_I3C_DEV_ADDR_TABLE1_LOC1_REG_MR_REJECT_Msk;

    /* Set slave type. */
    if (I3C_DEVICE_PROTOCOL_I2C == p_device_table_cfg->device_protocol)
    {
        dev_addr_table_val |= I3C_I3C_DEV_ADDR_TABLE1_LOC1_REG_DEVICE_Msk;
    }
    else
    {
        dev_addr_table_val &= ~I3C_I3C_DEV_ADDR_TABLE1_LOC1_REG_DEVICE_Msk;
    }

    /* Set I3C_DEV_ADDR_TABLE_LOCX_REG with provided settings. */
    *i3c_dev_addr_table_loc_x_reg = dev_addr_table_val;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Set the status returned to the master in response to a GETSTATUS command.
 *
 * @retval FSP_ERR_UNSUPPORTED            The device cannot be configured as a slave device.
 **********************************************************************************************************************/
fsp_err_t R_I3C_W_SlaveStatusSet (i3c_ctrl_t * const p_api_ctrl, i3c_device_status_t status)
{
    FSP_PARAMETER_NOT_USED(p_api_ctrl);
    FSP_PARAMETER_NOT_USED(status);

    return FSP_ERR_UNSUPPORTED;
}

/*******************************************************************************************************************//**
 * In master mode, select the device for the next transfer.
 *
 * @retval FSP_SUCCESS                    Device successfully selected.
 * @retval FSP_ERR_ASSERTION              An argument was NULL.
 * @retval FSP_ERR_NOT_OPEN               This instance has not been opened yet.
 * @retval FSP_ERR_INVALID_MODE           This operation is prohibited in slave mode.
 **********************************************************************************************************************/
fsp_err_t R_I3C_W_DeviceSelect (i3c_ctrl_t * const p_api_ctrl, uint32_t device_index, uint32_t bitrate_mode)
{
    i3c_w_instance_ctrl_t * p_ctrl = (i3c_w_instance_ctrl_t *) p_api_ctrl;

#if I3C_W_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_api_ctrl);
    FSP_ERROR_RETURN(I3C_W_OPEN == p_ctrl->open, FSP_ERR_NOT_OPEN);
    FSP_ASSERT((I3C_W_BITRATE_MODE_SDR4_I3C >= bitrate_mode) || (I3C_W_BITRATE_MODE_FAST_MODE_I3C == bitrate_mode));
    FSP_ERROR_RETURN(I3C_W_INTERNAL_STATE_DISABLED != p_ctrl->internal_state, FSP_ERR_INVALID_MODE);
    FSP_ASSERT(BSP_FEATURE_I3C_MAX_DEV_COUNT > device_index);
#endif

    p_ctrl->device_index        = device_index;
    p_ctrl->device_bitrate_mode = (i3c_w_bitrate_mode_t) bitrate_mode;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Start the Dynamic Address Assignment Process. Implements @ref i3c_api_t::dynamicAddressAssignmentStart.
 *
 * @retval FSP_SUCCESS                    Dynamic Address Assignment successful.
 * @retval FSP_ERR_ASSERTION              An argument was NULL or invalid.
 * @retval FSP_ERR_NOT_OPEN               This instance has not been opened yet.
 * @retval FSP_ERR_INVALID_MODE           This operation is prohibited in slave mode.
 * @retval FSP_ERR_IN_USE                 The operation could not be completed because the driver is busy.
 **********************************************************************************************************************/
fsp_err_t R_I3C_W_DynamicAddressAssignmentStart (i3c_ctrl_t * const            p_api_ctrl,
                                                 i3c_address_assignment_mode_t address_assignment_mode,
                                                 uint32_t                      starting_device_index,
                                                 uint32_t                      device_count)
{
    i3c_w_instance_ctrl_t      * p_ctrl   = (i3c_w_instance_ctrl_t *) p_api_ctrl;
    i3c_w_extended_cfg_t const * p_extend = (i3c_w_extended_cfg_t const *) p_ctrl->p_cfg->p_extend;

#if I3C_W_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_api_ctrl);
    FSP_ERROR_RETURN(I3C_W_OPEN == p_ctrl->open, FSP_ERR_NOT_OPEN);
    FSP_ERROR_RETURN(I3C_W_INTERNAL_STATE_DISABLED != p_ctrl->internal_state, FSP_ERR_INVALID_MODE);

    FSP_ASSERT(BSP_FEATURE_I3C_MAX_DEV_COUNT > starting_device_index);

    /* The device count must be less than the remaining devices in the device table. */
    FSP_ASSERT(BSP_FEATURE_I3C_MAX_DEV_COUNT > device_count + starting_device_index);
#endif

    /* Ensure that driver is in the idle state. */
    FSP_ERROR_RETURN(I3C_W_INTERNAL_STATE_MASTER_IDLE == p_ctrl->internal_state, FSP_ERR_IN_USE);

    /* Set the master's state for ENTDAA and initialize transfer response. */
    p_ctrl->internal_state        = I3C_W_INTERNAL_STATE_MASTER_ENTDAA;
    p_ctrl->cmd_response.response = 0;
    p_ctrl->cmd_response.valid    = false;

    /* Enable required interrupt sources. */
    uint32_t irq_sources = I3C_W_INT_RESP_READY_STS | I3C_W_INT_TRANSFER_ERR_STS | I3C_W_INT_TRANSFER_ABORT_STS;

    r_i3c_w_enable_irq_sources(p_ctrl->p_reg, p_extend->gen_irq, irq_sources);

    /* Setup the command descriptor to start the ENTDAA command starting at the selected device index. */
    uint32_t command_descriptor = 0;
    command_descriptor |= I3C_W_COMMAND_ATTR_ADDR_ASSGN_CMD;
    command_descriptor |= I3C_EVENT_ADDRESS_ASSIGNMENT_COMPLETE << I3C_W_COMMAND_PORT_TID_Pos;
    command_descriptor |= (uint32_t) ((address_assignment_mode) & I3C_W_COMMAND_PORT_CMD_Msk) <<
                          I3C_W_COMMAND_PORT_CMD_Pos;
    command_descriptor |= ((starting_device_index) & I3C_W_COMMAND_PORT_DEV_INDEX_Msk) <<
                          I3C_W_COMMAND_PORT_DEV_INDEX_Pos;
    command_descriptor |= ((device_count) & I3C_W_COMMAND_PORT_DEV_COUNT_Msk) << I3C_W_COMMAND_PORT_DEV_COUNT_Pos;
    command_descriptor |= I3C_W_COMMAND_PORT_ROC_Msk;
    command_descriptor |= I3C_W_COMMAND_PORT_TOC_Msk;

    /* Program I3C Transfer Command. */
    p_ctrl->p_reg->I3C_COMMAND_QUEUE_PORT_REG = command_descriptor;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Send a broadcast or direct command to slave devices on the bus. Implements @ref i3c_api_t::commandSend.
 *
 * @retval FSP_SUCCESS                    Command Send successful.
 * @retval FSP_ERR_ASSERTION              An argument was NULL.
 * @retval FSP_ERR_NOT_OPEN               This instance has not been opened yet.
 * @retval FSP_ERR_IN_USE                 The operation could not be completed because the driver is busy.
 * @retval FSP_ERR_INVALID_MODE           This driver is not in master mode.
 * @retval FSP_ERR_INVALID_ALIGNMENT      The buffer must be aligned to 4 bytes. If it is a read operation, the length
 *                                        also be a multiple of 4 bytes.
 * @retval FSP_ERR_UNSUPPORTED            Mastership requests must be rejected as slave support is disabled.
 **********************************************************************************************************************/
fsp_err_t R_I3C_W_CommandSend (i3c_ctrl_t * const                     p_api_ctrl,
                               i3c_command_descriptor_t const * const p_command_descriptor)
{
    i3c_w_instance_ctrl_t      * p_ctrl   = (i3c_w_instance_ctrl_t *) p_api_ctrl;
    i3c_w_extended_cfg_t const * p_extend = (i3c_w_extended_cfg_t const *) p_ctrl->p_cfg->p_extend;

#if I3C_W_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_api_ctrl);
    FSP_ERROR_RETURN(I3C_W_OPEN == p_ctrl->open, FSP_ERR_NOT_OPEN);
    FSP_ASSERT(NULL != p_command_descriptor);
    if (p_command_descriptor->length > 0)
    {
        FSP_ASSERT(NULL != p_command_descriptor->p_buffer);
    }

    FSP_ERROR_RETURN(I3C_W_INTERNAL_STATE_DISABLED != p_ctrl->internal_state, FSP_ERR_INVALID_MODE);

 #if !I3C_W_CFG_UNALIGNED_BUFFER_SUPPORT

    /* Verify that the buffer is aligned to 4 bytes. */
    FSP_ERROR_RETURN(0U == ((uint32_t) p_command_descriptor->p_buffer & 0x03U), FSP_ERR_INVALID_ALIGNMENT);
 #endif
#endif

    /* The driver does not currently support relinquishing mastership to secondary masters. */
    FSP_ERROR_RETURN(I3C_CCC_DIRECT_GETACCMST != p_command_descriptor->command_code, FSP_ERR_UNSUPPORTED);

    /* Ensure that driver is in the idle state. */
    FSP_ERROR_RETURN(I3C_W_INTERNAL_STATE_MASTER_IDLE == p_ctrl->internal_state, FSP_ERR_IN_USE);

    /* Save the current command code. */
    p_ctrl->current_command_code = p_command_descriptor->command_code;

    /* Initialize transfer response. */
    p_ctrl->cmd_response.response = 0;
    p_ctrl->cmd_response.valid    = false;

    i3c_w_read_buffer_descriptor_t * p_transfer_descriptor;

    uint32_t ccc_command = 0;

    if (p_command_descriptor->rnw)
    {
        /* If this is a read transfer, update the read buffer descriptor. */
        p_transfer_descriptor = &p_ctrl->read_buffer_descriptor;
        p_transfer_descriptor->read_request_issued = false;

        /* Update the Master's state. */
        p_ctrl->internal_state = I3C_W_INTERNAL_STATE_MASTER_COMMAND_READ;

        /* Configure the CCC command as Read command. */
        ccc_command |= I3C_W_COMMAND_PORT_READ_TRANSFER_Msk;
    }
    else
    {
        /* If this is a write transfer, update the write buffer descriptor. */
        p_transfer_descriptor = (i3c_w_read_buffer_descriptor_t *) &p_ctrl->write_buffer_descriptor;

        /* Update the Master's state. */
        p_ctrl->internal_state = I3C_W_INTERNAL_STATE_MASTER_COMMAND_WRITE;
    }

    /* Update the buffer descriptor with the buffer provided in the command descriptor. */
    p_transfer_descriptor->p_buffer    = p_command_descriptor->p_buffer;
    p_transfer_descriptor->count       = 0;
    p_transfer_descriptor->buffer_size = p_command_descriptor->length;

    if ((p_command_descriptor->length > 0) && (p_command_descriptor->length <= I3C_W_SDA_MAX_SIZE) &&
        !(p_command_descriptor->rnw))
    {
        /* Configure the CCC command as SDA Write command. */
        ccc_command |= I3C_W_COMMAND_PORT_SDAP_Msk;

        /* Send Short Data Argument. */
        r_i3c_w_send_sda_argument(p_ctrl->p_reg, p_command_descriptor->p_buffer, p_command_descriptor->length);
    }
    else if (p_command_descriptor->length > 0)
    {
        /* Send Transfer Argument. */
        r_i3c_w_send_transfer_argument(p_ctrl->p_reg, p_command_descriptor->length);
    }

    /* Calculate the command descriptor. */
    ccc_command |= I3C_W_COMMAND_ATTR_CMD |
                   (I3C_EVENT_COMMAND_COMPLETE << I3C_W_COMMAND_PORT_TID_Pos) |
                   ((uint32_t) ((p_command_descriptor->command_code) & I3C_W_COMMAND_PORT_CMD_Msk) <<
                    I3C_W_COMMAND_PORT_CMD_Pos) |
                   I3C_W_COMMAND_PORT_CP_Msk |
                   (((p_ctrl->device_index) & I3C_W_COMMAND_PORT_DEV_INDEX_Msk) << I3C_W_COMMAND_PORT_DEV_INDEX_Pos) |
                   I3C_W_COMMAND_PORT_ROC_Msk;

    /* Add condition (STOP or RESTART) for transfer completion. */
    if (!p_command_descriptor->restart)
    {
        ccc_command |= I3C_W_COMMAND_PORT_TOC_Msk;
    }

    /* Program I3C Transfer Command. */
    p_ctrl->p_reg->I3C_COMMAND_QUEUE_PORT_REG = ccc_command;

    if (p_command_descriptor->rnw)
    {
        /* Set RX FIFO threshold level. */
        p_ctrl->p_reg->I3C_DATA_BUFFER_THLD_CTRL_REG_b.RX_BUF_THLD = I3C_W_RX_TX_FIFO_TL_1;

        /* Enable required interrupt sources. */
        uint32_t irq_sources = I3C_W_INT_RX_THLD_STS | I3C_W_INT_RESP_READY_STS |
                               I3C_W_INT_TRANSFER_ERR_STS | I3C_W_INT_TRANSFER_ABORT_STS;

        r_i3c_w_enable_irq_sources(p_ctrl->p_reg, p_extend->gen_irq, irq_sources);
    }
    else if (p_command_descriptor->length > I3C_W_SDA_MAX_SIZE)
    {
        /* Enable required interrupt sources. */
        uint32_t irq_sources = I3C_W_INT_TX_THLD_STS | I3C_W_INT_RESP_READY_STS |
                               I3C_W_INT_TRANSFER_ERR_STS | I3C_W_INT_TRANSFER_ABORT_STS;

        r_i3c_w_enable_irq_sources(p_ctrl->p_reg, p_extend->gen_irq, irq_sources);
    }

    if (!p_command_descriptor->restart && (false == p_ctrl->cmd_response.valid))
    {
        /* Enable required interrupt sources. */
        uint32_t irq_sources = I3C_W_INT_RESP_READY_STS | I3C_W_INT_TRANSFER_ERR_STS | I3C_W_INT_TRANSFER_ABORT_STS;

        r_i3c_w_enable_irq_sources(p_ctrl->p_reg, p_extend->gen_irq, irq_sources);
    }
    else
    {
        /* Update the Master's state. */
        p_ctrl->internal_state = I3C_W_INTERNAL_STATE_MASTER_IDLE;
    }

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Set the write buffer for the transfer. In master mode, start the transfer. When the transfer is completed send a
 * stop condition or a repeated-start. Implements @ref i3c_api_t::write.
 *
 * @retval FSP_SUCCESS                    Write successful.
 * @retval FSP_ERR_ASSERTION              An argument was NULL.
 * @retval FSP_ERR_NOT_OPEN               This instance has not been opened yet.
 * @retval FSP_ERR_IN_USE                 The operation could not be completed because the driver is busy.
 * @retval FSP_ERR_INVALID_MODE           This driver is disabled.
 * @retval FSP_ERR_INVALID_ALIGNMENT      The buffer must be aligned to 4 bytes.
 * @retval FSP_ERR_INVALID_SIZE           Provided number of bytes exceed DTC/DMAC maximum transfer length
 *                                        (=262138 for 4-byte transfers).
 **********************************************************************************************************************/
fsp_err_t R_I3C_W_Write (i3c_ctrl_t * const p_api_ctrl, uint8_t const * const p_data, uint32_t length, bool restart)
{
    i3c_w_instance_ctrl_t * p_ctrl = (i3c_w_instance_ctrl_t *) p_api_ctrl;

#if I3C_W_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_api_ctrl);
    FSP_ERROR_RETURN(I3C_W_OPEN == p_ctrl->open, FSP_ERR_NOT_OPEN);
    FSP_ASSERT(NULL != p_data);
    FSP_ERROR_RETURN(I3C_W_INTERNAL_STATE_DISABLED != p_ctrl->internal_state, FSP_ERR_INVALID_MODE);
 #if !I3C_W_CFG_UNALIGNED_BUFFER_SUPPORT

    /* Verify that the buffer is aligned to 4 bytes. */
    FSP_ERROR_RETURN((0U == ((uint32_t) p_data & 0x03U) || length <= I3C_W_SDA_MAX_SIZE), FSP_ERR_INVALID_ALIGNMENT);
 #endif
 #if I3C_W_CFG_TRANSFER_API_SUPPORT
    FSP_ERROR_RETURN(((length + 3) >> 2) <= UINT16_MAX, FSP_ERR_INVALID_SIZE);
 #endif
#endif

    /* Ensure that driver is in the idle state. */
    FSP_ERROR_RETURN(I3C_W_INTERNAL_STATE_MASTER_IDLE == p_ctrl->internal_state, FSP_ERR_IN_USE);

    /* Set the internal transfer state for a write transfer. */
    p_ctrl->restart = restart;
    p_ctrl->write_buffer_descriptor.count       = 0;
    p_ctrl->write_buffer_descriptor.buffer_size = length;
    p_ctrl->write_buffer_descriptor.p_buffer    = (uint8_t *) p_data;

    if (I3C_W_INTERNAL_STATE_MASTER_IDLE == p_ctrl->internal_state)
    {
        if (length <= I3C_W_SDA_MAX_SIZE)
        {
            /* Update the Master's state & initialize a private SDA write transfer. */
            p_ctrl->internal_state = I3C_W_INTERNAL_STATE_MASTER_SDA_WRITE;
        }
        else
        {
            /* Update the Master's state & initialize a private write transfer. */
            p_ctrl->internal_state = I3C_W_INTERNAL_STATE_MASTER_WRITE;
        }

        r_i3c_w_private_write_read_buf(p_ctrl);
    }

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Set the read buffer for the transfer. In master mode, start the transfer. When the transfer is completed send a
 * stop condition or a repeated-start. Implements @ref i3c_api_t::read.
 *
 * @retval FSP_SUCCESS                    Read successful.
 * @retval FSP_ERR_ASSERTION              An argument was NULL.
 * @retval FSP_ERR_NOT_OPEN               This instance has not been opened yet.
 * @retval FSP_ERR_IN_USE                 The operation could not be completed because the driver is busy.
 * @retval FSP_ERR_INVALID_MODE           This driver is disabled.
 * @retval FSP_ERR_INVALID_ALIGNMENT      The buffer must be aligned to 4 bytes.
 * @retval FSP_ERR_INVALID_SIZE           Provided number of bytes exceed DTC/DMAC maximum transfer length
 *                                        (=262138 for 4-byte transfers).
 **********************************************************************************************************************/
fsp_err_t R_I3C_W_Read (i3c_ctrl_t * const p_api_ctrl, uint8_t * const p_data, uint32_t length, bool restart)
{
    i3c_w_instance_ctrl_t * p_ctrl = (i3c_w_instance_ctrl_t *) p_api_ctrl;

#if I3C_W_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_api_ctrl);
    FSP_ERROR_RETURN(I3C_W_OPEN == p_ctrl->open, FSP_ERR_NOT_OPEN);
    FSP_ASSERT(NULL != p_data);
    FSP_ERROR_RETURN(I3C_W_INTERNAL_STATE_DISABLED != p_ctrl->internal_state, FSP_ERR_INVALID_MODE);
 #if !I3C_W_CFG_UNALIGNED_BUFFER_SUPPORT

    /* The buffer must be 4 byte aligned. */
    FSP_ERROR_RETURN(0U == ((uint32_t) p_data & 0x03U), FSP_ERR_INVALID_ALIGNMENT);
 #endif
 #if I3C_W_CFG_TRANSFER_API_SUPPORT
    FSP_ERROR_RETURN(((length + 3) >> 2) <= UINT16_MAX, FSP_ERR_INVALID_SIZE);
 #endif
#endif

    /* In master mode, ensure that driver is in the idle state. */
    FSP_ERROR_RETURN(I3C_W_INTERNAL_STATE_MASTER_IDLE == p_ctrl->internal_state, FSP_ERR_IN_USE);

    /* Set the internal transfer state for a read transfer. */
    p_ctrl->restart = restart;
    p_ctrl->read_buffer_descriptor.count               = 0;
    p_ctrl->read_buffer_descriptor.buffer_size         = length;
    p_ctrl->read_buffer_descriptor.p_buffer            = p_data;
    p_ctrl->read_buffer_descriptor.read_request_issued = false;

    if (I3C_W_INTERNAL_STATE_MASTER_IDLE == p_ctrl->internal_state)
    {
        /* Update the Master's state & initialize a private read transfer. */
        p_ctrl->internal_state = I3C_W_INTERNAL_STATE_MASTER_READ;
        r_i3c_w_private_write_read_buf(p_ctrl);
    }

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Initiate an IBI write operation (This function is only used in slave mode).
 *
 * @retval FSP_ERR_UNSUPPORTED            The device cannot be configured as a slave device.
 **********************************************************************************************************************/
fsp_err_t R_I3C_W_IbiWrite (i3c_ctrl_t * const    p_api_ctrl,
                            i3c_ibi_type_t        ibi_type,
                            uint8_t const * const p_data,
                            uint32_t              length)
{
    FSP_PARAMETER_NOT_USED(p_api_ctrl);
    FSP_PARAMETER_NOT_USED(ibi_type);
    FSP_PARAMETER_NOT_USED(p_data);
    FSP_PARAMETER_NOT_USED(length);

    return FSP_ERR_UNSUPPORTED;
}

/*******************************************************************************************************************//**
 * Set the read buffer for storing received IBI data (This function is only used in master mode).
 *
 * @retval FSP_SUCCESS                    Ibi Read successful.
 * @retval FSP_ERR_ASSERTION              An argument was NULL.
 * @retval FSP_ERR_NOT_OPEN               This instance has not been opened yet.
 * @retval FSP_ERR_INVALID_ALIGNMENT      The buffer must be aligned to 4 bytes and the length must be a multiple of
 *                                        4 bytes.
 **********************************************************************************************************************/
fsp_err_t R_I3C_W_IbiRead (i3c_ctrl_t * const p_api_ctrl, uint8_t * const p_data, uint32_t length)
{
    i3c_w_instance_ctrl_t * p_ctrl = (i3c_w_instance_ctrl_t *) p_api_ctrl;

#if I3C_W_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_api_ctrl);
    FSP_ERROR_RETURN(I3C_W_OPEN == p_ctrl->open, FSP_ERR_NOT_OPEN);
    FSP_ASSERT(NULL != p_data);
    FSP_ASSERT(0 != length);

 #if !I3C_W_CFG_UNALIGNED_BUFFER_SUPPORT

    /* The buffer must be 4 byte aligned. */
    FSP_ERROR_RETURN(0U == ((uint32_t) p_data & 0x03U), FSP_ERR_INVALID_ALIGNMENT);

    /* The buffer size must be a multiple of 4 bytes. */
    FSP_ERROR_RETURN(0U == (length & 0x03U), FSP_ERR_INVALID_ALIGNMENT);
 #endif
#endif

    i3c_w_extended_cfg_t const * p_extend = (i3c_w_extended_cfg_t const *) p_ctrl->p_cfg->p_extend;

    /* Disable the IBI Buffer Full IRQ in order to ensure that updating the IBI buffer state is not interrupted. */
    R_BSP_IrqDisable(p_extend->gen_irq);

    p_ctrl->ibi_buffer_descriptor.p_buffer            = p_data;
    p_ctrl->ibi_buffer_descriptor.count               = 0;
    p_ctrl->ibi_buffer_descriptor.buffer_size         = length;
    p_ctrl->ibi_buffer_descriptor.read_request_issued = false;

    R_BSP_IrqEnableNoClear(p_extend->gen_irq);

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Close the I3C instance. Implements @ref i3c_api_t::close.
 *
 * @retval FSP_SUCCESS                    Open successful.
 * @retval FSP_ERR_ASSERTION              An argument was NULL.
 * @retval FSP_ERR_NOT_OPEN               This instance has not been opened yet.
 **********************************************************************************************************************/
fsp_err_t R_I3C_W_Close (i3c_ctrl_t * const p_api_ctrl)
{
    i3c_w_instance_ctrl_t * p_ctrl = (i3c_w_instance_ctrl_t *) p_api_ctrl;

#if I3C_W_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_api_ctrl);
    FSP_ERROR_RETURN(I3C_W_OPEN == p_ctrl->open, FSP_ERR_NOT_OPEN);
#endif

    i3c_w_extended_cfg_t const * p_extend = (i3c_w_extended_cfg_t const *) p_ctrl->p_cfg->p_extend;

    /* Disable IRQs. */
    p_ctrl->p_reg->I3C_INTR_SIGNAL_EN_REG = 0;
    p_ctrl->p_reg->I3C_INTR_STATUS_EN_REG = 0;
    R_BSP_IrqDisable(p_extend->gen_irq);
    if (p_extend->txr_irq >= 0)
    {
        R_BSP_IrqDisable(p_extend->txr_irq);
    }

#if I3C_W_CFG_TRANSFER_API_SUPPORT

    /* Close the handles for the transfer interfaces */
    if (NULL != p_ctrl->p_cfg->p_transfer_rx)
    {
        p_ctrl->p_cfg->p_transfer_rx->p_api->close(p_ctrl->p_cfg->p_transfer_rx->p_ctrl);
    }

    if (NULL != p_ctrl->p_cfg->p_transfer_tx)
    {
        p_ctrl->p_cfg->p_transfer_tx->p_api->close(p_ctrl->p_cfg->p_transfer_tx->p_ctrl);
    }
#endif

    /* Reset the I3C Peripheral so that it is in a known state. */
    p_ctrl->p_reg->I3C_RESET_CTRL_REG = I3C_I3C_RESET_CTRL_REG_SOFT_RST_Msk;

    /* The register will be cleared automatically upon reset completion. */
    FSP_HARDWARE_REGISTER_WAIT(p_ctrl->p_reg->I3C_RESET_CTRL_REG, 0U);

    /* Disable Clock for I3C. */
    CRG_COM->RESET_CLK_COM_REG = CRG_COM_RESET_CLK_COM_REG_I3C_ENABLE_Msk;

    /* Mark the instance as closed. */
    p_ctrl->open = 0;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Get the PID, BCR, DCR information for a Slave device.
 * @param[in]  p_api_ctrl                 The API control structure.
 * @param[in]  device_index               The index of the device to get info for.
 * @param[out] slave_info                 The device's info.
 *
 * @retval FSP_SUCCESS                    Info get successful.
 * @retval FSP_ERR_NOT_OPEN               This instance has not been opened yet.
 * @retval FSP_ERR_ASSERTION              Device index out of bounds.
 **********************************************************************************************************************/
fsp_err_t R_I3C_W_SlaveInfoGet (i3c_ctrl_t * const       p_api_ctrl,
                                uint32_t                 device_index,
                                i3c_slave_info_t * const slave_info)
{
    i3c_w_instance_ctrl_t * p_ctrl = (i3c_w_instance_ctrl_t *) p_api_ctrl;

#if I3C_W_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_api_ctrl);
    FSP_ASSERT(NULL != slave_info);
    FSP_ERROR_RETURN(I3C_W_OPEN == p_ctrl->open, FSP_ERR_NOT_OPEN);
    FSP_ASSERT(BSP_FEATURE_I3C_MAX_DEV_COUNT > device_index);
#else
    FSP_PARAMETER_NOT_USED(p_ctrl);
#endif

    volatile uint32_t * i3c_dev_char_table_loc_x_reg;
    uint32_t            dev_char_table_val;

    /* Look up I3C_DEV_CHAR_TABLEX_LOC1_REG address. */
    i3c_dev_char_table_loc_x_reg =
        FSP_REG_ADDR_GET_INDEXED(I3C, I3C_DEV_CHAR_TABLE1_LOC1_REG, 4, (uint8_t) (device_index * 4));
    dev_char_table_val = *i3c_dev_char_table_loc_x_reg;
    *((uint32_t *) &slave_info->pid[2]) = dev_char_table_val; // PID is transferred using Big Endian bit order

    /* Look up I3C_DEV_CHAR_TABLEX_LOC2_REG address. */
    i3c_dev_char_table_loc_x_reg =
        FSP_REG_ADDR_GET_INDEXED(I3C, I3C_DEV_CHAR_TABLE1_LOC2_REG, 4, (uint8_t) (device_index * 4));
    dev_char_table_val = *i3c_dev_char_table_loc_x_reg;
    *((uint16_t *) &slave_info->pid[0]) = (uint16_t) dev_char_table_val;

    /* Look up I3C_DEV_CHAR_TABLEX_LOC3_REG address. */
    i3c_dev_char_table_loc_x_reg =
        FSP_REG_ADDR_GET_INDEXED(I3C, I3C_DEV_CHAR_TABLE1_LOC3_REG, 4, (uint8_t) (device_index * 4));
    dev_char_table_val = *i3c_dev_char_table_loc_x_reg;
    slave_info->dcr    = dev_char_table_val & I3C_I3C_DEV_CHAR_TABLE1_LOC3_REG_DCR_Msk;
    slave_info->bcr    = (dev_char_table_val & I3C_I3C_DEV_CHAR_TABLE1_LOC3_REG_BCR_Msk) >>
                         I3C_I3C_DEV_CHAR_TABLE1_LOC3_REG_BCR_Pos;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * @} (end addtogroup I3C_W)
 **********************************************************************************************************************/

#if I3C_W_CFG_TRANSFER_API_SUPPORT

/*******************************************************************************************************************//**
 * Configures I3C related transfer drivers (if enabled).
 *
 * @param[in]   p_cfg     Pointer to I3C specific configuration structure
 *
 * @retval      FSP_SUCCESS                Transfer interface initialized successfully.
 * @retval      FSP_ERR_ASSERTION          Pointer to transfer instance for I3C receive in p_cfg is NULL.
 **********************************************************************************************************************/
static fsp_err_t r_i3c_w_transfer_open (i3c_cfg_t const * const p_cfg)
{
    fsp_err_t err = FSP_SUCCESS;

    if (NULL != p_cfg->p_transfer_rx)
    {
        err = r_i3c_w_transfer_configure(p_cfg->p_transfer_rx, I3C_W_INTERNAL_STATE_MASTER_READ);
        FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
    }

    if (NULL != p_cfg->p_transfer_tx)
    {
        err = r_i3c_w_transfer_configure(p_cfg->p_transfer_tx, I3C_W_INTERNAL_STATE_MASTER_WRITE);
        if (FSP_SUCCESS != err)
        {
            if (NULL != p_cfg->p_transfer_rx)
            {
                p_cfg->p_transfer_rx->p_api->close(p_cfg->p_transfer_rx->p_ctrl);
            }

            return err;
        }
    }

    return err;
}

/*******************************************************************************************************************//**
 * Configures  I3C RX/TX related transfer.
 * @param[in]     p_transfer                     Pointer to I3C transfer instance control structure
 * @param[in]     direction                      Read or Write direction
 *
 * @retval        FSP_SUCCESS                Transfer interface is configured with valid parameters.
 * @retval        FSP_ERR_ASSERTION          Pointer to transfer instance for I3C receive in p_cfg is NULL.
 **********************************************************************************************************************/
static fsp_err_t r_i3c_w_transfer_configure (transfer_instance_t const * p_transfer, i3c_w_internal_state_t direction)
{
    fsp_err_t err;

    /* Set default transfer info and open receive transfer module, if enabled. */
 #if I3C_W_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_transfer->p_api);
    FSP_ASSERT(NULL != p_transfer->p_cfg);
    FSP_ASSERT(NULL != p_transfer->p_cfg->p_info);
 #endif

    /* Configure Transfer API settings. */
    transfer_info_t * p_cfg = p_transfer->p_cfg->p_info;

    if (I3C_W_INTERNAL_STATE_MASTER_READ == direction)
    {
        p_cfg->transfer_settings_word = I3C_W_RX_TRANSFER_SETTINGS;
    }
    else
    {
        p_cfg->transfer_settings_word = I3C_W_TX_TRANSFER_SETTINGS;
    }

    err = p_transfer->p_api->open(p_transfer->p_ctrl, p_transfer->p_cfg);
    FSP_ERROR_RETURN((FSP_SUCCESS == err), err);

    return err;
}

#endif

/*******************************************************************************************************************//**
 * Compute the odd parity of an I3C address and set the parity bit.
 *
 * @param[in]  address           Number of loops to check bit (at least 1 us per loop).
 *
 * @return                       The address with the parity bit set.
 **********************************************************************************************************************/
__STATIC_INLINE uint8_t r_i3c_w_address_parity (uint8_t address)
{
    /* Compute the parity of the dynamic address. */
    uint32_t parity = address;

    /* XOR the upper 4 bits with the lower 4 bits. */
    parity ^= (parity >> 4);

    /* XOR the upper 2 bits of the result with the lower 2 bits. */
    parity ^= (parity >> 2);

    /* XOR the upper bit of the result with the lower bit. */
    parity ^= (parity >> 1);

    /* The result of XOR of all bits is stored in the LSB. */
    parity &= 1;

    /* The ODD parity will be the inverse of the even parity. */
    parity = !parity;

    return (uint8_t) (address | (parity << 7));
}

/*******************************************************************************************************************//**
 * Mask response descriptor fields.
 *
 * @param[in]  response          I3C command response.
 * @param[in]  mask              Mask for the requested field.
 * @param[in]  pos               Position of the requested field.
 *
 * @return                       The requested field.
 **********************************************************************************************************************/
__STATIC_INLINE uint32_t r_i3c_w_mask_response (uint32_t response, uint32_t mask, uint8_t pos)
{
    return (response >> pos) & mask;
}

/*******************************************************************************************************************//**
 * Configure I3C controller SCL timing parameters
 *
 * @param [in] i3c_base_reg     The I3C registers for this channel.
 * @param [in] i3c_scl_cfg      I3C SCL timings configuration
 **********************************************************************************************************************/
static void r_i3c_w_scl_timing_config (I3C_Type * i3c_base_reg, i3c_w_scl_config_t i3c_scl_cfg)
{
    /* SCL I2C Fast Mode Timing Register */
    uint32_t tmp = i3c_base_reg->I3C_SCL_I2C_FM_TIMING_REG;
    FSP_REG_VAR_FIELD_SET(I3C, I3C_SCL_I2C_FM_TIMING_REG, I2C_FM_HCNT, tmp, i3c_scl_cfg.i2c_fm_hcnt);
    FSP_REG_VAR_FIELD_SET(I3C, I3C_SCL_I2C_FM_TIMING_REG, I2C_FM_LCNT, tmp, i3c_scl_cfg.i2c_fm_lcnt);
    i3c_base_reg->I3C_SCL_I2C_FM_TIMING_REG = tmp;

    /* SCL I2C Fast Mode Plus Timing Register */
    tmp = i3c_base_reg->I3C_SCL_I2C_FMP_TIMING_REG;
    FSP_REG_VAR_FIELD_SET(I3C, I3C_SCL_I2C_FMP_TIMING_REG, I2C_FMP_HCNT, tmp, i3c_scl_cfg.i2c_fm_plus_hcnt);
    FSP_REG_VAR_FIELD_SET(I3C, I3C_SCL_I2C_FMP_TIMING_REG, I2C_FMP_LCNT, tmp, i3c_scl_cfg.i2c_fm_plus_lcnt);
    i3c_base_reg->I3C_SCL_I2C_FMP_TIMING_REG = tmp;

    /* SCL I3C Push Pull Timing Register */
    tmp = i3c_base_reg->I3C_SCL_I3C_PP_TIMING_REG;
    FSP_REG_VAR_FIELD_SET(I3C, I3C_SCL_I3C_PP_TIMING_REG, I3C_PP_HCNT, tmp, i3c_scl_cfg.i3c_pp_hcnt);
    FSP_REG_VAR_FIELD_SET(I3C, I3C_SCL_I3C_PP_TIMING_REG, I3C_PP_LCNT, tmp, i3c_scl_cfg.i3c_pp_lcnt);
    i3c_base_reg->I3C_SCL_I3C_PP_TIMING_REG = tmp;

    /* SCL I3C Open Drain Timing Register */
    tmp = i3c_base_reg->I3C_SCL_I3C_OD_TIMING_REG;
    FSP_REG_VAR_FIELD_SET(I3C, I3C_SCL_I3C_OD_TIMING_REG, I3C_OD_HCNT, tmp, i3c_scl_cfg.i3c_od_hcnt);
    FSP_REG_VAR_FIELD_SET(I3C, I3C_SCL_I3C_OD_TIMING_REG, I3C_OD_LCNT, tmp, i3c_scl_cfg.i3c_od_lcnt);
    i3c_base_reg->I3C_SCL_I3C_OD_TIMING_REG = tmp;

    /* SCL Extended Low Count Timing Register */
    tmp = i3c_base_reg->I3C_SCL_EXT_LCNT_TIMING_REG;
    FSP_REG_VAR_FIELD_SET(I3C, I3C_SCL_EXT_LCNT_TIMING_REG, I3C_EXT_LCNT_1, tmp, i3c_scl_cfg.i3c_sdr1_ext_lcnt);
    FSP_REG_VAR_FIELD_SET(I3C, I3C_SCL_EXT_LCNT_TIMING_REG, I3C_EXT_LCNT_2, tmp, i3c_scl_cfg.i3c_sdr2_ext_lcnt);
    FSP_REG_VAR_FIELD_SET(I3C, I3C_SCL_EXT_LCNT_TIMING_REG, I3C_EXT_LCNT_3, tmp, i3c_scl_cfg.i3c_sdr3_ext_lcnt);
    FSP_REG_VAR_FIELD_SET(I3C, I3C_SCL_EXT_LCNT_TIMING_REG, I3C_EXT_LCNT_4, tmp, i3c_scl_cfg.i3c_sdr4_ext_lcnt);
    i3c_base_reg->I3C_SCL_EXT_LCNT_TIMING_REG = tmp;
}

/*******************************************************************************************************************//**
 * Write Short Data Argument into COMMAND QUEUE
 *
 * It is the caller's responsibility to ensure that there is free space in COMMAND QUEUE before
 * calling this function.
 *
 * @param [in] i3c_base_reg     The I3C registers for this channel.
 * @param [in] out_buf          Data to send
 * @param [in] len              Data length in bytes
 *
 * @details The max buffer length for SDA commands is 3 bytes.
 **********************************************************************************************************************/
__STATIC_INLINE void r_i3c_w_send_sda_argument (I3C_Type * i3c_base_reg, const uint8_t * out_buf, uint32_t len)
{
    uint32_t sda_command = 0;

    /* Prepare I3C Short Data Argument. */
    sda_command |= I3C_W_COMMAND_ATTR_SDAP;

    switch (len)
    {
        case 3:
        {
            sda_command |= I3C_W_COMMAND_PORT_SDA_BYTE_STRB_3_Msk;
            sda_command |= (uint32_t) ((out_buf[2]) & I3C_W_COMMAND_PORT_CMD_Msk) << I3C_W_COMMAND_PORT_SDA_BYTE_3_Pos;

            __attribute__((fallthrough));
        }

        case 2:
        {
            sda_command |= I3C_W_COMMAND_PORT_SDA_BYTE_STRB_2_Msk;
            sda_command |= (uint32_t) ((out_buf[1]) & I3C_W_COMMAND_PORT_CMD_Msk) << I3C_W_COMMAND_PORT_SDA_BYTE_2_Pos;

            __attribute__((fallthrough));
        }

        case 1:
        {
            sda_command |= I3C_W_COMMAND_PORT_SDA_BYTE_STRB_1_Msk;
            sda_command |= (uint32_t) ((out_buf[0]) & I3C_W_COMMAND_PORT_CMD_Msk) << I3C_W_COMMAND_PORT_SDA_BYTE_1_Pos;
            break;
        }

        default:

            /* Max Buffer length 3 bytes for SDA command. */
            BSP_FATAL_ERROR;
    }

    /* Program I3C Short Data Argument. */
    i3c_base_reg->I3C_COMMAND_QUEUE_PORT_REG = sda_command;
}

/*******************************************************************************************************************//**
 * Write transfer argument into COMMAND QUEUE
 *
 * It is the caller's responsibility to ensure that there is free space in CMD QUEUE before
 * calling this function.
 *
 * @param [in] i3c_base_reg     The I3C registers for this channel.
 * @param [in] len              Data length in bytes
 **********************************************************************************************************************/
__STATIC_INLINE void r_i3c_w_send_transfer_argument (I3C_Type * i3c_base_reg, uint32_t len)
{
    uint32_t transfer_argument;

    /* Prepare I3C Transfer Argument. */
    transfer_argument = ((len & I3C_W_RESP_DATA_LEN_Msk) << I3C_W_COMMAND_PORT_ARG_DATA_LEN_Pos) |
                        I3C_W_COMMAND_ATTR_ARG;

    /* Program I3C Transfer Argument. */
    i3c_base_reg->I3C_COMMAND_QUEUE_PORT_REG = transfer_argument;
}

/*******************************************************************************************************************//**
 * Write transfer command into COMMAND QUEUE
 *
 * It is the caller's responsibility to ensure that there is free space in COMMAND QUEUE before
 * calling this function.
 *
 * @param [in] p_ctrl    Pointer to an instance's control structure.
 **********************************************************************************************************************/
__STATIC_INLINE void r_i3c_w_send_transfer_command (i3c_w_instance_ctrl_t * p_ctrl)
{
    uint32_t transfer_command = 0;

    /* Prepare I3C Transfer Command. */
    if (I3C_W_INTERNAL_STATE_MASTER_SDA_WRITE == p_ctrl->internal_state)
    {
        transfer_command |= I3C_W_COMMAND_PORT_SDAP_Msk |
                            ((I3C_EVENT_SDA_WRITE_COMPLETE & I3C_W_COMMAND_PORT_TID_Msk) << I3C_W_COMMAND_PORT_TID_Pos);
    }
    else if (I3C_W_INTERNAL_STATE_MASTER_READ == p_ctrl->internal_state)
    {
        transfer_command |= I3C_W_COMMAND_PORT_READ_TRANSFER_Msk |
                            ((I3C_EVENT_READ_COMPLETE & I3C_W_COMMAND_PORT_TID_Msk) << I3C_W_COMMAND_PORT_TID_Pos);
    }
    else
    {
        transfer_command |= ((I3C_EVENT_WRITE_COMPLETE & I3C_W_COMMAND_PORT_TID_Msk) << I3C_W_COMMAND_PORT_TID_Pos);
    }

    /* Calculate more fields. */
    transfer_command |= I3C_W_COMMAND_ATTR_CMD |
                        (((p_ctrl->device_index) & I3C_W_COMMAND_PORT_DEV_INDEX_Msk) <<
                         I3C_W_COMMAND_PORT_DEV_INDEX_Pos) |
                        (((p_ctrl->device_bitrate_mode) & (uint32_t) I3C_W_COMMAND_PORT_SPEED_Msk) <<
                         I3C_W_COMMAND_PORT_SPEED_Pos) |
                        I3C_W_COMMAND_PORT_ROC_Msk;

    /* Add condition (STOP or RESTART) for transfer completion. */
    if (!p_ctrl->restart)
    {
        transfer_command |= I3C_W_COMMAND_PORT_TOC_Msk;
    }

    /* Program I3C Transfer Command. */
    p_ctrl->p_reg->I3C_COMMAND_QUEUE_PORT_REG = transfer_command;
}

/*******************************************************************************************************************//**
 * Activates the required interrupt sources for private transfers.
 *
 * It initiates an I3C transmission.
 *
 * @param [in] p_ctrl    Pointer to an instance's control structure.
 **********************************************************************************************************************/
static void r_i3c_w_private_write_read_buf (i3c_w_instance_ctrl_t * p_ctrl)
{
    i3c_w_extended_cfg_t const * p_extend = (i3c_w_extended_cfg_t const *) p_ctrl->p_cfg->p_extend;

    /* Initialize transfer response. */
    p_ctrl->cmd_response.response = 0;
    p_ctrl->cmd_response.valid    = false;

    /* Enable required interrupt sources. */
    uint32_t irq_sources = I3C_W_INT_CMD_QUEUE_READY_STS | I3C_W_INT_RESP_READY_STS | I3C_W_INT_TRANSFER_ERR_STS |
                           I3C_W_INT_TRANSFER_ABORT_STS;

    /* Configure interrupt sources. */
    if (I3C_W_INTERNAL_STATE_MASTER_READ == p_ctrl->internal_state)
    {
#if (I3C_W_CFG_TRANSFER_API_SUPPORT == 1)
        if (NULL != p_ctrl->p_cfg->p_transfer_rx)
        {
            /* Configure RX DMA Channel and RX FIFO threshold level for I3C */
            transfer_instance_t * p_transfer  = (transfer_instance_t *) p_ctrl->p_cfg->p_transfer_rx;
            transfer_info_t     * p_dmac_info = p_transfer->p_cfg->p_info;

            if (0 == (p_ctrl->read_buffer_descriptor.buffer_size % 32))
            {
                p_dmac_info->transfer_settings_word_b.burst_mode           = TRANSFER_BURST_MODE_8X;
                p_ctrl->p_reg->I3C_DATA_BUFFER_THLD_CTRL_REG_b.RX_BUF_THLD = I3C_W_RX_TX_FIFO_TL_8;
            }
            else if (0 == (p_ctrl->read_buffer_descriptor.buffer_size % 16))
            {
                p_dmac_info->transfer_settings_word_b.burst_mode           = TRANSFER_BURST_MODE_4X;
                p_ctrl->p_reg->I3C_DATA_BUFFER_THLD_CTRL_REG_b.RX_BUF_THLD = I3C_W_RX_TX_FIFO_TL_4;
            }
            else
            {
                p_dmac_info->transfer_settings_word_b.burst_mode           = TRANSFER_BURST_MODE_DISABLED;
                p_ctrl->p_reg->I3C_DATA_BUFFER_THLD_CTRL_REG_b.RX_BUF_THLD = I3C_W_RX_TX_FIFO_TL_1;
            }

            p_dmac_info->p_src  = (uint32_t *) &p_ctrl->p_reg->I3C_RX_TX_DATA_PORT_REG;
            p_dmac_info->p_dest = (uint32_t *) p_ctrl->read_buffer_descriptor.p_buffer;
            p_dmac_info->length = (uint16_t) (p_ctrl->read_buffer_descriptor.buffer_size + 3) >> 2;

            p_transfer->p_api->reconfigure(p_transfer->p_ctrl, p_dmac_info);
            p_transfer->p_api->enable(p_transfer->p_ctrl);

            p_ctrl->read_buffer_descriptor.count = p_ctrl->read_buffer_descriptor.buffer_size;
        }
        else
        {
#elif (I3C_W_CFG_TRANSFER_API_SUPPORT == 2)
        if (NULL != p_ctrl->p_cfg->p_transfer_rx)
        {
            /* Configure RX DTC Channel */
            transfer_instance_t * p_transfer = (transfer_instance_t *) p_ctrl->p_cfg->p_transfer_rx;

            uint32_t volatile const * p_i3c_rx_buffer = (uint32_t *) &p_ctrl->p_reg->I3C_RX_TX_DATA_PORT_REG;

            p_transfer->p_api->reset(p_transfer->p_ctrl, (uint32_t *) (p_i3c_rx_buffer),
                                     (void *) (p_ctrl->read_buffer_descriptor.p_buffer),
                                     (uint16_t) ((p_ctrl->read_buffer_descriptor.buffer_size + 3) >> 2));

            p_ctrl->read_buffer_descriptor.count = p_ctrl->read_buffer_descriptor.buffer_size;
        }
        else
        {
#endif

            irq_sources |= I3C_W_INT_RX_THLD_STS;

#if (I3C_W_CFG_TRANSFER_API_SUPPORT == 2)
        }
#endif

            /* Set RX FIFO threshold level for SYSCPU & DTC case. DMA configures RX threshold according to read buffer size. */
            p_ctrl->p_reg->I3C_DATA_BUFFER_THLD_CTRL_REG_b.RX_BUF_THLD = I3C_W_RX_TX_FIFO_TL_1;

#if (I3C_W_CFG_TRANSFER_API_SUPPORT == 1)
        }
#endif
        }
        else if (I3C_W_INTERNAL_STATE_MASTER_WRITE == p_ctrl->internal_state)
        {
#if (I3C_W_CFG_TRANSFER_API_SUPPORT)
            if (NULL == p_ctrl->p_cfg->p_transfer_tx)
            {
#endif
            irq_sources |= I3C_W_INT_TX_THLD_STS;
#if (I3C_W_CFG_TRANSFER_API_SUPPORT == 2)
        }
        else
        {
            /* Configure TX DTC Channel for I3C */
            transfer_instance_t * p_transfer = (transfer_instance_t *) p_ctrl->p_cfg->p_transfer_tx;

            uint32_t volatile const * p_i3c_tx_buffer = (uint32_t *) &p_ctrl->p_reg->I3C_RX_TX_DATA_PORT_REG;

            p_transfer->p_api->reset(p_transfer->p_ctrl, (void *) (p_ctrl->write_buffer_descriptor.p_buffer),
                                     (uint32_t *) (p_i3c_tx_buffer),
                                     (uint16_t) ((p_ctrl->write_buffer_descriptor.buffer_size + 3) >> 2));

            p_ctrl->write_buffer_descriptor.count = p_ctrl->write_buffer_descriptor.buffer_size;
        }
#elif (I3C_W_CFG_TRANSFER_API_SUPPORT == 1)
        }
        else
        {
            /* Configure TX DMA Channel and TX FIFO threshold level for I3C */
            transfer_instance_t * p_transfer  = (transfer_instance_t *) p_ctrl->p_cfg->p_transfer_tx;
            transfer_info_t     * p_dmac_info = p_transfer->p_cfg->p_info;

            if (p_ctrl->write_buffer_descriptor.buffer_size < 16)
            {
                p_dmac_info->transfer_settings_word_b.burst_mode                 = TRANSFER_BURST_MODE_DISABLED;
                p_ctrl->p_reg->I3C_DATA_BUFFER_THLD_CTRL_REG_b.TX_EMPTY_BUF_THLD = I3C_W_RX_TX_FIFO_TL_1;
            }
            else if (p_ctrl->write_buffer_descriptor.buffer_size < 32)
            {
                p_dmac_info->transfer_settings_word_b.burst_mode                 = TRANSFER_BURST_MODE_4X;
                p_ctrl->p_reg->I3C_DATA_BUFFER_THLD_CTRL_REG_b.TX_EMPTY_BUF_THLD = I3C_W_RX_TX_FIFO_TL_4;
            }
            else
            {
                p_dmac_info->transfer_settings_word_b.burst_mode                 = TRANSFER_BURST_MODE_8X;
                p_ctrl->p_reg->I3C_DATA_BUFFER_THLD_CTRL_REG_b.TX_EMPTY_BUF_THLD = I3C_W_RX_TX_FIFO_TL_8;
            }

            p_dmac_info->p_src  = (uint32_t *) p_ctrl->write_buffer_descriptor.p_buffer;
            p_dmac_info->p_dest = (uint32_t *) &p_ctrl->p_reg->I3C_RX_TX_DATA_PORT_REG;
            p_dmac_info->length = (uint16_t) (p_ctrl->write_buffer_descriptor.buffer_size + 3) >> 2;

            p_transfer->p_api->reconfigure(p_transfer->p_ctrl, p_dmac_info);
            p_transfer->p_api->enable(p_transfer->p_ctrl);

            p_ctrl->write_buffer_descriptor.count = p_ctrl->write_buffer_descriptor.buffer_size;
        }
#endif
    }

    /* Initiate the transfer. */
    r_i3c_w_enable_irq_sources(p_ctrl->p_reg, p_extend->gen_irq, irq_sources);
}

/*******************************************************************************************************************//**
 * Compute the value of the next data word in a write transfer.
 *
 * @param[in]  p_buffer_descriptor   Pointer to a write buffer descriptor.
 **********************************************************************************************************************/
static uint32_t r_i3c_w_next_data_word_calculate (i3c_w_write_buffer_descriptor_t * p_buffer_descriptor)
{
    uint32_t data_word = 0;

    /* Read the current transfer count. */
    uint32_t count = p_buffer_descriptor->count;
    uint8_t const * p_transfer_data = p_buffer_descriptor->p_buffer;

#if I3C_W_CFG_UNALIGNED_BUFFER_SUPPORT

    /* Compute the value of the next data word that will be written. */
    for (uint32_t i = 0; i < sizeof(uint32_t) && count < p_buffer_descriptor->buffer_size; i++)
    {
        /* If there is no more data to write, then exit. */
        data_word |= (uint32_t) (p_transfer_data[count++] << (i * 8));
    }

#else

    /* If the buffer is aligned, then read the data from the buffer using a word access. */
    data_word = *((uint32_t *) (&p_transfer_data[count]));
    count += I3C_W_DATA_BUFFER_LOCATION_SIZE;
#endif

    /* Update the transfer count. */
    p_buffer_descriptor->count = count;

    return data_word;
}

/*******************************************************************************************************************//**
 * Save the next data word in a read transfer into the read buffer descriptor.
 *
 * @param[in]  p_ctrl                Pointer to an instance's control structure.
 * @param[in]  p_buffer_descriptor   Pointer to a read buffer descriptor for storing the word of data.
 * @param[in]  data_word             Word of data read from a FIFO.
 * @param[in]  num_bytes             The number of valid data bytes in the data word.
 * @param[in]  buffer_full_event     The event to notify that application when their is no more space available in the
 *                                   buffer descriptor.
 **********************************************************************************************************************/
static void r_i3c_w_read_buffer_store (i3c_w_instance_ctrl_t * const    p_ctrl,
                                       i3c_w_read_buffer_descriptor_t * p_buffer_descriptor,
                                       uint32_t                         data_word,
                                       uint32_t                         num_bytes,
                                       i3c_event_t                      buffer_full_event)
{
#if I3C_W_CFG_UNALIGNED_BUFFER_SUPPORT

    /* If unaligned buffers are supported, the word must be written one byte at a time. */
    for (uint32_t i = 0; i < sizeof(uint32_t) && i < num_bytes; i++)
    {
#endif

    /* Check if the buffer descriptor has space available. */
    if (p_buffer_descriptor->count >= p_buffer_descriptor->buffer_size)
    {
        /* If there is no more space available, and the driver already notified the application,
         * then discard the data. */
        if (p_buffer_descriptor->read_request_issued)
        {
            return;
        }

        i3c_callback_args_t callback_args =
        {
            .event     = buffer_full_event,
            .p_context = p_ctrl->p_cfg->p_context,
        };

        /* Update the buffer descriptor state so that it will not notify the application again until a new buffer
         * is provided. */
        p_buffer_descriptor->read_request_issued = true;

        /* Notify the application that the read buffer is full. */
        p_ctrl->p_cfg->p_callback(&callback_args);

        /* If the application didn't provide a new read buffer, then discard the data. */
        if (p_buffer_descriptor->read_request_issued)
        {
            return;
        }
    }

#if I3C_W_CFG_UNALIGNED_BUFFER_SUPPORT

    /* Write the data to the read buffer one byte at a time. */
    p_buffer_descriptor->p_buffer[p_buffer_descriptor->count++] =
        (uint8_t) (data_word >> (i * 8U));
}
#endif

#if !I3C_W_CFG_UNALIGNED_BUFFER_SUPPORT
    FSP_PARAMETER_NOT_USED(num_bytes);

    /* Write the data to the read buffer. */
    *((uint32_t *) &p_buffer_descriptor->p_buffer[p_buffer_descriptor->count]) = data_word;
    p_buffer_descriptor->count += I3C_W_DATA_BUFFER_LOCATION_SIZE;
#endif
}

/*******************************************************************************************************************//**
 * Enable requested interrupt events
 *
 * @param [in] i3c_base_reg     The I3C registers for this channel.
 * @param [in] irqn             The interrupt's IRQ Number.
 * @param [in] irq_sources      The requested interrupt sources.
 **********************************************************************************************************************/
__STATIC_INLINE void r_i3c_w_enable_irq_sources (I3C_Type * i3c_base_reg, IRQn_Type irqn, uint32_t irq_sources)
{
    R_BSP_IrqDisable(irqn);

    i3c_base_reg->I3C_INTR_SIGNAL_EN_REG = irq_sources;

    R_BSP_IrqEnableNoClear(irqn);
}

/*******************************************************************************************************************//**
 * Helper functions for the Generic IRQ ISR.
 **********************************************************************************************************************/

/*******************************************************************************************************************//**
 * Enqueues a CMD descriptor into the Command Queue. If RESTART condition is configured, updates callback arguments
 * and informs the application via its callback
 *
 * @param [in] p_ctrl    Pointer to an instance's control structure.
 **********************************************************************************************************************/
static void r_i3c_w_isr_cmd_send (i3c_w_instance_ctrl_t * p_ctrl)
{
    uint32_t internal_state = p_ctrl->internal_state;

    /* Disable CMD_QUEUE_READY event signals. */
    p_ctrl->p_reg->I3C_INTR_SIGNAL_EN_REG_b.CMD_QUEUE_READY_SIGNAL_EN = 0;

    if (I3C_W_INTERNAL_STATE_MASTER_SDA_WRITE == internal_state)
    {
        /* If RESTART is not configured, enable the Transmit End dedicated event. */
        if (!p_ctrl->restart)
        {
            p_ctrl->p_reg->I3C_MASK_REG = I3C_I3C_MASK_REG_TXR_IRQ_MASK_Msk;
        }

        /* Send Short Data Argument. */
        r_i3c_w_send_sda_argument(p_ctrl->p_reg,
                                  p_ctrl->write_buffer_descriptor.p_buffer,
                                  p_ctrl->write_buffer_descriptor.buffer_size);

        p_ctrl->write_buffer_descriptor.count = p_ctrl->write_buffer_descriptor.buffer_size;
    }
    else if (I3C_W_INTERNAL_STATE_MASTER_WRITE == internal_state)
    {
        /* Send Transfer Argument. */
        r_i3c_w_send_transfer_argument(p_ctrl->p_reg, p_ctrl->write_buffer_descriptor.buffer_size);
    }
    else if (I3C_W_INTERNAL_STATE_MASTER_READ == internal_state)
    {
        /*  Send Transfer Argument. */
        r_i3c_w_send_transfer_argument(p_ctrl->p_reg, p_ctrl->read_buffer_descriptor.buffer_size);
    }

    /*  Send Transfer Command. */
    r_i3c_w_send_transfer_command(p_ctrl);

    /* Fire user callback immediately after SDA Write if RESTART condition. */
    if ((I3C_W_INTERNAL_STATE_MASTER_SDA_WRITE == internal_state) && p_ctrl->restart)
    {
        r_i3c_w_call_callback(p_ctrl);
    }
    else if (I3C_W_INTERNAL_STATE_MASTER_WRITE == internal_state)
    {
        /* Enable the TX FIFO Empty dedicated event. If RESTART is not configured, enable the Transmit End dedicated event as well. */
        if (!p_ctrl->restart)
        {
            p_ctrl->p_reg->I3C_MASK_REG = I3C_I3C_MASK_REG_TXE_IRQ_MASK_Msk | I3C_I3C_MASK_REG_TXR_IRQ_MASK_Msk;
        }
        else
        {
            p_ctrl->p_reg->I3C_MASK_REG = I3C_I3C_MASK_REG_TXE_IRQ_MASK_Msk;
        }
    }
    else if (I3C_W_INTERNAL_STATE_MASTER_READ == internal_state)
    {
        /* Enable the RX FIFO Full dedicated event. */
        p_ctrl->p_reg->I3C_MASK_REG = I3C_I3C_MASK_REG_RX_IRQ_MASK_Msk;
    }
}

/*******************************************************************************************************************//**
 * Enqueues user data into the TX FIFO. If RESTART condition is configured and the transmission ends, updates
 * callback arguments and informs the application via its callback
 *
 * @param [in] p_ctrl    Pointer to an instance's control structure.
 **********************************************************************************************************************/
static void r_i3c_w_isr_tx_write (i3c_w_instance_ctrl_t * p_ctrl)
{
    while (p_ctrl->write_buffer_descriptor.count < p_ctrl->write_buffer_descriptor.buffer_size &&
           p_ctrl->p_reg->I3C_DATA_BUFFER_STS_LEVEL_REG_b.TX_BUF_EMPTY_LOC)
    {
        /* Calculate the next data word that will be written to the FIFO. */
        p_ctrl->next_word = r_i3c_w_next_data_word_calculate(&p_ctrl->write_buffer_descriptor);

        /* Write data to the transmit FIFO. */
        p_ctrl->p_reg->I3C_RX_TX_DATA_PORT_REG = p_ctrl->next_word;
    }

    if (p_ctrl->write_buffer_descriptor.count >= p_ctrl->write_buffer_descriptor.buffer_size)
    {
        /* Disable TX_THLD event signals. */
        p_ctrl->p_reg->I3C_INTR_SIGNAL_EN_REG_b.TX_THLD_SIGNAL_EN = 0;

        /* Fire user callback when RESTART condition enabled and all data were written into TX FIFO. */
        if (p_ctrl->restart)
        {
            r_i3c_w_call_callback(p_ctrl);
        }
    }
}

/*******************************************************************************************************************//**
 * Dequeues data from the RX FIFO. If RESTART condition is configured and the transmission ends, updates callback
 * arguments and informs the application via its callback.
 *
 * @param [in] p_ctrl    Pointer to an instance's control structure.
 **********************************************************************************************************************/
static void r_i3c_w_isr_rx_read (i3c_w_instance_ctrl_t * p_ctrl)
{
    /* Get the length of the queued data in bytes. */
    uint32_t length = p_ctrl->p_reg->I3C_DATA_BUFFER_STS_LEVEL_REG_b.RX_BUF_BLR * I3C_W_DATA_BUFFER_LOCATION_SIZE;
    uint32_t rx_data;

    uint32_t bytes_remaining = p_ctrl->read_buffer_descriptor.buffer_size - p_ctrl->read_buffer_descriptor.count;

    for (uint32_t i = 0; i < length; i += I3C_W_DATA_BUFFER_LOCATION_SIZE)
    {
        /* Get received data from RX FIFO. */
        rx_data = p_ctrl->p_reg->I3C_RX_TX_DATA_PORT_REG;

        r_i3c_w_read_buffer_store(p_ctrl,
                                  &p_ctrl->read_buffer_descriptor,
                                  rx_data,
                                  bytes_remaining,
                                  I3C_EVENT_READ_BUFFER_FULL);

        bytes_remaining -= I3C_W_DATA_BUFFER_LOCATION_SIZE;
    }

    /* Fire user callback when RESTART condition enabled and all data are read from RX FIFO. */
    if ((p_ctrl->read_buffer_descriptor.count >= p_ctrl->read_buffer_descriptor.buffer_size) && p_ctrl->restart)
    {
        r_i3c_w_call_callback(p_ctrl);
    }
}

/*******************************************************************************************************************//**
 * Dequeues responses from the Response Queue. If an error is detected, an error recovery procedure begins. If the
 * current TID does not match the response TID then we ignore the response as it came from a previous transfer.
 * If no error is detected & the response TID matches the current TID it checks if we came from a Read transfer/command.
 * If so, RX Fifo is checkd for leftover data or ABORT situation.
 * Updates callback arguments and informs the application via its callback.
 *
 * @param [in] p_ctrl    Pointer to an instance's control structure.
 **********************************************************************************************************************/
static void r_i3c_w_isr_resp_get (i3c_w_instance_ctrl_t * p_ctrl)
{
    i3c_w_extended_cfg_t const * p_extend = (i3c_w_extended_cfg_t const *) p_ctrl->p_cfg->p_extend;

    i3c_w_internal_state_t internal_state = (i3c_w_internal_state_t) p_ctrl->internal_state;

    /* Initialize callback arguments. */
    i3c_callback_args_t callback_args;
    callback_args.event = (i3c_event_t) (internal_state & I3C_W_INTERNAL_EVENT_MASK);
    callback_args.event_status = 0;
    callback_args.command_code = p_ctrl->current_command_code;
    callback_args.p_context = p_ctrl->p_cfg->p_context;

    /* Get command response. */
    p_ctrl->cmd_response.response = p_ctrl->p_reg->I3C_RESPONSE_QUEUE_PORT_REG;
    p_ctrl->cmd_response.valid = true;

    /* Get error type & transfer's TID. */
    uint32_t error_response = r_i3c_w_mask_response(p_ctrl->cmd_response.response,
                                                    I3C_W_RESP_ERR_TYPE_Msk,
                                                    I3C_W_RESP_ERR_TYPE_Pos);
    uint32_t tid_response =
        r_i3c_w_mask_response(p_ctrl->cmd_response.response, I3C_W_RESP_TID_Msk, I3C_W_RESP_TID_Pos);

    /* Error detected. */
    if (error_response != I3C_W_EVENT_STATUS_SUCCESS)
    {
        /* Perform error recovery. */
        r_i3c_w_master_error_recovery(p_ctrl->p_reg, error_response, (i3c_w_internal_state_t) internal_state);

        /* Disable all interrupts except IBI threshold event. */
        r_i3c_w_enable_irq_sources(p_ctrl->p_reg, p_extend->gen_irq, I3C_W_INT_IBI_THLD_STS);

        /* Disable all dedicated HW events except IBI threshold event. */
        p_ctrl->p_reg->I3C_MASK_REG = I3C_I3C_MASK_REG_IB_IRQ_MASK_Msk;

        /* Notify the application of the event. */
        callback_args.event_status = error_response;
        callback_args.transfer_size = 0;
        p_ctrl->p_cfg->p_callback(&callback_args);

        /* Update the Master's status. */
        p_ctrl->internal_state = I3C_W_INTERNAL_STATE_MASTER_IDLE;

        return;
    }

    /* Is the response from the current transfer? */
    if ((callback_args.event & I3C_W_COMMAND_PORT_TID_Msk) == tid_response)
    {
        if ((I3C_W_INTERNAL_STATE_MASTER_READ == internal_state) ||
            (I3C_W_INTERNAL_STATE_MASTER_COMMAND_READ == internal_state))
        {
            /* Check for leftover read bytes or abort situation. */
            uint32_t length = r_i3c_w_mask_response(p_ctrl->cmd_response.response,
                                                    I3C_W_RESP_DATA_LEN_Msk,
                                                    I3C_W_RESP_DATA_LEN_Pos);

            if (length < p_ctrl->read_buffer_descriptor.buffer_size)
            {
                p_ctrl->p_reg->I3C_DEVICE_CTRL_REG_b.ABORT = 1;

                return;
            }

            if ((p_ctrl->read_buffer_descriptor.count < p_ctrl->read_buffer_descriptor.buffer_size) &&
                (I3C_W_EVENT_STATUS_SUCCESS == error_response))
            {
                length = length - p_ctrl->read_buffer_descriptor.count;
                uint32_t rx_data;
                uint32_t bytes_remaining = length;

                for (uint32_t i = 0; i < length; i += I3C_W_DATA_BUFFER_LOCATION_SIZE)
                {
                    /* Get received data from RX FIFO. */
                    rx_data = p_ctrl->p_reg->I3C_RX_TX_DATA_PORT_REG;

                    r_i3c_w_read_buffer_store(p_ctrl,
                                              &p_ctrl->read_buffer_descriptor,
                                              rx_data,
                                              bytes_remaining,
                                              I3C_EVENT_READ_BUFFER_FULL);

                    bytes_remaining -= I3C_W_DATA_BUFFER_LOCATION_SIZE;
                }
            }

            /* Update callback arguments. */
            callback_args.transfer_size = r_i3c_w_mask_response(p_ctrl->cmd_response.response,
                                                                I3C_W_RESP_DATA_LEN_Msk,
                                                                I3C_W_RESP_DATA_LEN_Pos);
        }
        else
        {
            /* Update callback arguments. */
            callback_args.transfer_size = p_ctrl->write_buffer_descriptor.buffer_size - r_i3c_w_mask_response(
                p_ctrl->cmd_response.response,
                I3C_W_RESP_DATA_LEN_Msk,
                I3C_W_RESP_DATA_LEN_Pos);
        }
    }
    else
    {
        /* Response is from previous transfer without error. */
        p_ctrl->cmd_response.valid = false;

        return;
    }

    /* Disable all interrupts except IBI threshold event. */
    r_i3c_w_enable_irq_sources(p_ctrl->p_reg, p_extend->gen_irq, I3C_W_INT_IBI_THLD_STS);

    /* Disable all dedicated HW events except IBI threshold event. */
    p_ctrl->p_reg->I3C_MASK_REG = I3C_I3C_MASK_REG_IB_IRQ_MASK_Msk;

#if I3C_W_CFG_TRANSFER_API_SUPPORT == 1

    /* Stop any DMAC assisted transfer for tx */
    const transfer_instance_t * p_transfer_tx = p_ctrl->p_cfg->p_transfer_tx;
    if ((NULL != p_transfer_tx) && (I3C_W_INTERNAL_STATE_MASTER_WRITE == p_ctrl->internal_state))
    {
        p_transfer_tx->p_api->disable(p_transfer_tx->p_ctrl);
    }

    /* Stop any DMAC assisted transfer for rx */
    const transfer_instance_t * p_transfer_rx = p_ctrl->p_cfg->p_transfer_rx;
    if ((NULL != p_transfer_rx) && (I3C_W_INTERNAL_STATE_MASTER_READ == p_ctrl->internal_state))
    {
        p_transfer_rx->p_api->disable(p_transfer_rx->p_ctrl);
    }
#endif

    /* Notify the application of the event. */
    callback_args.event_status = error_response;
    p_ctrl->p_cfg->p_callback(&callback_args);

    /* Update the Master's status. */
    p_ctrl->internal_state = I3C_W_INTERNAL_STATE_MASTER_IDLE;
}

/*******************************************************************************************************************//**
 * Dequeues data from the IBI Queue. If data length field is > 0 then keeps reading the IBI's data payload.
 * Updates callbacks arguments and informs the application via its callback.
 *
 * @param [in] p_ctrl    Pointer to an instance's control structure.
 **********************************************************************************************************************/
static void r_i3c_w_isr_ibi_handle (i3c_w_instance_ctrl_t * p_ctrl)
{
    /* Get IBI status from IBI QUEUE. */
    uint32_t ibi_queue_status_data_regval = p_ctrl->p_reg->I3C_IBI_QUEUE_STATUS_REG;
    uint8_t ibi_data_length =
        ((ibi_queue_status_data_regval) & I3C_I3C_IBI_QUEUE_STATUS_REG_DATA_LENGTH_Msk);
    uint8_t ibi_id = ((ibi_queue_status_data_regval) & I3C_I3C_IBI_QUEUE_STATUS_REG_IBI_ID_Msk) >>
                     I3C_W_IBI_PORT_ID_Pos;
    uint8_t ibi_rnw_bit = (((ibi_queue_status_data_regval) >> I3C_W_IBI_PORT_RNW_Pos) & 01U) ? 1 : 0;

    uint8_t ibi_last_sts = ((ibi_queue_status_data_regval) & I3C_W_IBI_PORT_LAST_STS_Msk) >>
                           I3C_W_IBI_PORT_LAST_STS_Pos;

    if (ibi_data_length > 0)
    {
        /* Update the total number of bytes read during the IBI transfer. */
        p_ctrl->ibi_transfer_count_final += ibi_data_length;

        /* Calculate the number of words that need to be read from the IBI Queue. */
        uint32_t ibi_data_length_w = (ibi_data_length + sizeof(uint32_t) - 1) / sizeof(uint32_t);

        for (uint32_t i = 0; i < ibi_data_length_w; i++)
        {
            /* Get the next word of data from the IBI Queue. */
            ibi_queue_status_data_regval = p_ctrl->p_reg->I3C_IBI_QUEUE_STATUS_REG;

            /*
             * Store the next word of data into the read buffer. If there is not enough space, a I3C_EVENT_IBI_READ_BUFFER_FULL
             * event will be called to notify the application that a new read buffer is required.
             */
            r_i3c_w_read_buffer_store(p_ctrl,
                                      &p_ctrl->ibi_buffer_descriptor,
                                      ibi_queue_status_data_regval,
                                      ibi_data_length,
                                      I3C_EVENT_IBI_READ_BUFFER_FULL);

            ibi_data_length -= I3C_W_DATA_BUFFER_LOCATION_SIZE;
        }
    }

    if (0 != ibi_last_sts)
    {
        /* Update callback arguments. */
        i3c_callback_args_t callback_args;
        callback_args.event = (i3c_event_t) (p_ctrl->internal_state & I3C_W_INTERNAL_EVENT_MASK);
        callback_args.event_status =
            (((ibi_queue_status_data_regval) >> I3C_W_IBI_PORT_STS_Pos) &
             0x1U) ? I3C_W_EVENT_STATUS_IBI_NACK_DISABLED : I3C_W_EVENT_STATUS_SUCCESS;
        callback_args.p_context = p_ctrl->p_cfg->p_context;
        callback_args.ibi_type = (I3C_W_HOT_JOIN_ID == ibi_id) &&
                                 (0 == ibi_rnw_bit) ? I3C_IBI_TYPE_HOT_JOIN : I3C_IBI_TYPE_INTERRUPT;
        callback_args.ibi_address = ibi_id;
        callback_args.transfer_size = p_ctrl->ibi_transfer_count_final;

        /* Fire user callback. */
        p_ctrl->ibi_buffer_descriptor = (i3c_w_read_buffer_descriptor_t) {
            0
        };
        p_ctrl->ibi_transfer_count_final = 0;
        p_ctrl->p_cfg->p_callback(&callback_args);
    }
}

/*******************************************************************************************************************//**
 * In case of ABORT situation, ACKs the ABORT interrupt, performs master error recovery, updates callbacks arguments and
 * informs the application via its callback.
 * In case of a TRANSFER ERROR, ACKs the TRANSFER ERROR interrupt and tries to get a response.
 *
 * @param [in] p_ctrl    Pointer to an instance's control structure.
 * @param [in] mask      Mask inticating the error's type.
 **********************************************************************************************************************/
static void r_i3c_w_isr_error_handle (i3c_w_instance_ctrl_t * p_ctrl, i3c_w_intr_source_t mask)
{
    i3c_w_extended_cfg_t const * p_extend = (i3c_w_extended_cfg_t const *) p_ctrl->p_cfg->p_extend;

    i3c_w_internal_state_t internal_state = (i3c_w_internal_state_t) p_ctrl->internal_state;

    if (mask & I3C_W_INT_TRANSFER_ABORT_STS)
    {
        /* Ack transfer abort interrupt. */
        p_ctrl->p_reg->I3C_INTR_STATUS_REG = I3C_I3C_INTR_STATUS_REG_TRANSFER_ABORT_STS_Msk;

        /* Flush all queues & FIFOs. */
        r_i3c_w_master_error_recovery(p_ctrl->p_reg, I3C_W_EVENT_STATUS_ABORTED,
                                      (i3c_w_internal_state_t) internal_state);

        /* Disable all interrupts except IBI threshold event. */
        r_i3c_w_enable_irq_sources(p_ctrl->p_reg, p_extend->gen_irq, I3C_W_INT_IBI_THLD_STS);

        /* Disable all dedicated HW events except IBI threshold event. */
        p_ctrl->p_reg->I3C_MASK_REG = I3C_I3C_MASK_REG_IB_IRQ_MASK_Msk;

        /* Notify the application of the event. */
        i3c_callback_args_t callback_args;
        callback_args.event = (i3c_event_t) (internal_state & I3C_W_INTERNAL_EVENT_MASK);
        callback_args.event_status = I3C_W_EVENT_STATUS_ABORTED;
        callback_args.p_context = p_ctrl->p_cfg->p_context;
        callback_args.transfer_size = r_i3c_w_mask_response(p_ctrl->cmd_response.response,
                                                            I3C_W_RESP_DATA_LEN_Msk,
                                                            I3C_W_RESP_DATA_LEN_Pos);
        p_ctrl->p_cfg->p_callback(&callback_args);

        /* Update the Master's status. */
        p_ctrl->internal_state = I3C_W_INTERNAL_STATE_MASTER_IDLE;
    }
    else
    {
        /* Ack transfer error interrupt. */
        p_ctrl->p_reg->I3C_INTR_STATUS_REG = I3C_I3C_INTR_STATUS_REG_TRANSFER_ERR_STS_Msk;

        /* Get the response to identify the transfer error source. */
        r_i3c_w_isr_resp_get(p_ctrl);
    }
}

/*******************************************************************************************************************//**
 * ISR for handling the Generic IRQ. The Generic IRQ occurs on CMD Queue Empty, TX Empty, RX Full, IBI Request,
 * Transfer error events.
 **********************************************************************************************************************/
void i3c_w_generic_isr (void)
{
    /* Save context if RTOS is used */
    FSP_CONTEXT_SAVE;

    IRQn_Type irq = R_FSP_CurrentIrqGet();
    i3c_w_instance_ctrl_t * p_ctrl = (i3c_w_instance_ctrl_t *) R_FSP_IsrContextGet(irq);
    R_BSP_IrqStatusClear(irq);

    /* Read interrupt state. */
    uint32_t mask = p_ctrl->p_reg->I3C_INTR_STATUS_REG;

    /* Get the event mask. */
    mask &= p_ctrl->p_reg->I3C_INTR_SIGNAL_EN_REG;

    if ((mask & I3C_W_INT_TRANSFER_ERR_STS) || (mask & I3C_W_INT_TRANSFER_ABORT_STS))
    {
        /* Ack transfer error interrupt & perform the necessary error recovery. */
        r_i3c_w_isr_error_handle(p_ctrl, (i3c_w_intr_source_t) mask);

        /* Restore context if RTOS is used */
        FSP_CONTEXT_RESTORE;

        return;
    }

    if (mask & I3C_W_INT_IBI_THLD_STS)
    {
        /* Handle an IBI interrupt. */
        r_i3c_w_isr_ibi_handle(p_ctrl);
    }

    if (mask & I3C_W_INT_CMD_QUEUE_READY_STS)
    {
        /* Send the transfer & argument command descriptors. */
        r_i3c_w_isr_cmd_send(p_ctrl);
    }

    if (mask & I3C_W_INT_TX_THLD_STS)
    {
        /* Write the transfer data to the transmit FIFO. */
        r_i3c_w_isr_tx_write(p_ctrl);
    }

    if (mask & I3C_W_INT_RX_THLD_STS)
    {
        /* Read the transfer data from the receive FIFO. */
        r_i3c_w_isr_rx_read(p_ctrl);
    }

    if (mask & I3C_W_INT_RESP_READY_STS)
    {
        /* Get the response descriptor. */
        r_i3c_w_isr_resp_get(p_ctrl);
    }

    /* Restore context if RTOS is used */
    FSP_CONTEXT_RESTORE;
}

/*******************************************************************************************************************//**
 * ISR for handling the dedicated TX, RX & TXR IRQs.
 * TX & RX IRQs are only considered when DTC support is enabled. Otherwise you get the same events through the Generic
 * interrupt.
 * The Transmit End IRQ occurs on completion of a transfer, when STOP condition is detected.
 **********************************************************************************************************************/
void i3c_w_dedicated_isr (void)
{
    /* Save context if RTOS is used */
    FSP_CONTEXT_SAVE;

    IRQn_Type irq = R_FSP_CurrentIrqGet();
    i3c_w_instance_ctrl_t * p_ctrl = (i3c_w_instance_ctrl_t *) R_FSP_IsrContextGet(irq);
    R_BSP_IrqStatusClear(irq);

#if (I3C_W_CFG_TRANSFER_API_SUPPORT == 2)
    i3c_w_extended_cfg_t const * p_extend = (i3c_w_extended_cfg_t const *) p_ctrl->p_cfg->p_extend;

    /* If this is the interrupt that got fired after DTC transfer,
     * ignore it as the DTC has already taken care of the data transfer */
    if (irq == p_extend->rx_irq)
    {
        p_ctrl->p_reg->I3C_MASK_REG_b.RX_IRQ_MASK = 0;
        R_BSP_IrqClearPending(p_extend->rx_irq);

        /* Fire user callback when RESTART condition enabled. */
        if (p_ctrl->restart)
        {
            r_i3c_w_call_callback(p_ctrl);
        }
    }
    else if (irq == p_extend->tx_irq)
    {
        p_ctrl->p_reg->I3C_MASK_REG_b.TXE_IRQ_MASK = 0;
        R_BSP_IrqClearPending(p_extend->tx_irq);

        /* Fire user callback when RESTART condition enabled */
        if (p_ctrl->restart)
        {
            r_i3c_w_call_callback(p_ctrl);
        }
    }
    else
#endif
    {
        uint32_t internal_state = p_ctrl->internal_state;

        i3c_callback_args_t callback_args;
        callback_args.event = (i3c_event_t) (internal_state & I3C_W_INTERNAL_EVENT_MASK);
        callback_args.event_status = I3C_W_EVENT_STATUS_TRANSMIT_END;
        callback_args.p_context = p_ctrl->p_cfg->p_context;

        /* Fire user callback. */
        p_ctrl->p_cfg->p_callback(&callback_args);
    }

    /* Restore context if RTOS is used */
    FSP_CONTEXT_RESTORE;
}

/*******************************************************************************************************************//**
 * Perform error recovery
 *
 * @param [in] i3c_base_reg     The I3C registers for this channel.
 * @param [in] error_response   The error response for the transfer.
 * @param [in] internal_state   Master's internal state.
 **********************************************************************************************************************/
void r_i3c_w_master_error_recovery (I3C_Type             * i3c_base_reg,
                                    uint32_t               error_response,
                                    i3c_w_internal_state_t internal_state)
{
    /* Reset the Command Queue. */
    uint32_t mask = I3C_I3C_RESET_CTRL_REG_CMD_QUEUE_RST_Msk;

    if (I3C_W_EVENT_STATUS_ABORTED == error_response)
    {
        /* Reset all FIFOs and Queues. */
        mask |= I3C_I3C_RESET_CTRL_REG_IBI_QUEUE_RST_Msk | I3C_I3C_RESET_CTRL_REG_RX_FIFO_RST_Msk |
                I3C_I3C_RESET_CTRL_REG_TX_FIFO_RST_Msk | I3C_I3C_RESET_CTRL_REG_RESP_QUEUE_RST_Msk;
    }
    else
    {
        if (I3C_W_INTERNAL_STATE_MASTER_WRITE == internal_state)
        {
            /* Reset TX FIFO. */
            mask |= I3C_I3C_RESET_CTRL_REG_TX_FIFO_RST_Msk;
        }
        else if (I3C_W_INTERNAL_STATE_MASTER_READ == internal_state)
        {
            /* Reset RX FIFO. */
            mask |= I3C_I3C_RESET_CTRL_REG_RX_FIFO_RST_Msk;
        }
    }

    i3c_base_reg->I3C_RESET_CTRL_REG = mask;
    while ((i3c_base_reg->I3C_RESET_CTRL_REG & mask) != 0)
    {
    }

    /* Resume controller from HALT state. */
    i3c_base_reg->I3C_DEVICE_CTRL_REG_b.RESUME = 1;
}

/*******************************************************************************************************************//**
 * Update callback arguments & call user's callback
 *
 * @param [in] p_ctrl    Pointer to an instance's control structure.
 **********************************************************************************************************************/
void r_i3c_w_call_callback (i3c_w_instance_ctrl_t * p_ctrl)
{
    i3c_w_extended_cfg_t const * p_extend = (i3c_w_extended_cfg_t const *) p_ctrl->p_cfg->p_extend;

    /* Disable all interrupts except IBI threshold event. */
    r_i3c_w_enable_irq_sources(p_ctrl->p_reg, p_extend->gen_irq, I3C_W_INT_IBI_THLD_STS);

    /* Disable all dedicated HW events except IBI threshold event. */
    p_ctrl->p_reg->I3C_MASK_REG = I3C_I3C_MASK_REG_IB_IRQ_MASK_Msk;

#if I3C_W_CFG_TRANSFER_API_SUPPORT == 2

    /* Stop any DTC assisted transfer for tx */
    const transfer_instance_t * p_transfer_tx = p_ctrl->p_cfg->p_transfer_tx;
    if ((NULL != p_transfer_tx) && (I3C_W_INTERNAL_STATE_MASTER_WRITE == p_ctrl->internal_state))
    {
        p_transfer_tx->p_api->disable(p_transfer_tx->p_ctrl);
    }

    /* Stop any DTC assisted transfer for rx */
    const transfer_instance_t * p_transfer_rx = p_ctrl->p_cfg->p_transfer_rx;
    if ((NULL != p_transfer_rx) && (I3C_W_INTERNAL_STATE_MASTER_READ == p_ctrl->internal_state))
    {
        p_transfer_rx->p_api->disable(p_transfer_rx->p_ctrl);
    }
#endif

    /* Notify the application of the event. */
    i3c_callback_args_t callback_args;
    callback_args.event = (i3c_event_t) (p_ctrl->internal_state & I3C_W_INTERNAL_EVENT_MASK);
    callback_args.event_status = 0;
    callback_args.p_context = p_ctrl->p_cfg->p_context;

    if (I3C_W_INTERNAL_STATE_MASTER_READ == p_ctrl->internal_state)
    {
        callback_args.transfer_size = p_ctrl->read_buffer_descriptor.count;
    }
    else if ((I3C_W_INTERNAL_STATE_MASTER_WRITE == p_ctrl->internal_state) ||
             (I3C_W_INTERNAL_STATE_MASTER_SDA_WRITE == p_ctrl->internal_state))
    {
        callback_args.transfer_size = p_ctrl->write_buffer_descriptor.count;
    }

    p_ctrl->p_cfg->p_callback(&callback_args);

    /* Update the Master's status. */
    p_ctrl->internal_state = I3C_W_INTERNAL_STATE_MASTER_IDLE;
}
