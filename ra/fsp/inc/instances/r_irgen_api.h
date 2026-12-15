/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#ifndef R_IRGEN_API_H
#define R_IRGEN_API_H

/*******************************************************************************************************************//**
 * @ingroup RENESAS_CONNECTIVITY_INTERFACES
 * @defgroup IRGEN_API IRGEN Interface
 * @brief Interface for Infrared Generator (IRGEN).
 *
 * @section IRGEN_API_SUMMARY Summary
 * The IRGEN interface provides functionality for configuring and controlling the infrared generator peripheral.
 * It supports configurable carrier frequency, symbol timing for logical 0/1, repeat transmission, and
 * two FIFOs (Code and Repeat) for IR command data. An interrupt can be triggered upon completing
 * transmission from the Code FIFO.
 *
 * @{
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/
#include "bsp_api.h"

/* Common macro for FSP header files. There is also a corresponding FSP_FOOTER macro at the end of this file. */
FSP_HEADER

/**********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/

/* Scale factor for carrier duty ratio. */
#define IRGEN_CARRIER_DUTY_RATIO_SCALE_FACTOR    (10000U)

/*****************************************************************************
 * Typedef definitions
 ******************************************************************************/

/** IRGEN logic bit format */
typedef enum e_irgen_logic_format
{
    IRGEN_LOGIC_FORMAT_MARK_SPACE = 0, ///< Logic bit starts with mark followed by space.
    IRGEN_LOGIC_FORMAT_SPACE_MARK = 1, ///< Logic bit starts with space followed by mark.
} irgen_logic_format_t;

/** IRGEN repeat source type */
typedef enum e_irgen_repeat_type
{
    IRGEN_REPEAT_TYPE_CODE   = 0,      ///< Repeat from Code FIFO.
    IRGEN_REPEAT_TYPE_REPEAT = 1,      ///< Repeat from Repeat FIFO.
} irgen_repeat_type_t;

/** IRGEN FIFO selection */
typedef enum e_irgen_fifo
{
    IRGEN_FIFO_CODE   = 0,             ///< Code FIFO.
    IRGEN_FIFO_REPEAT = 1,             ///< Repeat FIFO.
} irgen_fifo_t;

/** IRGEN symbol type */
typedef enum e_irgen_symbol_type
{
    IRGEN_SYMBOL_TYPE_SPACE = 0,       ///< Space (no carrier).
    IRGEN_SYMBOL_TYPE_MARK  = 1,       ///< Mark (carrier on).
} irgen_symbol_type_t;

/** IRGEN paint-type IR data */
typedef struct st_irgen_paint_data
{
    irgen_symbol_type_t symbol_type;   ///< Symbol type.
    uint16_t            duration;      ///< Symbol duration.
} irgen_paint_data_t;

/** IRGEN callback arguments */
typedef struct st_irgen_callback_args
{
    void * p_context;                  ///< Placeholder for user data.
} irgen_callback_args_t;

/** IRGEN status */
typedef struct st_irgen_status
{
    uint8_t code_fifo_words;           ///< Number of words in Code FIFO.
    bool    code_fifo_full;            ///< Code FIFO full flag.
    uint8_t rep_fifo_words;            ///< Number of words in Repeat FIFO.
    bool    rep_fifo_full;             ///< Repeat FIFO full flag.
    bool    busy;                      ///< IR generator busy flag.
} irgen_status_t;

/** IRGEN general configuration */
typedef struct st_irgen_cfg
{
    /* Carrier frequency configuration */
    uint16_t carrier_freq;                               ///< Carrier frequency in Hz.
    uint16_t carrier_duty_ratio;                         ///< Carrier duty ratio x 10000. (e.g., 1/3 -> 3333)

    /* Symbol format */
    irgen_logic_format_t zero_format;                    ///< Symbol format for logical zero.
    irgen_logic_format_t one_format;                     ///< Symbol format for logical one.

    /* Symbol timing configuration */
    uint8_t one_mark;                                    ///< Mark duration for logic one in carrier clock cycles. Must be > 0.
    uint8_t one_space;                                   ///< Space duration for logic one in carrier clock cycles. Must be > 0.
    uint8_t zero_mark;                                   ///< Mark duration for logic zero in carrier clock cycles. Must be > 0.
    uint8_t zero_space;                                  ///< Space duration for logic zero in carrier clock cycles. Must be > 0.

    /** Repeat configuration */
    irgen_repeat_type_t repeat_type;                     ///< Repeat source selection.
    uint16_t            repeat_time;                     ///< Repeat time in carrier clock cycles.
    uint16_t            repeat_iterations;               ///< Number of retransmissions after initial message. 0 = no repeat.

    bool         invert_output;                          ///< Invert IR output if true.
    IRQn_Type    irq;                                    ///< Transmit complete IRQ number.
    uint8_t      ipl;                                    ///< Transmit complete interrupt priority.
    void       * p_context;                              ///< Placeholder for user data.
    void const * p_extend;                               ///< Extension parameter for hardware specific settings.

    void (* p_callback)(irgen_callback_args_t * p_args); ///< Callback function.
} irgen_cfg_t;

