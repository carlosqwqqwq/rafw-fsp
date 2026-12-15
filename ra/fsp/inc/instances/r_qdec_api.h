/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#ifndef R_QDEC_API_H
#define R_QDEC_API_H

/*******************************************************************************************************************//**
 * @ingroup RENESAS_CONNECTIVITY_INTERFACES
 * @defgroup QDEC_API Quadrature Decoder Interface
 * @brief Interface for Quadrature Decoder communication.
 *
 * @section QDEC_API_SUMMARY Summary
 * The Quadrature decoder interface provides a common API for Quadrature HAL drivers. The quadrature interface supports:
 *        - Interrupt driven transmit/receive processing
 *        - Callback function support which can return an event code ??????? IRSE
 *
 *
 * @{
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#include "bsp_api.h"
#include "bsp_io.h"

/* Common macro for FSP header files. There is also a corresponding FSP_FOOTER macro at the end of this file. */
FSP_HEADER

/**********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/

/** Use this value to leave a QDEC input pin unassigned. */
#define QDEC_PIN_NOT_USED    ((bsp_io_port_pin_t) 0xFFFFU)

/**********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/

/** Quadrature Decoder Channel X-Y-Z Event Mode */
typedef enum e_qdec_chan_event_mode
{
    QUAD_CHANNEL_EVENT_MODE_NORMAL_CNT = 0, ///< Normal quadrature counting.
    QUAD_CHANNEL_EVENT_MODE_EDGE_CNT   = 1  ///< Count rising and falling edges of both inputs; simultaneous edges count once.
} qdec_chan_event_mode_t;

/** Local Quadrature Decoder Counter definition
 */
typedef struct st_quad_values
{
    int16_t quad_xcnt_raw;             ///< Raw X-axis counter value captured for the callback.
    int16_t quad_ycnt_raw;             ///< Raw Y-axis counter value captured for the callback.
    int16_t quad_zcnt_raw;             ///< Raw Z-axis counter value captured for the callback.
    uint8_t quad_event_cnt_raw;        ///< Raw event counter value captured for the callback.
} quad_values_t;

/** Callback function parameter data */
typedef struct st_qdec_callback_args
{
    uint32_t      channel;             ///< QDEC hardware channel that triggered the callback.
    void const  * p_context;           ///< User-defined context passed to the callback.
    quad_values_t hw_values;           ///< Counter values captured when the callback was triggered.
} qdec_callback_args_t;

/** User configuration structure, used in open function */
typedef struct st_qdec_cfg
{
    uint8_t                channel;                     ///< QDEC hardware channel to configure.
    uint16_t               clk_div;                     ///< QDEC clock division value.
    qdec_chan_event_mode_t chz_event_mode;              ///< Event-counting mode for the Z-axis inputs.
    qdec_chan_event_mode_t chy_event_mode;              ///< Event-counting mode for the Y-axis inputs.
    qdec_chan_event_mode_t chx_event_mode;              ///< Event-counting mode for the X-axis inputs.
    bsp_io_port_pin_t      chz_port_a_sel;              ///< GPIO pin for Z-axis input A, or QDEC_PIN_NOT_USED.
    bsp_io_port_pin_t      chz_port_b_sel;              ///< GPIO pin for Z-axis input B, or QDEC_PIN_NOT_USED.
    bsp_io_port_pin_t      chy_port_a_sel;              ///< GPIO pin for Y-axis input A, or QDEC_PIN_NOT_USED.
    bsp_io_port_pin_t      chy_port_b_sel;              ///< GPIO pin for Y-axis input B, or QDEC_PIN_NOT_USED.
    bsp_io_port_pin_t      chx_port_a_sel;              ///< GPIO pin for X-axis input A, or QDEC_PIN_NOT_USED.
    bsp_io_port_pin_t      chx_port_b_sel;              ///< GPIO pin for X-axis input B, or QDEC_PIN_NOT_USED.
    uint8_t                irq_thres;                   ///< Interrupt threshold. The interrupt fires after irq_thres + 1 events.
    IRQn_Type              qdec_irq;                    ///< QDEC interrupt vector.
    uint8_t                qdec_irq_prio;               ///< QDEC interrupt priority.
    void (* p_callback)(qdec_callback_args_t * p_args); ///< Callback invoked from the ISR.
    void const * p_context;                             ///< User-defined context passed to the callback.
    void const * p_extend;                              ///< Pointer to hardware-specific extension configuration.
} qdec_cfg_t;

/** Quadrature decoder control block.  Allocate an instance specific control block to pass into the Quadrature API calls. */
typedef void qdec_ctrl_t;

/** Interface definition for Quadrature controller */
typedef struct st_qdec_api
{
    /** Opens the Quadrature driver and initializes the hardware.
     *
     * @param[in] p_ctrl    Pointer to control block. Must be declared by user. Elements are set here.
     * @param[in] p_cfg     Pointer to configuration structure.
     */
    fsp_err_t (* open)(qdec_ctrl_t * const p_ctrl, qdec_cfg_t const * const p_cfg);

    /** Closes the driver and releases the Quadrature device.
     *
     * @param[in] p_ctrl    Pointer to control block set in qdec_api_t::close call.
     */
    fsp_err_t (* close)(qdec_ctrl_t * const p_ctrl);

    /** Enables the quadrature driver
     *
     * @param[in] p_ctrl    Pointer to control block set in qdec_api_t::enable call.
     */
    fsp_err_t (* enable)(qdec_ctrl_t * const p_ctrl);

    /** Disables the quadrature driver
     *
     * @param[in] p_ctrl    Pointer to control block set in qdec_api_t::disable call.
     */
    fsp_err_t (* disable)(qdec_ctrl_t * const p_ctrl);
} qdec_api_t;

/** This structure encompasses everything that is needed to use an instance of this interface. */
typedef struct st_qdec_instance
{
    qdec_ctrl_t      * p_ctrl;         ///< Pointer to the control structure for this instance
    qdec_cfg_t const * p_cfg;          ///< Pointer to the configuration structure for this instance
    qdec_api_t const * p_api;          ///< Pointer to the API structure for this instance
} qdec_instance_t;

/******************************************************************************************************************//**
 * @} (end defgroup QDEC_API)
 *********************************************************************************************************************/

/* Common macro for FSP header files. There is also a corresponding FSP_HEADER macro at the top of this file. */
FSP_FOOTER

#endif
