/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/*******************************************************************************************************************//**
 * @defgroup KBSCN_API Keyboard Scanner Interface
 * @ingroup RENESAS_INPUT_INTERFACES
 * @brief Interface for key matrix functions.
 *
 * @section KBSCN_API_SUMMARY Summary
 * The KBSCN_API interface provides standard Keyboard Scanner functionality including event generation.
 *
 * @{
 **********************************************************************************************************************/

#ifndef R_KBSCN_API_H
#define R_KBSCN_API_H

/**********************************************************************************************************************
 * Includes
 *********************************************************************************************************************/

/* Includes board and MCU related header files. */
#include "bsp_api.h"

/* Common macro for FSP header files. There is also a corresponding FSP_FOOTER macro at the end of this file. */
FSP_HEADER

/**********************************************************************************************************************
 * Macro definitions
 *********************************************************************************************************************/

/**********************************************************************************************************************
 * Typedef definitions
 *********************************************************************************************************************/

/** Keyboard Scanner control block.  Allocate an instance specific control block to pass into the keyboard scanner API calls.
 */
typedef void kbscn_ctrl_t;

/** FIFO Message struct */
typedef struct st_kbscn_fifo_message
{
    uint16_t last_entry : 1;
    uint16_t key_state  : 1;
    uint16_t column     : 5;
    uint16_t row        : 4;
} kbscn_fifo_message_t;

#ifndef BSP_OVERRIDE_KBSCN_EVT_T

/** KBSCN Events */
typedef enum e_kbscn_event
{
    KBSCN_EVENT_FIFO_MSG       = 1 << 0, ///< New message in FIFO
    KBSCN_EVENT_FIFO_OVF       = 1 << 1, ///< FIFO overflow
    KBSCN_EVENT_FIFO_UNF       = 1 << 2, ///< FIFO underflow (empty)
    KBSCN_EVENT_KEY_INACTIVITY = 1 << 3, ///< FIFO inactivity timeout
} kbscn_event_t;
#endif

/** Callback function parameter data */
typedef struct st_kbscn_callback_args
{
    void const           * p_context;     ///< Holder for user data. Set in @ref kbscn_api_t::open function in @ref kbscn_cfg_t.
    kbscn_event_t          event;         ///< Event code
    uint8_t                msg_num;       ///< Number of messages read from FIFO
    kbscn_fifo_message_t * p_fifo_buffer; ///< Pointer to buffer that contains the capture messages in FIFO
} kbscn_callback_args_t;

/** KBSCN configuration block */
typedef struct st_kbscn_cfg
{
    uint8_t   rows_num;                                  ///< Number of Key Matrix Row pins
    uint8_t   cols_num;                                  ///< Number of Key Matrix Column pins
    uint8_t * rows;                                      ///< Set of row gpios
    uint8_t * cols;                                      ///< Set of column gpios

    uint16_t               row_scan_active_time;         ///< Active scan time for each row
    uint16_t               sleep_row_scan_active_time;   ///< Active scan time for each row during sleep mode
    uint8_t                debounce_press_time;          ///< Press debounce time
    uint8_t                debounce_release_time;        ///< Release debounce time
    uint8_t                debounce_type;                ///< Type of debouncing
    uint8_t                inactive_timeout;             ///< Inactive keyboard timeout in scan cycles. Set to 0 to disable.
    kbscn_fifo_message_t * p_fifo_buffer;                ///< Application-provided buffer for FIFO messages
    uint8_t                fifo_buffer_length;           ///< Number of messages that fit on the buffer provided by the application for FIFO messages.

    IRQn_Type kbscn_irq;                                 ///< Keyboard Scanner IRQ number
    uint8_t   kbscn_irq_prio;                            ///< Keyboard Scanner interrupt priority

    /** Parameters to control software behavior */
    void (* p_callback)(kbscn_callback_args_t * p_args); ///< Pointer to callback function
    void const * p_context;                              ///< Pointer to the user-provided context
    void const * p_extend;                               ///< KBSCN hardware dependent configuration
} kbscn_cfg_t;

/** KBSCN functions implemented at the HAL layer will follow this API. */
typedef struct st_kbscn_api
{
    /** Open the KBSCN driver.
     *
     * @param[in] p_ctrl     Pointer to KBSCN device handle
     * @param[in] p_cfg      Pointer to the configuration structure
     */
    fsp_err_t (* open)(kbscn_ctrl_t * const p_ctrl, kbscn_cfg_t const * const p_cfg);

    /** Close the KBSCN driver.
     *
     * @param[in] p_ctrl     Pointer to KBSCN device handle.
     */
    fsp_err_t (* close)(kbscn_ctrl_t * const p_ctrl);

    /** Enable KBSCN Key Matrix scanning.
     *
     * @param[in] p_ctrl     Pointer to KBSCN device handle
     */
    fsp_err_t (* enable)(kbscn_ctrl_t * const p_ctrl);

    /** Disable KBSCN Key Matrix scanning.
     *
     * @param[in] p_ctrl     Pointer to KBSCN device handle
     */
    fsp_err_t (* disable)(kbscn_ctrl_t * const p_ctrl);

    /** Set timeout interval for inactivity
     *
     * @param[in] p_ctrl                Pointer to KBSCN device handle
     * @param[in] inactive_timeout      Interval for inactivity timeout, measured in scan cycles.
     *                                  Set to 0 to disable inactivity scan stop.
     */
    fsp_err_t (* inactivityTimeoutSet)(kbscn_ctrl_t * const p_ctrl, uint8_t const inactive_timeout);

    /** Reset KBSCN FIFO
     *
     * @param[in] p_ctrl        Pointer to KBSCN device handle
     */
    fsp_err_t (* fifoReset)(kbscn_ctrl_t * const p_ctrl);

    /**
     * Specify callback function and optional context pointer and working memory pointer.
     *
     * @param[in]   p_ctrl                   Pointer to the RTC control block.
     * @param[in]   p_callback               Callback function
     * @param[in]   p_context                Pointer to send to callback function
     * @param[in]   p_working_memory         Pointer to volatile memory where callback structure can be allocated
     */
    fsp_err_t (* callbackSet)(kbscn_ctrl_t * const p_api_ctrl, void (* p_callback)(kbscn_callback_args_t *),
                              void const * const p_context, kbscn_callback_args_t * const p_callback_memory);
} kbscn_api_t;

/** This structure encompasses everything that is needed to use an instance of this interface. */
typedef struct st_kbscn_instance
{
    kbscn_ctrl_t      * p_ctrl;        ///< Pointer to the control structure for this instance
    kbscn_cfg_t const * p_cfg;         ///< Pointer to the configuration structure for this instance
    kbscn_api_t const * p_api;         ///< Pointer to the API structure for this instance
} kbscn_instance_t;

/******************************************************************************************************************//**
 * @} (end defgroup KBSCN_API)
 *********************************************************************************************************************/

/* Common macro for FSP header files. There is also a corresponding FSP_HEADER macro at the top of this file. */
FSP_FOOTER
#endif