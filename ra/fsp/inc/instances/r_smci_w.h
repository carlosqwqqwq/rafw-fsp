/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#ifndef R_SMCI_W_H
#define R_SMCI_W_H

/*******************************************************************************************************************//**
 * @addtogroup SMCI_W
 * @{
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/
#include "r_smci_api.h"
#include "r_smci_w_cfg.h"

/* Common macro for FSP header files. There is also a corresponding FSP_FOOTER macro at the end of this file. */
FSP_HEADER

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/

/**********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/

/** SMCI instance control block. */
typedef struct st_smci_w_instance_ctrl
{
    /* Used to determine if the channel is configured. */
    uint32_t open;

    /* Source buffer pointer used to fill hardware TDR from transmit ISR. */
    uint8_t const * p_tx_src;

    /* Size of source buffer pointer used to fill hardware FIFO from transmit ISR. */
    uint32_t tx_src_bytes;

    /* Destination buffer pointer used for receiving data. */
    uint8_t * p_rx_dest;

    /* Size of destination buffer pointer used for receiving data. */
    uint32_t rx_dest_bytes;

    /* Number of bytes received */
    uint32_t rx_bytes_received;

    /* FIFO depth of the UART channel. */
    uint8_t fifo_depth;

    /* Pointer to the configuration block. */
    smci_cfg_t const * p_cfg;

    /* State of this instance of the SMCI */
    smci_state_t smci_state;

    /* Base register for this channel */
    UART3_Type * p_reg;

    void (* p_callback)(smci_callback_args_t *); // Pointer to callback that is called when a smci_event_t occurs.
    smci_callback_args_t * p_callback_memory;    // Pointer to non-secure memory that can be used to pass arguments to a callback in non-secure memory.

    /* Pointer to context to be passed into callback function */
    void * p_context;
} smci_w_instance_ctrl_t;

typedef enum e_smci_w_clk_sel_div
{
    SMCI_W_DIVN = 0,                   ///< Use DIVN as clock source
    SMCI_W_DIV1 = 1,                   ///< Use DIV1 as clock source
} smci_w_clk_sel_div_t;

/** Register settings to achieve a desired baud rate in Smart Card mode */
typedef struct st_smci_baud_setting_t
{
    smci_w_clk_sel_div_t smci_clk_sel_div; ///< Divider setting
    uint8_t              ier_dlh;          ///< High byte of baud rate
    uint8_t              thr_dll;          ///< Low byte of baud rate
    uint8_t              dlf;              ///< Fraction byte of baud rate
    uint16_t             f_max;            ///< Selected Fmax for FI and DI combinations.
    uint16_t             fi;               ///< Selected FI parameter.
    int8_t               di;               ///< Selected DI parameter.
} smci_baud_setting_t;

/** Receive FIFO trigger configuration. */
typedef enum e_smci_w_rx_fifo_data_avl_trigger
{
    SMCI_W_RX_FIFO_1BYTE_TRIGGER           = 0x0, ///< 1 byte FIFO level for rx interrupt
    SMCI_W_RX_FIFO_QUARTERLY_FULL_TRIGGER  = 0x1, ///< 1/4 FULL FIFO level for rx interrupt
    SMCI_W_RX_FIFO_HALF_FULL_TRIGGER       = 0x2, ///< 1/2 FULL FIFO level for rx interrupt
    SMCI_W_RX_FIFO_2LESS_THAN_FULL_TRIGGER = 0x3, ///< 2 bytes less than FULL FIFO level for rx interrupt
} smci_w_rx_fifo_trigger_t;

/** Transmit FIFO trigger configuration. */
typedef enum e_smci_w_tx_fifo_empty_trigger
{
    SMCI_W_TX_FIFO_EMPTY_TRIGGER          = 0x0, ///< 0 bytes FIFO level for tx interrupt
    SMCI_W_TX_FIFO_2CHAR_TRIGGER          = 0x1, ///< 2 bytes FIFO level for tx interrupt
    SMCI_W_TX_FIFO_QUARTERLY_FULL_TRIGGER = 0x2, ///< 1/4 FULL FIFO level for tx interrupt
    SMCI_W_TX_FIFO_HALF_FULL_TRIGGER      = 0x3, ///< 1/2 FULL FIFO level for tx interrupt
} smci_w_tx_fifo_trigger_t;

