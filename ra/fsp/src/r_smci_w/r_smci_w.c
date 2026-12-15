/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/
#include "r_smci_w.h"

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/

/* "SMCI" in ASCII.  Used to determine if the control block is open. */
#define SMCI_W_OPEN              (0x534D4349U) /*literal ascii 'SMCI'*/

#define SMCI_W_HALF_BYTE_MASK    (0xF)
#define SMCI_W_BYTE_MASK         (0xFF)
#define SMCI_W_FIVE_BIT_MASK     (0x1F)

#define SMCI_W_CEILING_FUNC(quotient, divisor)    (((quotient) + ((divisor) - 1UL)) / (divisor))
#define SMCI_W_DIVN_FREQ         32000000
#define SMCI_W_MIN(a, b)                          (((a) < (b)) ? (a) : (b))

/***********************************************************************************************************************
 * Private constants
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/

#if defined(__ARMCC_VERSION) || defined(__ICCARM__)
typedef void (BSP_CMSE_NONSECURE_CALL * smci_w_prv_ns_callback)(smci_callback_args_t * p_args);
#elif defined(__GNUC__)
typedef BSP_CMSE_NONSECURE_CALL void (*volatile smci_w_prv_ns_callback)(smci_callback_args_t * p_args);
#endif

/***********************************************************************************************************************
 * Private function prototypes
 **********************************************************************************************************************/
static void r_smci_w_irqs_cfg(smci_w_instance_ctrl_t * const p_ctrl);
static void r_smci_w_config_set(smci_w_instance_ctrl_t * const p_ctrl, smci_transfer_mode_t * p_transfer_mode_params);

static fsp_err_t r_smci_w_brr_calculate(smci_speed_params_t const * const p_speed_params,
                                        uint32_t                          baud_rate_error_x_1000,
                                        smci_baud_setting_t * const       p_baud_setting);
static void r_smci_w_baud_set(UART3_Type * p_smci_w_reg, smci_baud_setting_t const * const p_baud_setting);

static void r_smci_w_start_guard_timer(smci_w_instance_ctrl_t * p_ctrl, uint32_t cycles);

static void    r_smci_w_stop_guard_timer(smci_w_instance_ctrl_t * p_ctrl);
static uint8_t r_smci_w_iso7816_calc_clk_div(uint16_t fmax);

void        smci_w_gen_isr(void);
static void r_smci_w_fifo_cfg(smci_w_instance_ctrl_t * const p_ctrl);
static void r_smci_w_txi_handler(smci_w_instance_ctrl_t * const p_ctrl);
static void r_smci_w_rxi_handler(smci_w_instance_ctrl_t * const p_ctrl);
static void r_smci_w_timer_exprire_handler(smci_w_instance_ctrl_t * const p_ctrl);

/***********************************************************************************************************************
 * Private global variables
 **********************************************************************************************************************/

/* SMCI on SCI HAL API mapping for SMCI interface */
const smci_api_t g_smci_on_smci_w =
{
    .open            = R_SMCI_W_Open,
    .close           = R_SMCI_W_Close,
    .write           = R_SMCI_W_Write,
    .read            = R_SMCI_W_Read,
    .transferModeSet = R_SMCI_W_TransferModeSet,
    .baudSet         = R_SMCI_W_BaudSet,
    .statusGet       = R_SMCI_W_StatusGet,
    .clockControl    = R_SMCI_W_ClockControl,
    .callbackSet     = R_SMCI_W_CallbackSet,
};

/*******************************************************************************************************************//**
 * @addtogroup SMCI_W
 * @{
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

/*******************************************************************************************************************//**
 * Configures the Smart Card Interface driver based on the input configurations. The interface stays in the clock-off
 * state without enabling reception at the end of this function. ISO7816-3 default communication parameters are used to initial
 * ize SMCI port speed and parameters, as the ATR message is always sent in that format.  Only if Inverse convention is
 * expected should the transfer mode be changed after reset.  Implements @ref smci_api_t::open
 *
 * @param[inout]  p_api_ctrl               Pointer to SMCI control block that is to be opened
 * @param[in] p_cfg                        Pointer to the config structure that shall be used to set parameters of the SMCI
 *                                         baud calculations needed to be have done and set into
 *                                         p_cfg->p_extend->p_smci_baud_setting
 *
 * @retval  FSP_SUCCESS                    Channel opened successfully.
 * @retval  FSP_ERR_ASSERTION              Pointer to SMCI control block or configuration structure is NULL.
 * @retval  FSP_ERR_IP_CHANNEL_NOT_PRESENT The requested channel does not exist on this MCU.
 * @retval  FSP_ERR_ALREADY_OPEN           Control block has already been opened or channel is being used by another
 *                                         instance. Call close() then open() to reconfigure.
 * @retval  FSP_ERR_INVALID_HW_CONDITION   Communication power domain is not activated.
 * @retval  FSP_ERR_INVALID_MODE           UART3 is already opened.
 *
 * @return                       See @ref RENESAS_ERROR_CODES or functions called by this function for other possible
 *                               return codes.
 **********************************************************************************************************************/
