/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/*******************************************************************************************************************//**
 * @addtogroup IRGEN_W
 * @{
 **********************************************************************************************************************/

#ifndef R_IRGEN_W_H
#define R_IRGEN_W_H

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/
#include "bsp_api.h"
#include "r_irgen_api.h"
#include "r_irgen_w_cfg.h"

/* Common macro for FSP header files. There is also a corresponding FSP_FOOTER macro at the end of this file. */
FSP_HEADER

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/

/* Indicates whether to reserve the first entry of the Code and Repeat FIFOs. */
#if BSP_FEATURE_IRGEN_FIRST_FIFO_ENTRY_RESERVED
 #define IRGEN_W_FIRST_FIFO_ENTRY_RESERVED                 (1U)
#else
 #define IRGEN_W_FIRST_FIFO_ENTRY_RESERVED                 (0U)
#endif

/* Maximum Code FIFO 32-bit word size. */
#if IRGEN_W_FIRST_FIFO_ENTRY_RESERVED
 #define IRGEN_W_CODE_FIFO_MAX_WORDS                       (15U)
#else
 #define IRGEN_W_CODE_FIFO_MAX_WORDS                       (16U)
#endif

/* Maximum Repeat FIFO 32-bit word size. */
#if IRGEN_W_FIRST_FIFO_ENTRY_RESERVED
 #define IRGEN_W_REPEAT_FIFO_MAX_WORDS                     (3U)
#else
 #define IRGEN_W_REPEAT_FIFO_MAX_WORDS                     (4U)
#endif

/* Maximum number of digital message payload length in bits. */
#define IRGEN_W_DIGITAL_MESSAGE_MAX_PAYLOAD_LEN_IN_BITS    (26U)

/* Maximum number of paint message items in irgen_w_message_t. */
#define IRGEN_W_PAINT_MESSAGE_MAX_ITEMS                    (2U)

/***********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/

/** IRGEN message type */
typedef enum e_irgen_message_type
{
    IRGEN_W_MESSAGE_TYPE_PAINT   = 0,  ///< Paint message.
    IRGEN_W_MESSAGE_TYPE_DIGITAL = 1,  ///< Digital message.
} irgen_message_type_t;

/** IRGEN digital/paint message structure. */
typedef union u_irgen_w_message
{
    uint32_t data;

    struct st_digital
    {
        uint32_t payload      : 26;    ///< Digital message consisting of logic 1s and logic 0s
        uint32_t length       : 5;     ///< Number of valid bits. Range 1 to 26. Subtract from 1 when writing to FIFO.
        uint32_t message_type : 1;     ///< Message type (1 = Digital message)
    } digital;

    struct st_paint
    {
        uint32_t duration1     : 14;   ///< Mark/space duration in carrier clock cycles
        uint32_t symbol_type1  : 1;    ///< Symbol type (1: Mark, 0: Space)
        uint32_t message_type1 : 1;    ///< Message type (0 = Paint message)
        uint32_t duration0     : 14;   ///< Mark/space duration in carrier clock cycles
        uint32_t symbol_type0  : 1;    ///< Symbol type (1: Mark, 0: Space)
        uint32_t message_type0 : 1;    ///< Message type (0 = Paint message)
    } paint;
} irgen_w_message_t;

/** IRGEN instance control block. DO NOT INITIALIZE. Initialized in @ref irgen_api_t::open(). */
typedef struct st_irgen_w_instance_ctrl
{
    uint32_t            open;                      ///< Open status of IRGEN
    irgen_cfg_t const * p_cfg;                     ///< Pointer to the configuration structure
    void              * p_context;                 ///< User defined context passed into callback
    void (* p_callback)(irgen_callback_args_t *);  ///< Pointer to callback function

    irgen_w_message_t pending_message_code_fifo;   ///< Pending digital/paint messages for Code FIFO
    irgen_w_message_t pending_message_repeat_fifo; ///< Pending digital/paint messages for Repeat FIFO

    /* Pointer to non-secure memory that can be used to pass arguments to a non-secure callback function. */
    irgen_callback_args_t * p_callback_memory;
} irgen_w_instance_ctrl_t;

/**********************************************************************************************************************
 * Exported global variables
 **********************************************************************************************************************/

/** @cond INC_HEADER_DEFS_SEC */
/** Interface Structure for user access */
extern const irgen_api_t g_irgen_on_irgen_w;

/** @endcond */

/***********************************************************************************************************************
 * Public APIs
 **********************************************************************************************************************/
fsp_err_t R_IRGEN_W_Open(irgen_ctrl_t * const p_ctrl, irgen_cfg_t const * const p_cfg);
fsp_err_t R_IRGEN_W_Close(irgen_ctrl_t * const p_ctrl);
fsp_err_t R_IRGEN_W_Start(irgen_ctrl_t * const p_ctrl);
fsp_err_t R_IRGEN_W_Stop(irgen_ctrl_t * const p_ctrl);
fsp_err_t R_IRGEN_W_Write(irgen_ctrl_t * const p_ctrl, uint8_t const * p_data, uint16_t const data_bits);
fsp_err_t R_IRGEN_W_PaintWrite(irgen_ctrl_t * const       p_ctrl,
                               irgen_paint_data_t const * p_data,
                               uint16_t const             data_length);
fsp_err_t R_IRGEN_W_RepeatWrite(irgen_ctrl_t * const p_ctrl, uint8_t const * p_data, uint16_t const data_bits);
fsp_err_t R_IRGEN_W_PaintRepeatWrite(irgen_ctrl_t * const       p_ctrl,
                                     irgen_paint_data_t const * p_data,
                                     uint16_t const             data_length);
fsp_err_t R_IRGEN_W_StatusGet(irgen_ctrl_t * const p_ctrl, irgen_status_t * const p_status);
fsp_err_t R_IRGEN_W_CallbackSet(irgen_ctrl_t * const          p_ctrl,
                                void (                      * p_callback)(irgen_callback_args_t *),
                                void * const                  p_context,
                                irgen_callback_args_t * const p_callback_memory);

/* Common macro for FSP header files. There is also a corresponding FSP_HEADER macro at the top of this file. */
FSP_FOOTER

#endif                                 // R_IRGEN_W_H

/*******************************************************************************************************************//**
 * @} (end defgroup IRGEN_W)
 **********************************************************************************************************************/