/** SMCI on SCI device Configuration */
typedef struct st_smci_w_extended_cfg
{
    smci_baud_setting_t    * p_smci_baud_setting; ///< Register settings for a desired baud rate.
    smci_w_rx_fifo_trigger_t rx_fifo_trigger;     ///< Receive FIFO data available trigger level, unused if channel has no FIFO or if DTC is used.
    smci_w_tx_fifo_trigger_t tx_fifo_trigger;     ///< Transmit FIFO empty trigger level, unused if channel has no FIFO or if DTC is used.
    uint8_t   gen_ipl;                            ///< Generic interrupt priority.
    IRQn_Type gen_irq;                            ///< Generic interrupt IRQ number.
    bool      use_fifo;                           ///< FIFO usage option.
    bool      clk_high_when_stopped;              ///< Clock level setting when stopped.
    bool      use_guard_timer;                    ///< Enable/disable guard timer.
    uint32_t  guard_timer_cycles;                 ///< Guard timer cycles.
} smci_w_extended_cfg_t;

/** Interrupt sources for generic isr. */
typedef enum e_smci_w_interrupt_source
{
    SMCI_W_INT_MODEM_STAT         = 0,  /**< Modem status */
    SMCI_W_INT_NO_INT_PEND        = 1,  /**< No interrupt pending */
    SMCI_W_INT_THR_EMPTY          = 2,  /**< Transmit holding register empty */
    SMCI_W_INT_RECEIVED_AVAILABLE = 4,  /**< Received data available */
    SMCI_W_INT_RECEIVE_LINE_STAT  = 6,  /**< Receiver line status */
    SMCI_W_INT_BUSY_DETECTED      = 7,  /**< Busy detect indication */
    SMCI_W_INT_TIMEOUT            = 12, /**< Character timeout indication */
} smci_w_interrupt_source_t;

/**********************************************************************************************************************
 * Exported global variables
 **********************************************************************************************************************/

/** @cond INC_HEADER_DEFS_SEC */
/** Filled in Interface API structure for this Instance. */
extern const smci_api_t g_smci_on_smci_w;

/** @endcond */
fsp_err_t R_SMCI_W_Open(smci_ctrl_t * const p_api_ctrl, smci_cfg_t const * const p_cfg);
fsp_err_t R_SMCI_W_Write(smci_ctrl_t * const p_api_ctrl, uint8_t const * const p_src, uint32_t const bytes);
fsp_err_t R_SMCI_W_Read(smci_ctrl_t * const p_api_ctrl, uint8_t * const p_dest, uint32_t const bytes);
fsp_err_t R_SMCI_W_TransferModeSet(smci_ctrl_t * const                p_api_ctrl,
                                   smci_transfer_mode_t const * const p_transfer_mode_params);
fsp_err_t R_SMCI_W_BaudCalculate(smci_speed_params_t const * const p_speed_params,
                                 uint32_t                          baud_rate_error_x_1000,
                                 void * const                      p_baud_setting);

fsp_err_t R_SMCI_W_BaudSet(smci_ctrl_t * const p_api_ctrl, void const * const p_baud_setting);
fsp_err_t R_SMCI_W_StatusGet(smci_ctrl_t * const p_api_ctrl, smci_status_t * const p_status);
fsp_err_t R_SMCI_W_ClockControl(smci_ctrl_t * const p_api_ctrl, bool clock_enable);
fsp_err_t R_SMCI_W_CallbackSet(smci_ctrl_t * const          p_api_ctrl,
                               void (                     * p_callback)(smci_callback_args_t *),
                               void * const                 p_context,
                               smci_callback_args_t * const p_callback_memory);
fsp_err_t R_SMCI_W_Close(smci_ctrl_t * const p_api_ctrl);

/*******************************************************************************************************************//**
 * @} (end addtogroup SMCI_W)
 **********************************************************************************************************************/

/* Common macro for FSP header files. There is also a corresponding FSP_HEADER macro at the top of this file. */
FSP_FOOTER

#endif                                 /* R_SMCI_W_H */