/** IRGEN control block. Allocate using driver instance control structure from driver instance header file. */
typedef void irgen_ctrl_t;

/** IRGEN functions implemented at the HAL layer will follow this API. */
typedef struct st_irgen_api
{
    /** Initialize IRGEN peripheral; configure carrier frequency, symbol timing,
     *  control settings, and repeat configuration.
     *
     * @param[in]  p_ctrl   Pointer to control handle structure.
     * @param[in]  p_cfg    Pointer to configuration structure.
     */
    fsp_err_t (* open)(irgen_ctrl_t * const p_ctrl, irgen_cfg_t const * const p_cfg);

    /** Close the IRGEN peripheral by stopping any transmission in progress, disabling interrupts.
     *
     * @param[in]  p_ctrl   Pointer to control handle structure.
     */
    fsp_err_t (* close)(irgen_ctrl_t * const p_ctrl);

    /** Start IR transmission.
     *
     * @param[in]  p_ctrl   Pointer to control handle structure.
     */
    fsp_err_t (* start)(irgen_ctrl_t * const p_ctrl);

    /** Stop IR transmission.
     *
     * @param[in]  p_ctrl   Pointer to control handle structure.
     */
    fsp_err_t (* stop)(irgen_ctrl_t * const p_ctrl);

    /** Write digital IR data to the Code FIFO.
     *
     * @param[in]  p_ctrl      Pointer to control handle structure.
     * @param[in]  p_data      Pointer to digital IR data to write.
     * @param[in]  data_bits   Number of data bits.
     */
    fsp_err_t (* write)(irgen_ctrl_t * const p_ctrl, uint8_t const * p_data, uint16_t const data_bits);

    /** Write paint-type IR data to the Code FIFO.
     *
     * @param[in]  p_ctrl      Pointer to control handle structure.
     * @param[in]  p_data      Pointer to paint-type IR data to write.
     * @param[in]  data_length Number of paint-type IR data items.
     */
    fsp_err_t (* paintWrite)(irgen_ctrl_t * const p_ctrl, irgen_paint_data_t const * p_data,
                             uint16_t const data_length);

    /** Write digital IR data to the Repeat FIFO.
     *
     * @param[in]  p_ctrl      Pointer to control handle structure.
     * @param[in]  p_data      IR data to write.
     * @param[in]  data_bits   Number of data bits.
     */
    fsp_err_t (* repeatWrite)(irgen_ctrl_t * const p_ctrl, uint8_t const * p_data, uint16_t const data_bits);

    /** Write paint-type IR data to the Repeat FIFO.
     *
     * @param[in]  p_ctrl      Pointer to control handle structure.
     * @param[in]  p_data      Pointer to paint-type IR data to write.
     * @param[in]  data_length Number of paint-type IR data items.
     */
    fsp_err_t (* paintRepeatWrite)(irgen_ctrl_t * const p_ctrl, irgen_paint_data_t const * p_data,
                                   uint16_t const data_length);

    /** Get IRGEN status including FIFO levels and busy state.
     *
     * @param[in]   p_ctrl     Pointer to control handle structure.
     * @param[out]  p_status   Pointer to store current status.
     */
    fsp_err_t (* statusGet)(irgen_ctrl_t * const p_ctrl, irgen_status_t * const p_status);

    /** Update callback function and context pointer.
     *
     * @param[in]  p_ctrl            Pointer to control handle structure.
     * @param[in]  p_callback        Callback function.
     * @param[in]  p_context         Pointer to send to callback function.
     * @param[in]  p_callback_memory Pointer to volatile memory where callback structure can be allocated.
     */
    fsp_err_t (* callbackSet)(irgen_ctrl_t * const p_ctrl, void (* p_callback)(irgen_callback_args_t *),
                              void * const p_context, irgen_callback_args_t * const p_callback_memory);
} irgen_api_t;

/** This structure encompasses everything that is needed to use an instance of this interface. */
typedef struct st_irgen_instance
{
    irgen_ctrl_t      * p_ctrl;        ///< Pointer to the control structure for this instance.
    irgen_cfg_t const * p_cfg;         ///< Pointer to the configuration structure for this instance.
    irgen_api_t const * p_api;         ///< Pointer to the API structure for this instance.
} irgen_instance_t;

/*******************************************************************************************************************//**
 * @} (end defgroup IRGEN_API)
 **********************************************************************************************************************/

/* Common macro for FSP header files. There is also a corresponding FSP_HEADER macro at the top of this file. */
FSP_FOOTER
#endif