fsp_err_t R_SMCI_W_Open (smci_ctrl_t * const p_api_ctrl, smci_cfg_t const * const p_cfg)
{
    smci_w_instance_ctrl_t * p_ctrl = (smci_w_instance_ctrl_t *) p_api_ctrl;
    smci_w_extended_cfg_t  * p_ext;
    smci_transfer_mode_t     comm_params;

#if (SMCI_W_CFG_PARAM_CHECKING_ENABLE)

    /* Check parameters. */
    FSP_ASSERT(NULL != p_ctrl);
    FSP_ASSERT(NULL != p_cfg);

    FSP_ERROR_RETURN(SMCI_W_OPEN != p_ctrl->open, FSP_ERR_ALREADY_OPEN);

    FSP_ASSERT(NULL != p_cfg->p_extend);
    FSP_ASSERT(((smci_w_extended_cfg_t *) p_cfg->p_extend)->gen_irq >= 0);
    FSP_ERROR_RETURN(bsp_pd_is_up_check(BSP_PD_COM), FSP_ERR_INVALID_HW_CONDITION);
#endif

    p_ext = (smci_w_extended_cfg_t *) p_cfg->p_extend;

#if (SMCI_W_CFG_PARAM_CHECKING_ENABLE)
    FSP_ASSERT(NULL != p_ext->p_smci_baud_setting);

    /* Make sure this channel exists. */
    FSP_ERROR_RETURN(BSP_FEATURE_SMCI_CHANNELS & (1U << p_cfg->channel), FSP_ERR_IP_CHANNEL_NOT_PRESENT);

    /* If UART3 is already used, iso7816 mode cannot be used. */
    FSP_ERROR_RETURN(0 == (CRG_COM->CLK_COM_REG & CRG_COM_SET_CLK_COM_REG_UART3_ENABLE_Msk), FSP_ERR_INVALID_MODE);
#endif

    p_ctrl->p_reg = (UART3_Type *) (UART3_BASE);
    p_ctrl->p_cfg = p_cfg;

    p_ctrl->p_callback        = p_cfg->p_callback;
    p_ctrl->p_context         = p_cfg->p_context;
    p_ctrl->p_callback_memory = NULL;

    /* Configure the interrupts. */
    r_smci_w_irqs_cfg(p_ctrl);

    /* Enable the SMCI channel and reset the registers to their initial state. */
    uint32_t srr_reg_val = p_ctrl->p_reg->UART3_SRR_REG;

    /* Tx fifo flush */
    FSP_REG_VAR_FIELD_SET(UART3, UART3_SRR_REG, UART_XFR, srr_reg_val, 1);

    /* Rx fifo flush */
    FSP_REG_VAR_FIELD_SET(UART3, UART3_SRR_REG, UART_RFR, srr_reg_val, 1);
    p_ctrl->p_reg->UART3_SRR_REG = srr_reg_val;

    /* Read also RBR in order to make sure that the character timeout IRQ (if any) is cleared. */
    (void) p_ctrl->p_reg->UART3_RBR_THR_DLL_REG;

    /* Enable SMCI peripheral clock. */
    CRG_COM->SET_CLK_COM_REG = CRG_COM_SET_CLK_COM_REG_UART3_ENABLE_Msk;

    /* Enable ISO7816 mode */
    p_ctrl->p_reg->UART3_CONFIG_REG_b.ISO7816_ENABLE = 1;

    if (true == ((smci_w_extended_cfg_t *) p_ctrl->p_cfg->p_extend)->use_fifo)
    {
        p_ctrl->fifo_depth = BSP_FEATURE_UART_FIFO_DEPTH;
    }
    else
    {
        p_ctrl->fifo_depth = 0;
    }

    r_smci_w_fifo_cfg(p_ctrl);

    /* Initialize UART3 registers in Smart Card Mode" */
    comm_params.protocol   = SMCI_PROTOCOL_TYPE_T0;
    comm_params.convention = SMCI_CONVENTION_TYPE_DIRECT;
    comm_params.gsm_mode   = false;
    r_smci_w_config_set(p_ctrl, &comm_params);

    p_ctrl->p_tx_src          = NULL;
    p_ctrl->tx_src_bytes      = 0U;
    p_ctrl->p_rx_dest         = NULL;
    p_ctrl->rx_dest_bytes     = 0;
    p_ctrl->rx_bytes_received = 0;

    /* NOTE: Receiver and its interrupt masks are enabled at clock out. */
    /* NOTE: Transmitter and its interrupt masks are enabled in SMCI_W_Write(). */
    R_BSP_IrqEnable(((smci_w_extended_cfg_t *) p_ctrl->p_cfg->p_extend)->gen_irq);

    r_smci_w_baud_set(p_ctrl->p_reg, p_ext->p_smci_baud_setting);

    p_ctrl->open       = SMCI_W_OPEN;
    p_ctrl->smci_state = SMCI_STATE_IDLE_CLOCK_OFF;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Transmits user specified number of bytes from the source buffer pointer. Implements @ref smci_api_t::write
 *
 * @param[inout]  p_api_ctrl             Pointer to SMCI control block that is to be opened
 * @param[in]     p_src                  Pointer to buffer that will be written out
 * @param[in]     bytes                  Number of bytes to be transferred
 *
 * @retval  FSP_SUCCESS                  Data transmission started successfully.
 * @retval  FSP_ERR_ASSERTION            Pointer to SMCI control block is NULL.
 * @retval  FSP_ERR_NOT_OPEN             The control block has not been opened
 * @retval  FSP_ERR_IN_USE               A SMCI transmission is in progress
 *
 * @return                       See @ref RENESAS_ERROR_CODES or functions called by this function for other possible
 *                               return codes.
 *
 **********************************************************************************************************************/
fsp_err_t R_SMCI_W_Write (smci_ctrl_t * const p_api_ctrl, uint8_t const * const p_src, uint32_t const bytes)
{
    smci_w_instance_ctrl_t * p_ctrl = (smci_w_instance_ctrl_t *) p_api_ctrl;

#if (SMCI_W_CFG_PARAM_CHECKING_ENABLE)
    FSP_ASSERT(NULL != p_ctrl);
    FSP_ASSERT(NULL != p_src);
    FSP_ASSERT(0U != bytes);
    FSP_ERROR_RETURN(0U == p_ctrl->tx_src_bytes, FSP_ERR_IN_USE);
    FSP_ERROR_RETURN(SMCI_W_OPEN == p_ctrl->open, FSP_ERR_NOT_OPEN);
#endif

    if (true == ((smci_w_extended_cfg_t *) p_ctrl->p_cfg->p_extend)->use_guard_timer)
    {
        r_smci_w_stop_guard_timer(p_ctrl);

        /* Close timer expired IRQ mask. */
        p_ctrl->p_reg->UART3_CTRL_REG_b.ISO7816_TIM_EXPIRED_IRQMASK = 0;
    }

    /* Disable Transmit interrupts */
    uint32_t ier_reg_val = p_ctrl->p_reg->UART3_IER_DLH_REG;
    FSP_REG_VAR_FIELD_SET(UART3, UART3_IER_DLH_REG, ETBEI_DLH1, ier_reg_val, 0);
    FSP_REG_VAR_FIELD_SET(UART3, UART3_IER_DLH_REG, PTIME_DLH7, ier_reg_val, 0);
    p_ctrl->p_reg->UART3_IER_DLH_REG = ier_reg_val;

    p_ctrl->tx_src_bytes = bytes;
    p_ctrl->p_tx_src     = p_src;

    p_ctrl->smci_state = SMCI_STATE_TX_PROGRESSING;

    /* Enable the TX interrupt before putting data in RBR reg. */

    /* Enable Transmit interrupts */
    ier_reg_val = p_ctrl->p_reg->UART3_IER_DLH_REG;
    FSP_REG_VAR_FIELD_SET(UART3, UART3_IER_DLH_REG, ETBEI_DLH1, ier_reg_val, 1);
    FSP_REG_VAR_FIELD_SET(UART3, UART3_IER_DLH_REG, PTIME_DLH7, ier_reg_val, 1);
    p_ctrl->p_reg->UART3_IER_DLH_REG = ier_reg_val;

    if (true == ((smci_w_extended_cfg_t *) p_ctrl->p_cfg->p_extend)->use_guard_timer)
    {
        /* Open timer expired IRQ mask. */
        p_ctrl->p_reg->UART3_CTRL_REG_b.ISO7816_TIM_EXPIRED_IRQMASK = 1;
        r_smci_w_start_guard_timer(p_ctrl, ((smci_w_extended_cfg_t *) p_ctrl->p_cfg->p_extend)->guard_timer_cycles);
    }

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Receives user specified number of bytes into destination buffer pointer. Receiving is done at the isr level as
 *  there is no FIFO.  If 0 is passed in as the length, reception will always invoke the user callback.
 * Implements @ref smci_api_t::read
 *
 * @param[inout]  p_api_ctrl             Pointer to SMCI control block that is to be opened
 * @param[inout] p_dest                  Pointer to the buffer top be read into
 * @param[in] bytes                      Number of bytes to copy from the SMCI receive register
 *
 * @retval  FSP_SUCCESS                  Data reception successfully ends.
 * @retval  FSP_ERR_ASSERTION            Pointer to SMCI control block or read buffer is NULL.
 * @retval  FSP_ERR_NOT_OPEN             The control block has not been opened
 * @retval  FSP_ERR_IN_USE               A previous read operation is still in progress.
 *
 * @return                       See @ref RENESAS_ERROR_CODES or functions called by this function for other possible
 *                               return codes.
 *
 **********************************************************************************************************************/
fsp_err_t R_SMCI_W_Read (smci_ctrl_t * const p_api_ctrl, uint8_t * const p_dest, uint32_t const bytes)
{
    smci_w_instance_ctrl_t * p_ctrl = (smci_w_instance_ctrl_t *) p_api_ctrl;
#if (SMCI_W_CFG_PARAM_CHECKING_ENABLE)
    FSP_ASSERT(NULL != p_ctrl);
    FSP_ASSERT((NULL != p_dest) || (bytes == 0));
    FSP_ERROR_RETURN(SMCI_W_OPEN == p_ctrl->open, FSP_ERR_NOT_OPEN);
    FSP_ERROR_RETURN((bytes == 0) || (0U == p_ctrl->rx_dest_bytes - p_ctrl->rx_bytes_received), FSP_ERR_IN_USE);
#endif
    if (0 == bytes)                    /* 0 bytes indicate a reset of the read states */
    {
        p_ctrl->smci_state = SMCI_STATE_TX_RX_IDLE;
    }

#if (SMCI_W_CFG_PARAM_CHECKING_ENABLE)
    FSP_ERROR_RETURN((SMCI_STATE_TX_RX_IDLE == p_ctrl->smci_state), FSP_ERR_IN_USE);
#endif

    if (true == ((smci_w_extended_cfg_t *) p_ctrl->p_cfg->p_extend)->use_guard_timer)
    {
        r_smci_w_stop_guard_timer(p_ctrl);

        /* Close timer expired IRQ mask. */
        p_ctrl->p_reg->UART3_CTRL_REG_b.ISO7816_TIM_EXPIRED_IRQMASK = 0;
    }

    /* Disable Rx-generic and line-status interrupts before applying read configuration */
    uint32_t ier_reg_val = p_ctrl->p_reg->UART3_IER_DLH_REG;
    FSP_REG_VAR_FIELD_SET(UART3, UART3_IER_DLH_REG, ERBFI_DLH0, ier_reg_val, 0);
    FSP_REG_VAR_FIELD_SET(UART3, UART3_IER_DLH_REG, ELSI_DLH2, ier_reg_val, 0);
    p_ctrl->p_reg->UART3_IER_DLH_REG = ier_reg_val;

    /* Save the destination address and size for use in rxi_isr. */
    p_ctrl->p_rx_dest         = p_dest;
    p_ctrl->rx_dest_bytes     = bytes;
    p_ctrl->rx_bytes_received = 0;

    /* Enable receiver and its interrupt */
    ier_reg_val = p_ctrl->p_reg->UART3_IER_DLH_REG;
    FSP_REG_VAR_FIELD_SET(UART3, UART3_IER_DLH_REG, ERBFI_DLH0, ier_reg_val, 1);
    FSP_REG_VAR_FIELD_SET(UART3, UART3_IER_DLH_REG, ELSI_DLH2, ier_reg_val, 1);
    p_ctrl->p_reg->UART3_IER_DLH_REG = ier_reg_val;

    if (true == ((smci_w_extended_cfg_t *) p_ctrl->p_cfg->p_extend)->use_guard_timer)
    {
        /* Open timer expired IRQ mask. */
        p_ctrl->p_reg->UART3_CTRL_REG_b.ISO7816_TIM_EXPIRED_IRQMASK = 1;
        r_smci_w_start_guard_timer(p_ctrl, ((smci_w_extended_cfg_t *) p_ctrl->p_cfg->p_extend)->guard_timer_cycles);
    }

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Updates the settings of block transfer mode and data transfer convention. The SCMR and SMR_SMCI registers
 * will be set according to the input arguments of protocol type, data convention type, and mode.
 * Implements @ref smci_api_t::transferModeSet
 *
 * @param[inout] p_api_ctrl             Pointer to SMCI control block that is to be modified
 * @param[in]    p_transfer_mode_params Pointer to SMCI settings like protocol, convention, and gsm_mode
 *
 * @warning This terminates any in-progress transmission and reception.
 *
 * @retval  FSP_SUCCESS                  Transfer mode and data transfer direction was successfully changed.
 * @retval  FSP_ERR_IN_USE               Unable to change transfer mode as device has clock off or is actively RX or TX
 * @retval  FSP_ERR_ASSERTION            Null pointer was passed as a parameter
 * @retval  FSP_ERR_NOT_OPEN             The control block has not been opened
 *
 * @return                       See @ref RENESAS_ERROR_CODES or functions called by this function for other possible
 *                               return codes.
 **********************************************************************************************************************/
fsp_err_t R_SMCI_W_TransferModeSet (smci_ctrl_t * const                p_api_ctrl,
                                    smci_transfer_mode_t const * const p_transfer_mode_params)

{
    smci_w_instance_ctrl_t * p_ctrl = (smci_w_instance_ctrl_t *) p_api_ctrl;

#if (SMCI_W_CFG_PARAM_CHECKING_ENABLE)

    /* Check parameters. */
    FSP_ASSERT(NULL != p_ctrl);
    FSP_ASSERT(NULL != p_transfer_mode_params);

    FSP_ERROR_RETURN(SMCI_W_OPEN == p_ctrl->open, FSP_ERR_NOT_OPEN);

    FSP_ERROR_RETURN((SMCI_STATE_IDLE_CLOCK_OFF == p_ctrl->smci_state) ||
                     (SMCI_STATE_TX_RX_IDLE == p_ctrl->smci_state),
                     FSP_ERR_IN_USE);
#endif

    /* Store current interrupt active masks. */
    uint32_t current_ier_reg = p_ctrl->p_reg->UART3_IER_DLH_REG;

    /* Disable all transmitter/receiver masks. */
    p_ctrl->p_reg->UART3_IER_DLH_REG = 0;

    p_ctrl->p_tx_src = NULL;

    /* Apply parity settings depending on trnasfer mode. */
    uint32_t lcr_reg_val = p_ctrl->p_reg->UART3_LCR_REG;

    if (SMCI_CONVENTION_TYPE_DIRECT == p_transfer_mode_params->convention)
    {
        p_ctrl->p_reg->UART3_CONFIG_REG_b.ISO7816_CONVENTION = 0;

        FSP_REG_VAR_FIELD_SET(UART3, UART3_LCR_REG, UART_PEN, lcr_reg_val, 1);

        /* Even parity for Direct convention. */
        FSP_REG_VAR_FIELD_SET(UART3, UART3_LCR_REG, UART_EPS, lcr_reg_val, 1);
    }
    else if (SMCI_CONVENTION_TYPE_INVERSE == p_transfer_mode_params->convention)
    {
        p_ctrl->p_reg->UART3_CONFIG_REG_b.ISO7816_CONVENTION = 1;
        FSP_REG_VAR_FIELD_SET(UART3, UART3_LCR_REG, UART_PEN, lcr_reg_val, 1);

        /* Odd parity for Inverse convention. */
        FSP_REG_VAR_FIELD_SET(UART3, UART3_LCR_REG, UART_EPS, lcr_reg_val, 0);
    }

    p_ctrl->p_reg->UART3_LCR_REG = lcr_reg_val;

    /* restore active interrupt masks. */
    p_ctrl->p_reg->UART3_IER_DLH_REG = current_ier_reg;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Updates the baud rate and clock output. p_baud_setting is a pointer to a smci_baud_setting_t structure that needs
 * to have already been filled by R_SMCI_W_BaudCalculate
 * Implements @ref smci_api_t::baudSet
 *
 * @warning This terminates any in-progress transmission.
 *
 * @param[inout] p_api_ctrl              Pointer to SMCI control block that is to be modified
 * @param[in]    p_baud_setting          Pointer to baud setting information to be written to the SMCI hardware registers
 *
 * @retval  FSP_SUCCESS                  Baud rate was successfully changed.
 * @retval  FSP_ERR_ASSERTION            Pointer to SMCI control block or p_baud_setting is NUL
 * @retval  FSP_ERR_NOT_OPEN             The control block has not been opened
 * @retval  FSP_ERR_INVALID_ARGUMENT     The p_baud_setting does not seem to be set correctly
 **********************************************************************************************************************/
fsp_err_t R_SMCI_W_BaudSet (smci_ctrl_t * const p_api_ctrl, void const * const p_baud_setting)
{
    smci_w_instance_ctrl_t * p_ctrl = (smci_w_instance_ctrl_t *) p_api_ctrl;

#if (SMCI_W_CFG_PARAM_CHECKING_ENABLE)

    /* Check parameters. */
    FSP_ASSERT(NULL != p_ctrl);
    FSP_ASSERT(NULL != p_baud_setting);
    FSP_ERROR_RETURN(SMCI_W_OPEN == p_ctrl->open, FSP_ERR_NOT_OPEN);
#endif

    /* Store current interrupt active masks. */
    uint32_t current_ier_reg = p_ctrl->p_reg->UART3_IER_DLH_REG;

    /* Disable all transmitter/receiver masks. */
    p_ctrl->p_reg->UART3_IER_DLH_REG = 0;

    p_ctrl->p_tx_src = NULL;

    /* Apply new baud rate register settings. */
    r_smci_w_baud_set(p_ctrl->p_reg, p_baud_setting);

    /* restore active interrupt masks. */
    p_ctrl->p_reg->UART3_IER_DLH_REG = current_ier_reg;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Provides the state of the driver and the # of bytes received since read was called
 * Implements @ref smci_api_t::statusGet
 *
 * @param[in]  p_api_ctrl     Pointer to SMCI control block of this SMCI instance
 * @param[out] p_status       Pointer structure that will be filled in with status info
 *
 * @retval  FSP_SUCCESS                  Information stored in provided p_info.
 * @retval  FSP_ERR_ASSERTION            Pointer to SMCI control block, or info structure is NULL.
 * @retval  FSP_ERR_NOT_OPEN             The control block has not been opened
 **********************************************************************************************************************/
fsp_err_t R_SMCI_W_StatusGet (smci_ctrl_t * const p_api_ctrl, smci_status_t * const p_status)
{
    smci_w_instance_ctrl_t * p_ctrl = (smci_w_instance_ctrl_t *) p_api_ctrl;

#if (SMCI_W_CFG_PARAM_CHECKING_ENABLE)
    FSP_PARAMETER_NOT_USED(NULL != p_api_ctrl);
    FSP_ASSERT(NULL != p_ctrl);
    FSP_ASSERT(NULL != p_status);
    FSP_ERROR_RETURN(SMCI_W_OPEN == p_ctrl->open, FSP_ERR_NOT_OPEN);
#endif

    p_status->smci_state = p_ctrl->smci_state;

    /* the number of bytes received */
    p_status->bytes_recvd = p_ctrl->rx_bytes_received;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Enable or disable the clock signal that is provided by interface the baud rate. When the clock is enabled, reception
 * is enabled at the end of this function. "Clock output control as defined in section 34.6.8 "Clock Output Control in
 * Smart Card Interface Mode" in the RA6M3 manual R01UH0886EJ0100 or the relevant section for the MCU being used.
 * Implements @ref smci_api_t::clockControl
 *
 * @warning This terminates any in-progress transmission and reception.
 *
 * @param[inout]  p_api_ctrl             Pointer to SMCI control block
 * @param[in]     clock_enable           true=Enable or false=disable the Smart Card Interface clock
 *
 * @retval  FSP_SUCCESS                  Clock output setting was successfully changed.
 * @retval  FSP_ERR_ASSERTION            Pointer to SMCI control block is NULL
 * @retval  FSP_ERR_NOT_OPEN             The control block has not been opened
 * @retval  FSP_ERR_INVALID_MODE         Clock cannot be disabled if GSM mode isnt active
 *
 **********************************************************************************************************************/
fsp_err_t R_SMCI_W_ClockControl (smci_ctrl_t * const p_api_ctrl, bool clock_enable)
{
    smci_w_instance_ctrl_t * p_ctrl = (smci_w_instance_ctrl_t *) p_api_ctrl;

#if (SMCI_W_CFG_PARAM_CHECKING_ENABLE)

    /* Check parameters. */
    FSP_ASSERT(NULL != p_ctrl);
    FSP_ERROR_RETURN(SMCI_W_OPEN == p_ctrl->open, FSP_ERR_NOT_OPEN);
#endif

    /* Close transmitter and receiver interrupts.*/
    p_ctrl->p_reg->UART3_IER_DLH_REG = 0;

    if (clock_enable)
    {
        /* Output clock */
        p_ctrl->p_reg->UART3_CTRL_REG_b.ISO7816_CLK_EN = 1;

        /* Enable receiver interrupts as default */
        uint32_t ier_reg_val = p_ctrl->p_reg->UART3_IER_DLH_REG;
        FSP_REG_VAR_FIELD_SET(UART3, UART3_IER_DLH_REG, ERBFI_DLH0, ier_reg_val, 1);
        FSP_REG_VAR_FIELD_SET(UART3, UART3_IER_DLH_REG, ELSI_DLH2, ier_reg_val, 1);
        p_ctrl->p_reg->UART3_IER_DLH_REG = ier_reg_val;

        /* indicate we are ready to transmit*/
        p_ctrl->smci_state = SMCI_STATE_TX_RX_IDLE;
    }
    else
    {
        /* stop iso7816 clock */
        p_ctrl->p_reg->UART3_CTRL_REG_b.ISO7816_CLK_LEVEL =
            ((smci_w_extended_cfg_t *) p_ctrl->p_cfg->p_extend)->clk_high_when_stopped;
        p_ctrl->p_reg->UART3_CTRL_REG_b.ISO7816_CLK_EN = 0;
    }

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Updates the user callback and has option of providing memory for callback structure.
 * Implements smci_api_t::callbackSet
 *
 * @retval  FSP_SUCCESS                  Callback updated successfully.
 * @retval  FSP_ERR_ASSERTION            A required pointer is NULL.
 * @retval  FSP_ERR_INVALID_POINTER      p_context is not in non-secure memory when p_callback is non-secure.
 * @retval  FSP_ERR_NOT_OPEN             The control block has not been opened.
 * @retval  FSP_ERR_NO_CALLBACK_MEMORY   p_callback is non-secure and p_callback_memory is either secure or NULL.
 **********************************************************************************************************************/
fsp_err_t R_SMCI_W_CallbackSet (smci_ctrl_t * const          p_api_ctrl,
                                void (                     * p_callback)(smci_callback_args_t *),
                                void * const                 p_context,
                                smci_callback_args_t * const p_callback_memory)
{
    smci_w_instance_ctrl_t * p_ctrl = (smci_w_instance_ctrl_t *) p_api_ctrl;

#if (SMCI_W_CFG_PARAM_CHECKING_ENABLE)
    FSP_ASSERT(NULL != p_ctrl);
    FSP_ASSERT(NULL != p_callback);
    FSP_ERROR_RETURN(SMCI_W_OPEN == p_ctrl->open, FSP_ERR_NOT_OPEN);
#endif
#if BSP_TZ_SECURE_BUILD

    /* Get security state of p_callback */
    bool callback_is_secure =
        (NULL == cmse_check_address_range((void *) p_callback, sizeof(void *), CMSE_AU_NONSECURE));

    if ((!callback_is_secure) && (NULL != p_context))
    {
        FSP_ERROR_RETURN(NULL != cmse_check_address_range(p_context, 1U, CMSE_AU_NONSECURE), FSP_ERR_INVALID_POINTER);
    }

    /* In secure projects, p_callback_memory must be provided in non-secure space if p_callback is non-secure */
    smci_callback_args_t * const p_callback_memory_checked = cmse_check_pointed_object(p_callback_memory,
                                                                                       CMSE_AU_NONSECURE);
    FSP_ERROR_RETURN(callback_is_secure || (NULL != p_callback_memory_checked), FSP_ERR_NO_CALLBACK_MEMORY);
#endif

    /* Store callback and context */
#if BSP_TZ_SECURE_BUILD
    p_ctrl->p_callback = callback_is_secure ? p_callback :
                         (void (*)(smci_callback_args_t *))cmse_nsfptr_create(p_callback);
#else
    p_ctrl->p_callback = p_callback;
#endif
    p_ctrl->p_context         = p_context;
    p_ctrl->p_callback_memory = p_callback_memory;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Aborts any in progress transfers. Disables interrupts, receiver, and transmitter.
 * Implements @ref smci_api_t::close
 *
 * @param[in]  p_api_ctrl            Pointer to SMCI control block that is requested to close
 *
 * @retval  FSP_SUCCESS              Channel successfully closed.
 * @retval  FSP_ERR_ASSERTION        Pointer to SMCI control block is NULL.
 * @retval  FSP_ERR_NOT_OPEN         The control block has not been opened
 **********************************************************************************************************************/
fsp_err_t R_SMCI_W_Close (smci_ctrl_t * const p_api_ctrl)
{
    smci_w_instance_ctrl_t * p_ctrl = (smci_w_instance_ctrl_t *) p_api_ctrl;
#if (SMCI_W_CFG_PARAM_CHECKING_ENABLE)
    FSP_ASSERT(NULL != p_ctrl);
    FSP_ERROR_RETURN(SMCI_W_OPEN == p_ctrl->open, FSP_ERR_NOT_OPEN);
#endif

    /* Mark the channel not open so other APIs cannot use it. */
    p_ctrl->open = 0U;

    /* Disable receiver, transmitter and line status interrupts.
     * Also disable baud clock.*/
    p_ctrl->p_reg->UART3_IER_DLH_REG = 0;

    r_smci_w_stop_guard_timer(p_ctrl);

    /* Close iso7816 clock and all iso7816 specific interrupt masks. */
    p_ctrl->p_reg->UART3_CTRL_REG = 0;

    /* Reset the controller */
    p_ctrl->p_reg->UART3_SRR_REG_b.UART_UR = 1;
    p_ctrl->p_reg->UART3_SRR_REG_b.UART_UR = 0;

    /* Close peripheral clock */
    CRG_COM->RESET_CLK_COM_REG = CRG_COM_RESET_CLK_COM_REG_UART3_ENABLE_Msk;

    /* Disable generic irqs. */
    R_BSP_IrqDisable(((smci_w_extended_cfg_t *) p_ctrl->p_cfg->p_extend)->gen_irq);

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Calculates baud rate register settings. Evaluates and determines the best possible settings set to the baud rate
 * related registers. And then updates the SCI registers.
 *
 * @param[in]  p_speed_params            structure including speed defining paramets, baud, F, D, and max frequency
 * @param[in]  baud_rate_error_x_1000    &lt;baud_rate_percent_error&gt; x 1000 required for module to function.
 *                                       Absolute max baud_rate_error is 20000 (20%) according to the ISO spec.
 * @param[out] p_baud_setting            Baud setting information stored here if successful
 *
 * @retval     FSP_SUCCESS               Baud rate setting calculation successful
 * @retval     FSP_ERR_ASSERTION         p_speed params or p_baud is a null pointer
 * @retval     FSP_ERR_INVALID_ARGUMENT  Baud rate is '0', freq is '0', or error in
 *                                       calculated baud rate is larger than 20%.
 **********************************************************************************************************************/
fsp_err_t R_SMCI_W_BaudCalculate (smci_speed_params_t const * const p_speed_params,
                                  uint32_t                          baud_rate_error_x_1000,
                                  void * const                      p_baud_setting)
{
    smci_baud_setting_t * p_baud = (smci_baud_setting_t *) p_baud_setting;

#if (SMCI_W_CFG_PARAM_CHECKING_ENABLE)
    FSP_ASSERT(NULL != p_speed_params);

    FSP_ASSERT(NULL != p_baud);
#endif

    fsp_err_t err;

    /* Update the SCI baudrate registers configuration. The TE, RE should be set to 0 prior to this step */
    err = r_smci_w_brr_calculate(p_speed_params, baud_rate_error_x_1000, p_baud);

    return err;
}

/*******************************************************************************************************************//**
 * @} (end addtogroup SMCI_W)
 **********************************************************************************************************************/

/*******************************************************************************************************************//**
 * Sets interrupt priority and initializes vector info for all interrupts.
 *
 * @param[in]  p_ctrl                    Pointer to SMCI control block
 **********************************************************************************************************************/
static void r_smci_w_irqs_cfg (smci_w_instance_ctrl_t * const p_ctrl)
{
    R_BSP_IrqDisable(((smci_w_extended_cfg_t *) p_ctrl->p_cfg->p_extend)->gen_irq);
    R_BSP_IrqStatusClear(((smci_w_extended_cfg_t *) p_ctrl->p_cfg->p_extend)->gen_irq);
    R_BSP_IrqCfg(((smci_w_extended_cfg_t *) p_ctrl->p_cfg->p_extend)->gen_irq,
                 ((smci_w_extended_cfg_t *) p_ctrl->p_cfg->p_extend)->gen_ipl, p_ctrl);
}

/*******************************************************************************************************************//**
 * computes the brr register value required for the given input params
 * @param[in]  p_speed_params              Pointer to structure containing etu definition params
 * @param[in]  baud_rate_error_x_1000      Allowable baud rate error
 * @param[out] p_baud_setting              Pointer to structure containing computed values to achieve baud/error rate
 *
 * @retval  FSP_SUCCESS                  Register settings updated in provided p_baud_setting
 * @retval  FSP_ERR_INVALID_ARGUMENT     Cant achieve output etu/freq with given params
 **********************************************************************************************************************/

static fsp_err_t r_smci_w_brr_calculate (smci_speed_params_t const * const p_speed_params,
                                         uint32_t                          baud_rate_error_x_1000,
                                         smci_baud_setting_t * const       p_baud_setting)
{
    FSP_PARAMETER_NOT_USED(baud_rate_error_x_1000);
    FSP_PARAMETER_NOT_USED(p_speed_params);
    uint8_t  div;
    uint32_t div_int, div_rem, div_fraq;

    div = (uint8_t) r_smci_w_iso7816_calc_clk_div(p_baud_setting->f_max);

    /* 1etu = F/D * 1/f = F/D ticks */
    if (p_baud_setting->di < 0)
    {
        /* div_int = ((1UL/16UL * SYSCLK) * f * (-d)) / freq */
        div_int  = p_baud_setting->fi * ((uint32_t) -(p_baud_setting->di) * 2UL * (div + 1UL)) / 16UL;
        div_rem  = p_baud_setting->fi * ((uint32_t) -(p_baud_setting->di) * 2UL * (div + 1UL)) - div_int * 16UL;
        div_fraq = 16UL * div_rem / 16UL;
    }
    else if (p_baud_setting->di > 0)
    {
        /* div_int = ((1UL/16UL * SYSCLK) * f) / (d * freq) */
        div_int  = (p_baud_setting->fi * 2UL * (div + 1UL)) / ((uint32_t) (p_baud_setting->di) * 16UL);
        div_rem  = (p_baud_setting->fi * 2UL * (div + 1UL)) - div_int * ((uint32_t) (p_baud_setting->di) * 16UL);
        div_fraq = 16UL * div_rem / ((uint32_t) (p_baud_setting->di) * 16UL);
    }
    else
    {
        return FSP_SUCCESS;
    }

    p_baud_setting->smci_clk_sel_div = SMCI_W_DIVN;
    p_baud_setting->dlf              = (div_fraq & SMCI_W_HALF_BYTE_MASK);
    p_baud_setting->ier_dlh          = (div_int >> 8) & SMCI_W_BYTE_MASK; /* Div high byte */
    p_baud_setting->thr_dll          = div_int & SMCI_W_BYTE_MASK;        /* Div low byte */

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Changes baud rate based on predetermined register settings.
 *
 * @param[in]  p_smci_w_reg    Base pointer for SMCI_W registers
 * @param[in]  p_baud_setting  Pointer to other divisor related settings
 *
 * @note       The transmitter and receiver (TE and RE bits in SCR) must be disabled prior to calling this function.
 **********************************************************************************************************************/
static void r_smci_w_baud_set (UART3_Type * p_smci_w_reg, smci_baud_setting_t const * const p_baud_setting)
{
    uint32_t clk_sel = (uint32_t) p_baud_setting->smci_clk_sel_div << CRG_COM_SET_CLK_COM_REG_UART3_CLK_SEL_Pos;
    CRG_COM->SET_CLK_COM_REG = CRG_COM_SET_CLK_COM_REG_UART3_CLK_SEL_Msk & clk_sel;

    /* First set iso7816 clock freq. */
    p_smci_w_reg->UART3_CTRL_REG_b.ISO7816_CLK_DIV =
        (uint8_t) (SMCI_W_FIVE_BIT_MASK & r_smci_w_iso7816_calc_clk_div(p_baud_setting->f_max));

    /* Set Divisor Latch Access Bit in LCR register to access DLL & DLH registers */
    p_smci_w_reg->UART3_LCR_REG_b.UART_DLAB = 1;

    /* Set fraction byte (only 4 bit needed) of baud rate */
    p_smci_w_reg->UART3_DLF_REG_b.UART_DLF = (uint8_t) (SMCI_W_HALF_BYTE_MASK & p_baud_setting->dlf); // [3..0]

    /* Set low byte of baud rate */
    p_smci_w_reg->UART3_RBR_THR_DLL_REG_b.RBR_THR_DLL = p_baud_setting->thr_dll;                      // [7..0]

    /* Set high byte of baud rate */
    p_smci_w_reg->UART3_IER_DLH_REG = p_baud_setting->ier_dlh;                                        // [7..0]

    /* Reset Divisor Latch Access Bit in LCR register */
    p_smci_w_reg->UART3_LCR_REG_b.UART_DLAB = 0;
}

/*******************************************************************************************************************//**
 * Configures FIFO related registers.
 *
 * @param[in] p_ctrl  Pointer to SMCI_W instance control
 **********************************************************************************************************************/
static void r_smci_w_fifo_cfg (smci_w_instance_ctrl_t * const p_ctrl)
{
    if (0U != p_ctrl->fifo_depth)
    {
        /* Enable the fifo and set the tx and rx reset bits */
        p_ctrl->p_reg->UART3_SFE_REG_b.UART_SHADOW_FIFO_ENABLE = 1;

        /* If no extended cfg is provided POR, keep POR values */
        if (NULL != p_ctrl->p_cfg->p_extend)
        {
            uint8_t rx_fifo_trigger = ((smci_w_extended_cfg_t *) p_ctrl->p_cfg->p_extend)->rx_fifo_trigger;

            /* set rx fifo trigger level */
            p_ctrl->p_reg->UART3_SRT_REG_b.UART_SHADOW_RCVR_TRIGGER = rx_fifo_trigger &
                                                                      UART_UART_SRT_REG_UART_SHADOW_RCVR_TRIGGER_Msk;
            switch (rx_fifo_trigger)
            {
                case SMCI_W_RX_FIFO_1BYTE_TRIGGER:
                {
                    p_ctrl->p_reg->UART3_THLD_REG_b.FCR_RX_THLD = 1;
                    break;
                }

                case SMCI_W_RX_FIFO_QUARTERLY_FULL_TRIGGER:
                {
                    p_ctrl->p_reg->UART3_THLD_REG_b.FCR_RX_THLD = 4;
                    break;
                }

                case SMCI_W_RX_FIFO_HALF_FULL_TRIGGER:
                {
                    p_ctrl->p_reg->UART3_THLD_REG_b.FCR_RX_THLD = 8;
                    break;
                }

                case SMCI_W_RX_FIFO_2LESS_THAN_FULL_TRIGGER:
                {
                    p_ctrl->p_reg->UART3_THLD_REG_b.FCR_RX_THLD = 14;
                    break;
                }

                default:
                {
                    /* No more trigger cases for Rx_fifo. */
                    break;
                }
            }

            /* set tx fifo trigger level */
            uint8_t tx_fifo_trigger = ((smci_w_extended_cfg_t *) p_ctrl->p_cfg->p_extend)->tx_fifo_trigger;
            p_ctrl->p_reg->UART3_STET_REG_b.UART_SHADOW_TX_EMPTY_TRIGGER = tx_fifo_trigger &
                                                                           UART_UART_STET_REG_UART_SHADOW_TX_EMPTY_TRIGGER_Msk;
            switch (tx_fifo_trigger)
            {
                case SMCI_W_TX_FIFO_EMPTY_TRIGGER:
                {
                    p_ctrl->p_reg->UART3_THLD_REG_b.FCR_TX_THLD = 0;
                    break;
                }

                case SMCI_W_TX_FIFO_2CHAR_TRIGGER:
                {
                    p_ctrl->p_reg->UART3_THLD_REG_b.FCR_TX_THLD = 2;
                    break;
                }

                case SMCI_W_TX_FIFO_QUARTERLY_FULL_TRIGGER:
                {
                    p_ctrl->p_reg->UART3_THLD_REG_b.FCR_TX_THLD = 4;
                    break;
                }

                case SMCI_W_TX_FIFO_HALF_FULL_TRIGGER:
                {
                    p_ctrl->p_reg->UART3_THLD_REG_b.FCR_TX_THLD = 8;
                    break;
                }

                default:
                {
                    /* No more trigger cases for Tx_fifo. */
                    break;
                }
            }
        }
    }
    else
    {
        p_ctrl->p_reg->UART3_SFE_REG_b.UART_SHADOW_FIFO_ENABLE = 0;
    }
}

/*******************************************************************************************************************//**
 * Configures SCI related registers for Smart Card mode.
 *
 * @param[in]     p_ctrl  Pointer to SMCI control structure
 * @param[in]     p_transfer_mode_params   Pointer to SMCI specific comm parameters
 **********************************************************************************************************************/
static void r_smci_w_config_set (smci_w_instance_ctrl_t * const p_ctrl, smci_transfer_mode_t * p_transfer_mode_params)
{
    /* Wait until UART is not busy */
    while (p_ctrl->p_reg->UART3_USR_REG_b.UART_BUSY)
    {
        ;
    }

    uint32_t lcr_reg_val = p_ctrl->p_reg->UART3_LCR_REG;

    /* Set Data Bits*/
    FSP_REG_VAR_FIELD_SET(UART3, UART3_LCR_REG, UART_DLS, lcr_reg_val, UART_DATA_BITS_8);

    /* Set Stop Bits */
    FSP_REG_VAR_FIELD_SET(UART3, UART3_LCR_REG, UART_STOP, lcr_reg_val, 1); /* Stop bits 2-bit */

    /* Set Parity */
    if (SMCI_CONVENTION_TYPE_DIRECT == p_transfer_mode_params->convention)
    {
        FSP_REG_VAR_FIELD_SET(UART3, UART3_LCR_REG, UART_PEN, lcr_reg_val, 1);
        FSP_REG_VAR_FIELD_SET(UART3, UART3_LCR_REG, UART_EPS, lcr_reg_val, 1);
    }
    else if (SMCI_CONVENTION_TYPE_INVERSE == p_transfer_mode_params->convention)
    {
        FSP_REG_VAR_FIELD_SET(UART3, UART3_LCR_REG, UART_PEN, lcr_reg_val, 1);
        FSP_REG_VAR_FIELD_SET(UART3, UART3_LCR_REG, UART_EPS, lcr_reg_val, 0);
    }
    else                               /* unknown convention mode */
    {
        FSP_REG_VAR_FIELD_SET(UART3, UART3_LCR_REG, UART_PEN, lcr_reg_val, 0);
        FSP_REG_VAR_FIELD_SET(UART3, UART3_LCR_REG, UART_EPS, lcr_reg_val, 0);
    }

    p_ctrl->p_reg->UART3_LCR_REG = lcr_reg_val;

    uint32_t config_reg = UART3->UART3_CONFIG_REG;

    if ((SMCI_CONVENTION_TYPE_DIRECT == p_transfer_mode_params->convention) ||
        (SMCI_CONVENTION_TYPE_INVERSE == p_transfer_mode_params->convention))
    {
        FSP_REG_VAR_FIELD_SET(UART3, UART3_CONFIG_REG, ISO7816_ERR_SIG_EN, config_reg, 1);
    }
    else                               /* unknown convention */
    {
        FSP_REG_VAR_FIELD_SET(UART3, UART3_CONFIG_REG, ISO7816_ERR_SIG_EN, config_reg, 0);
    }

    if (SMCI_CONVENTION_TYPE_INVERSE == p_transfer_mode_params->convention)
    {
        FSP_REG_VAR_FIELD_SET(UART3, UART3_CONFIG_REG, ISO7816_CONVENTION, config_reg, 1);
    }
    else
    {
        FSP_REG_VAR_FIELD_SET(UART3, UART3_CONFIG_REG, ISO7816_CONVENTION, config_reg, 0);
    }

    UART3->UART3_CONFIG_REG = config_reg;
}

/*******************************************************************************************************************//**
 * Calls user callback.
 *
 * @param[in]     p_ctrl     Pointer to SMCI instance control block
 * @param[in]     data       See smci_callback_args_t in r_smci_api.h
 * @param[in]     event      Event code
 **********************************************************************************************************************/
static void r_smci_w_call_callback (smci_w_instance_ctrl_t * p_ctrl, uint8_t data, smci_event_t event)
{
    if (NULL == p_ctrl->p_callback)
    {
        return;
    }

    smci_callback_args_t args;

    /* Store callback arguments in memory provided by user if available.  This allows callback arguments to be
     * stored in non-secure memory so they can be accessed by a non-secure callback function. */
    smci_callback_args_t * p_args = p_ctrl->p_callback_memory;
    if (NULL == p_args)
    {
        /* Store on stack */
        p_args = &args;
    }
    else
    {
        /* Save current arguments on the stack in case this is a nested interrupt. */
        args = *p_args;
    }

    p_args->channel   = p_ctrl->p_cfg->channel;
    p_args->data      = data;
    p_args->event     = event;
    p_args->p_context = p_ctrl->p_context;
#if BSP_TZ_SECURE_BUILD

    /* p_callback can point to a secure function or a non-secure function. */
    if (!cmse_is_nsfptr(p_ctrl->p_callback))
    {
        /* If p_callback is secure, then the project does not need to change security state. */
        p_ctrl->p_callback(p_args);
    }
    else
    {
        /* If p_callback is Non-secure, then the project must change to Non-secure state in order to call the callback. */
        smci_w_prv_ns_callback p_callback = (smci_w_prv_ns_callback) (p_ctrl->p_callback);
        p_callback(p_args);
    }

#else

    /* If the project is not Trustzone Secure, then it will never need to change security state in order to call the callback. */
    p_ctrl->p_callback(p_args);
#endif
    if (NULL != p_ctrl->p_callback_memory)
    {
        /* Restore callback memory in case this is a nested interrupt. */
        *p_ctrl->p_callback_memory = args;
    }
}

/*******************************************************************************************************************//**
 * TXI interrupt processing for SMCI_W.Triggered through smci_w_gen_isr(), TXI interrupt fires when the
 * data in the data register has been transferred to the data shift register, and the next data can be
 * written.  This interrupt writes the next data. After the last data byte is written, this interrupt disables the
 * generic TXI interrupt and calls callback with SMCI_EVENT_TX_COMPLETE.
 * @param[in] p_ctrl Pointer to the control block for the channel
 **********************************************************************************************************************/
static void r_smci_w_txi_handler (smci_w_instance_ctrl_t * const p_ctrl)
{
    if (0U != p_ctrl->tx_src_bytes)
    {
        if (0U != p_ctrl->fifo_depth)
        {
            while ((1 == p_ctrl->p_reg->UART3_USR_REG_b.UART_TFNF) && (0U != p_ctrl->tx_src_bytes))
            {
                /* Write data to data register */
                p_ctrl->p_reg->UART3_RBR_THR_DLL_REG = *(p_ctrl->p_tx_src);

                /* Update pointer to the next data and number of remaining bytes
                 * in the control block. */
                p_ctrl->tx_src_bytes -= 1;
                p_ctrl->p_tx_src     += 1;
            }
        }
        else
        {
            while ((1 == p_ctrl->p_reg->UART3_LSR_REG_b.UART_THRE) && (0U != p_ctrl->tx_src_bytes))
            {
                p_ctrl->p_reg->UART3_RBR_THR_DLL_REG = *(p_ctrl->p_tx_src);

                /* Update pointer to the next data and number of remaining bytes in
                 * the control block. */
                p_ctrl->tx_src_bytes -= 1;
                p_ctrl->p_tx_src     += 1;
            }
        }
    }

    if (0U == p_ctrl->tx_src_bytes)
    {
        /* After all data has been transmitted, disable Tx-generic. */
        uint32_t ier_reg_val = p_ctrl->p_reg->UART3_IER_DLH_REG;
        FSP_REG_VAR_FIELD_SET(UART3, UART3_IER_DLH_REG, ETBEI_DLH1, ier_reg_val, 0);
        FSP_REG_VAR_FIELD_SET(UART3, UART3_IER_DLH_REG, PTIME_DLH7, ier_reg_val, 0);
        p_ctrl->p_reg->UART3_IER_DLH_REG = ier_reg_val;

        p_ctrl->p_tx_src   = NULL;
        p_ctrl->smci_state = SMCI_STATE_TX_RX_IDLE;

        /* If a callback was provided, call it with the argument */
        if (NULL != p_ctrl->p_callback)
        {
            r_smci_w_call_callback(p_ctrl, 0U, SMCI_EVENT_TX_COMPLETE);
        }
    }
}

/*******************************************************************************************************************//**
 * RXI interrupt processing for SMCI_W.
 * @details Triggered through smci_w_gen_isr(), RXI interrupt fires when data arrives to the data register.
 *          This function calls callback function when it meets conditions below.
 *          - SMCI_EVENT_RX_COMPLETE: The number of data which has been read reaches to the number specified in
 *            R_SMCI_W_Read() if a transfer instance is used for reception.
 *          - SMCI_EVENT_RX_CHAR: Data is received asynchronously (read has not been called)
 *
 * @param[in] p_ctrl Pointer to the control block for the channel.
 **********************************************************************************************************************/
static void r_smci_w_rxi_handler (smci_w_instance_ctrl_t * const p_ctrl)
{
    uint8_t data = 0;

    /* Out-of-band reception */
    if (0U == p_ctrl->rx_dest_bytes)
    {
        if (1 == p_ctrl->p_reg->UART3_LSR_REG_b.UART_DR)
        {
            data = (uint8_t) p_ctrl->p_reg->UART3_RBR_THR_DLL_REG;
        }

        /* If a callback was provided, call it with the argument */
        if (NULL != p_ctrl->p_callback)
        {
            r_smci_w_call_callback(p_ctrl, data, SMCI_EVENT_RX_CHAR);
        }
    }
    else
    {
        while ((1 == (p_ctrl->p_reg->UART3_LSR_REG_b.UART_DR)) && (0 != p_ctrl->rx_dest_bytes))
        {
            data = (uint8_t) p_ctrl->p_reg->UART3_RBR_THR_DLL_REG;
            memcpy((uint8_t *) p_ctrl->p_rx_dest, &data, 1);
            p_ctrl->p_rx_dest     += 1;
            p_ctrl->rx_dest_bytes -= 1;
            p_ctrl->smci_state     = SMCI_STATE_RX_PROGRESSING;
        }

        if (0 == p_ctrl->rx_dest_bytes)
        {
            p_ctrl->p_rx_dest  = NULL;
            p_ctrl->smci_state = SMCI_STATE_TX_RX_IDLE;

            /* If a callback was provided, call it with the argument */
            if (NULL != p_ctrl->p_callback)
            {
                r_smci_w_call_callback(p_ctrl, 0U, SMCI_EVENT_RX_COMPLETE);
            }
        }
    }
}

/*******************************************************************************************************************//**
 * Error handler routine:Detects Error event from Uart Line status Register, reads data from UART_RBR
 *        and calls callback.
 *
 * @param[in] p_ctrl Pointer to the control block for the channel
 **********************************************************************************************************************/
static void r_smci_w_error_handler (smci_w_instance_ctrl_t * const p_ctrl)
{
    uint8_t      data  = 0U;
    smci_event_t event = (smci_event_t) 0;

    /* Read Line Status Register once because errors are cleared after reading it. */
    uint32_t lsr = p_ctrl->p_reg->UART3_LSR_REG;

    /* Read data. */
    if (1 == p_ctrl->p_reg->UART3_LSR_REG_b.UART_DR)
    {
        data = (uint8_t) p_ctrl->p_reg->UART3_RBR_THR_DLL_REG;
    }

    /* Determine cause of error. */
    if (lsr & UART_UART_LSR_REG_UART_OE_Msk)
    {
        event |= SMCI_EVENT_ERR_OVERRUN;
    }

    if (lsr & UART_UART_LSR_REG_UART_PE_Msk)
    {
        event |= SMCI_EVENT_ERR_PARITY;
    }

    if (lsr & UART_UART_LSR_REG_UART_RFE_Msk)
    {
        event |= SMCI_EVENT_ERR_PARITY;
    }

    /* If a callback was provided, call it with the argument */
    if (NULL != p_ctrl->p_callback)
    {
        /* Call callback. */
        r_smci_w_call_callback(p_ctrl, data, event);
    }
}

/*******************************************************************************************************************//**
 * Dedicated iso7816 Timer expire handler routine:Fired on timeout,calls callback with FSP_ERR_TIMEOUT.
 *
 * @param[in] p_ctrl Pointer to the control block for the channel
 **********************************************************************************************************************/
static void r_smci_w_timer_exprire_handler (smci_w_instance_ctrl_t * const p_ctrl)
{
    /* Check if timer expired and call callback with FSP_ERR_TIMEOUT */
    uint32_t uart3_irq_stat_reg = p_ctrl->p_reg->UART3_IRQ_STATUS_REG;
    if (uart3_irq_stat_reg & UART3_UART3_IRQ_STATUS_REG_ISO7816_TIM_EXPIRED_IRQ_Msk)
    {
        /* Timer has to be disabled to clear the IRQ */
        r_smci_w_stop_guard_timer(p_ctrl);

        /* Disable timer-expire IRQ. */
        p_ctrl->p_reg->UART3_CTRL_REG_b.ISO7816_TIM_EXPIRED_IRQMASK = 0;

        /* Call callback. */
        if (NULL != p_ctrl->p_callback)
        {
            r_smci_w_call_callback(p_ctrl, 0U, (smci_event_t) FSP_ERR_TIMEOUT);
        }
    }
}

/*******************************************************************************************************************//**
 * Generic interrupt processing for SMCI_W.
 * @details When a generic interrupt fires, the Interrupt identification register (IIR) is read to define the interrupt
 *          source to call respective handler.
 **********************************************************************************************************************/
void smci_w_gen_isr (void)
{
    /* Save context if RTOS is used */
    FSP_CONTEXT_SAVE;

    IRQn_Type irq = R_FSP_CurrentIrqGet();

    /* Recover ISR context saved in open. */
    smci_w_instance_ctrl_t * p_ctrl = (smci_w_instance_ctrl_t *) R_FSP_IsrContextGet(irq);

    /* Clear pending IRQ to make sure it doesn't fire again after exiting */
    R_BSP_IrqStatusClear(irq);

    smci_w_interrupt_source_t source;
    bool isr_done = false;
    while (!isr_done)
    {
        /* Read Interrupt Identification Register to define interrupt source */
        source = (smci_w_interrupt_source_t) (p_ctrl->p_reg->UART3_IIR_FCR_REG & SMCI_W_HALF_BYTE_MASK);

        switch (source)
        {
            case SMCI_W_INT_TIMEOUT:
            {
                break;
            }

            case SMCI_W_INT_MODEM_STAT:
            {
                break;
            }

            case SMCI_W_INT_NO_INT_PEND:
            {
                /* Exit the ISR since no interrupt is pending */
                isr_done = true;
                break;
            }

            case SMCI_W_INT_THR_EMPTY:
            {
                r_smci_w_txi_handler(p_ctrl);
                break;
            }

            case SMCI_W_INT_RECEIVED_AVAILABLE:
            {
                r_smci_w_rxi_handler(p_ctrl);
                break;
            }

            case SMCI_W_INT_RECEIVE_LINE_STAT:
            case SMCI_W_INT_BUSY_DETECTED:
            {
                r_smci_w_error_handler(p_ctrl);
                break;
            }

            default:
            {
                /* All the interrupt sources were handled above. */
                break;
            }
        }

        if (!isr_done)
        {
            uint32_t uart3_ctrl_reg = p_ctrl->p_reg->UART3_CTRL_REG; /* Check if timer expired irq is active. */
            if ((true == ((smci_w_extended_cfg_t *) p_ctrl->p_cfg->p_extend)->use_guard_timer) &&
                (uart3_ctrl_reg & UART3_UART3_CTRL_REG_ISO7816_TIM_EXPIRED_IRQMASK_Msk))
            {
                /* Check if guard timer expired and call callback with FSP_ERR_TIMEOUT */
                r_smci_w_timer_exprire_handler(p_ctrl);

                /* Exit the ISR since timer expire IRQ is already serviced. */
                isr_done = true;
            }
        }
    }

    /* Restore context if RTOS is used */
    FSP_CONTEXT_RESTORE;
}

/*******************************************************************************************************************//**
 * Starts iso7816 dedicated guard timer.
 *
 * @param[in]     p_ctrl  Pointer to SMCI_W control structure.
 * @param[in]     cycles  Timer cycles before timeout.
 **********************************************************************************************************************/
static void r_smci_w_start_guard_timer (smci_w_instance_ctrl_t * p_ctrl, uint32_t cycles)
{
    uint16_t timer_value = (uint16_t) SMCI_W_MIN(cycles, UINT16_MAX);

    uint32_t iso7816_tim_reg = p_ctrl->p_reg->UART3_TIMER_REG;
    FSP_REG_VAR_FIELD_SET(UART3, UART3_TIMER_REG, ISO7816_TIM_EN, iso7816_tim_reg, 0);
    UART3->UART3_TIMER_REG = iso7816_tim_reg;

    while (p_ctrl->p_reg->UART3_IRQ_STATUS_REG_b.ISO7816_TIM_EXPIRED_IRQ)
    {
        ;
    }

    FSP_REG_VAR_FIELD_SET(UART3, UART3_TIMER_REG, ISO7816_TIM_MAX, iso7816_tim_reg, timer_value);
    FSP_REG_VAR_FIELD_SET(UART3, UART3_TIMER_REG, ISO7816_TIM_MODE, iso7816_tim_reg, 0UL);
    FSP_REG_VAR_FIELD_SET(UART3, UART3_TIMER_REG, ISO7816_TIM_EN, iso7816_tim_reg, 1UL);

    p_ctrl->p_reg->UART3_TIMER_REG = iso7816_tim_reg;
}

/*******************************************************************************************************************//**
 * Stops iso7816 dedicated guard timer.
 *
 * @param[in]     p_ctrl  Pointer to SMCI_W control structure.
 **********************************************************************************************************************/
static void r_smci_w_stop_guard_timer (smci_w_instance_ctrl_t * p_ctrl)
{
    p_ctrl->p_reg->UART3_TIMER_REG_b.ISO7816_TIM_EN = 0;

    while (p_ctrl->p_reg->UART3_IRQ_STATUS_REG_b.ISO7816_TIM_EXPIRED_IRQ)
    {
        ;
    }
}

/*******************************************************************************************************************//**
 * Calculate the iso7816 clock divider
 *
 * @param[in]     fmax  Fmax parameter needed for calculation of clock divider.
 **********************************************************************************************************************/
static uint8_t r_smci_w_iso7816_calc_clk_div (uint16_t fmax)
{
    return (uint8_t) (SMCI_W_CEILING_FUNC(SMCI_W_DIVN_FREQ / (1000UL * 2UL), fmax) - 1UL);
}
