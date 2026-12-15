/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/*******************************************************************************************************************//**
 * @addtogroup I3C_W
 * @{
 **********************************************************************************************************************/

#ifndef R_I3C_W_H
#define R_I3C_W_H

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/
#include "r_i3c_api.h"
#include "r_transfer_api.h"

/* Common macro for FSP header files. There is also a corresponding FSP_FOOTER macro at the end of this file. */
FSP_HEADER

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/

/** Short Data Argument max size. */
#define I3C_W_SDA_MAX_SIZE                      (3)

/** HOT JOIN request ID. */
#define I3C_W_HOT_JOIN_ID                       (0x2)

/** Event Status Provided by the callback. */
#define I3C_W_EVENT_STATUS_SUCCESS              (0x0) ///< The transfer was completed as expected.
#define I3C_W_EVENT_STATUS_CRC                  (0x1) ///< A CRC error was detected.
#define I3C_W_EVENT_STATUS_PARITY               (0x2) ///< A parity error was detected.
#define I3C_W_EVENT_STATUS_FRAME                (0x3) ///< A frame error was detected.
#define I3C_W_EVENT_STATUS_IBA_NACK             (0x4) ///< I3C Broadcast Address NACK Error
#define I3C_W_EVENT_STATUS_ADDRESS_NACK         (0x5) ///< The transfer was NACK'd.
#define I3C_W_EVENT_STATUS_OVERFLOW             (0x6) ///< A Receive FIFO overflow or Transmit FIFO underflow occurred.
#define I3C_W_EVENT_STATUS_ABORTED              (0x8) ///< In master mode, the transfer was aborted.
#define I3C_W_EVENT_STATUS_I2C_W_NACK_ERR       (0x9) ///< I2C Slave Write Data NACK Error.
#define I3C_W_EVENT_STATUS_IBI_NACK_DISABLED    (0xA) ///< An IBI was NACK'd and the a DISEC command was sent.
#define I3C_W_EVENT_STATUS_TRANSMIT_END         (0xB) ///< The transfer ended.

/***********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/

/** I3C private transfer speed for I3C and I2C mode that can be selected at run-time using @ref i3c_api_t::deviceSelect. */
typedef enum e_i3c_w_bitrate_mode
{
    I3C_W_BITRATE_MODE_SDR0_I3C_FAST_MODE_I2C      = 0, ///< SDR0 for I3C mode and 400kb/s for I2C mode.
    I3C_W_BITRATE_MODE_SDR1_I3C_FAST_MODE_PLUS_I2C = 1, ///< SDR1 for I3C mode and 1Mb/s for I2C mode.
    I3C_W_BITRATE_MODE_SDR2_I3C      = 2,               ///< SDR2 for I3C mode, valid only in I3C mode.
    I3C_W_BITRATE_MODE_SDR3_I3C      = 3,               ///< SDR3 for I3C mode, valid only in I3C mode.
    I3C_W_BITRATE_MODE_SDR4_I3C      = 4,               ///< SDR4 for I3C mode, valid only in I3C mode.
    I3C_W_BITRATE_MODE_FAST_MODE_I3C = 7                ///< 400kb/s for I3C mode, valid only in I3C mode.
} i3c_w_bitrate_mode_t;

/** I3C interrupt source */
typedef enum e_i3c_w_intr_source
{
    I3C_W_INT_TX_THLD_STS         = I3C_I3C_INTR_STATUS_REG_TX_THLD_STS_Msk,         ///< Transmit Buffer Threshold Status
    I3C_W_INT_RX_THLD_STS         = I3C_I3C_INTR_STATUS_REG_RX_THLD_STS_Msk,         ///< Receive Buffer Threshold Status
    I3C_W_INT_IBI_THLD_STS        = I3C_I3C_INTR_STATUS_REG_IBI_THLD_STS_Msk,        ///< IBI Buffer Threshold Status
    I3C_W_INT_CMD_QUEUE_READY_STS = I3C_I3C_INTR_STATUS_REG_CMD_QUEUE_READY_STS_Msk, ///< Command Queue Ready
    I3C_W_INT_RESP_READY_STS      = I3C_I3C_INTR_STATUS_REG_RESP_READY_STS_Msk,      ///< Response Queue Ready Status
    I3C_W_INT_TRANSFER_ABORT_STS  = I3C_I3C_INTR_STATUS_REG_TRANSFER_ABORT_STS_Msk,  ///< Transfer Abort Status
    I3C_W_INT_TRANSFER_ERR_STS    = I3C_I3C_INTR_STATUS_REG_TRANSFER_ERR_STS_Msk,    ///< Transfer Error Status
} i3c_w_intr_source_t;

/** Command Attribute definitions of the Command Type */
typedef enum e_i3c_w_command_attribute
{
    I3C_W_COMMAND_ATTR_CMD            = 0, ///< I3C Transfer Command
    I3C_W_COMMAND_ATTR_ARG            = 1, ///< I3C Transfer Argument
    I3C_W_COMMAND_ATTR_SDAP           = 2, ///< I3C Short Data Argument
    I3C_W_COMMAND_ATTR_ADDR_ASSGN_CMD = 3, ///< I3C Address Assignment Command
} i3c_w_command_attribute_t;

/** I3C SCL timings structure definition
 *
 * +----------+--------------------------------------------+---------------------------------------------+
 * |          |                  Mixed bus                 |                   Pure bus                  |
 * |          +--------------------------+-----------------+---------------------------+-----------------+
 * |          |   Core clock at 128 MHz  | SCL speed (MHz) |    Core clock at 32 MHz   | SCL speed (MHz) |
 * +----------+--------------------------+-----------------+---------------------------+-----------------+
 * |  I2C FM  |    i2c_fm_hcnt = 0xA0    |       0.4       |     i2c_fm_hcnt = 0x28    |       0.4       |
 * |          |    i2c_fm_lcnt = 0xA0    |                 |     i2c_fm_lcnt = 0x28    |                 |
 * +----------+--------------------------+-----------------+---------------------------+-----------------+
 * |  I2C FM+ |  i2c_fm_plus_hcnt = 0x40 |        1        |  i2c_fm_plus_hcnt = 0x10  |        1        |
 * |          |  i2c_fm_plus_lcnt = 0x40 |                 |  i2c_fm_plus_lcnt = 0x10  |                 |
 * +----------+--------------------------+-----------------+---------------------------+-----------------+
 * | I3C SDR0 |     i3c_pp_hcnt = 0x6    |      11.8       |     i3c_pp_hcnt = 0x5     |       3.2       |
 * |          |     i3c_pp_lcnt = 0x5    |                 |     i3c_pp_lcnt = 0x5     |                 |
 * +----------+--------------------------+-----------------+---------------------------+-----------------+
 * |  I3C OD  |     i3c_od_hcnt = 0x5    |       4.1       |     i3c_od_hcnt = 0x5     |       3.2       |
 * |          |     i3c_od_lcnt = 0x1A   |                 |      i3c_od_lcnt = 0x5    |                 |
 * +----------+--------------------------+-----------------+---------------------------+-----------------+
 * | I3C SDR1 | i3c_sdr1_ext_lcnt = 0xA  |        8        |  i3c_sdr1_ext_lcnt = 0x7  |        3        |
 * +----------+--------------------------+-----------------+---------------------------+-----------------+
 * | I3C SDR2 | i3c_sdr2_ext_lcnt = 0xF  |        6        |  i3c_sdr2_ext_lcnt = 0x8  |       2.4       |
 * +----------+--------------------------+-----------------+---------------------------+-----------------+
 * | I3C SDR3 | i3c_sdr3_ext_lcnt = 0x1A |        4        |  i3c_sdr3_ext_lcnt = 0xB  |        2        |
 * +----------+--------------------------+-----------------+---------------------------+-----------------+
 * | I3C SDR4 | i3c_sdr4_ext_lcnt = 0x3A |        2        |  i3c_sdr4_ext_lcnt = 0x12 |       1.4       |
 * +----------+--------------------------+-----------------+---------------------------+-----------------+
 *
 */
typedef struct s_i3c_w_scl_config
{
    uint16_t i2c_fm_hcnt;              ///< I2C fast mode SCL high count
    uint16_t i2c_fm_lcnt;              ///< I2C fast mode SCL low count
    uint16_t i2c_fm_plus_lcnt;         ///< I2C fast mode plus SCL low count
    uint8_t  i2c_fm_plus_hcnt;         ///< I2C fast mode plus SCL high count
    uint8_t  i3c_pp_hcnt;              ///< I3C push-pull SCL high count
    uint8_t  i3c_pp_lcnt;              ///< I3C push-pull SCL low count
    uint8_t  i3c_od_hcnt;              ///< I3C open-drain SCL high count
    uint8_t  i3c_od_lcnt;              ///< I3C open-drain SCL low count
    uint8_t  i3c_sdr1_ext_lcnt;        ///< I3C SDR1 extended SCL low count
    uint8_t  i3c_sdr2_ext_lcnt;        ///< I3C SDR2 extended SCL low count
    uint8_t  i3c_sdr3_ext_lcnt;        ///< I3C SDR3 extended SCL low count
    uint8_t  i3c_sdr4_ext_lcnt;        ///< I3C SDR4 extended SCL low count
} i3c_w_scl_config_t;

/* I3C CMD response definition */
typedef struct s_i3c_w_transfer_cmd_response
{
    uint32_t response;
    bool     valid;
} i3c_w_transfer_cmd_response_t;

/** Settings for controlling the drivers behavior in response to IBIs. */
typedef struct s_i3c_w_ibi_control
{
    uint32_t hot_join_acknowledge                : 1; ///< If false, NACK all Hot Join requests.
    uint32_t notify_rejected_hot_join_requests   : 1; ///< Notify the application when an IBI Hot-Join request has been NACK'd.
    uint32_t notify_rejected_mastership_requests : 1; ///< Notify the application when an IBI Mastership request has been NACK'd.
    uint32_t notify_rejected_interrupt_requests  : 1; ///< Notify the application when an IBI Interrupt request has been NACK'd.
} i3c_w_ibi_control_t;

/* Buffer descriptor for keeping track of a read transfer. */
typedef struct s_i3c_w_read_buffer_descriptor
{
    uint8_t * p_buffer;                ///< Pointer to a buffer for storing data that has been read.
    uint32_t  count;                   ///< Number of bytes that have been read.
    uint32_t  buffer_size;             ///< Total size of the buffer.

    /** Flag for keeping track of whether the @ref I3C_EVENT_READ_BUFFER_FULL callback has been issued. */
    bool read_request_issued;
} i3c_w_read_buffer_descriptor_t;

/* Buffer descriptor for keeping track of a write transfer. */
typedef struct s_i3c_w_write_buffer_descriptor
{
    uint8_t * p_buffer;                ///< Pointer to a buffer that will be read during a write transfer.
    uint32_t  count;                   ///< Number of bytes that have been written.
    uint32_t  buffer_size;             ///< Total size of the buffer.
} i3c_w_write_buffer_descriptor_t;

/** Channel control block. DO NOT INITIALIZE.  Initialization occurs when @ref i3c_api_t::open is called. */
typedef struct s_i3c_w_instance_ctrl
{
    uint32_t                        open;                     ///< Indicates whether the open() API has been successfully called.
    I3C_Type                      * p_reg;                    ///< Base register for this channel
    uint8_t                         current_command_code;     ///< The current Common Command Code that is being transferred.
    uint32_t                        device_index;             ///< The device index selected using @ref i3c_api_t::deviceSelect.
    i3c_w_bitrate_mode_t            device_bitrate_mode;      ///< I3C private transfer speed for I3C and I2C mode.
    bool                            restart;                  ///< The termination condition for the transfer.
    uint32_t                        next_word;                ///< The next word that will be written to the FIFO.
    uint32_t                        ibi_next_word;            ///< The next word that will be written to the IBI FIFO.
    i3c_w_transfer_cmd_response_t   cmd_response;             ///< I3C command response, used only in blocking transfers
    i3c_w_write_buffer_descriptor_t write_buffer_descriptor;  ///< Buffer descriptor for keeping track of a write transfer.
    i3c_w_read_buffer_descriptor_t  read_buffer_descriptor;   ///< Buffer descriptor for keeping track of a read transfer.
    i3c_w_read_buffer_descriptor_t  ibi_buffer_descriptor;    ///< Buffer descriptor for keeping track of an IBI read/write transfer.
    volatile uint32_t               ibi_transfer_count_final; ///< The total number of bytes read during an IBI transfer.
    volatile uint32_t               internal_state;           ///< Used to track the current state of the driver.
    i3c_cfg_t const               * p_cfg;                    ///< A pointer to the configuration structure provided during open.
} i3c_w_instance_ctrl_t;

/** Extended configuration for r_i3c. */
typedef struct s_i3c_w_extended_cfg
{
    i3c_w_scl_config_t  scl_cfg;       ///< I3C clock (SCL) settings, refer to datasheet for details.
    bool                select_divn;   ///< Select the clock source (DIVN/DIV1 clock).
    i3c_w_ibi_control_t ibi_control;   ///< Configure the driver's behavior in response to IBIs.
    bool                iba;           ///< Include Broadcast Address (0x7E) in private transfers.

    /**
     * The time in I3C reference clock ticks needed in order to detect the bus free condition
     * (See "Bus Free Condition" in the MIPI I3C Specification v1.0).
     */
    uint32_t  bus_free_detection_time;
    IRQn_Type gen_irq;                 ///< Generic I3C Interrupt IRQ number.
    IRQn_Type txr_irq;                 ///< Transfer End IRQ number.
    IRQn_Type rx_irq;                  ///< Receive FIFO Full IRQ number.
    IRQn_Type tx_irq;                  ///< Transmit FIFO Empty IRQ number.
    IRQn_Type ibi_irq;                 ///< IBI IRQ number.
    uint8_t   ipl;                     ///< Interrupt Priority for the dedicated TXE, RX & TXR interrupts.
    uint8_t   gen_ipl;                 ///< Generic I3C Interrupt Priority.
} i3c_w_extended_cfg_t;

/**********************************************************************************************************************
 * Exported global variables
 **********************************************************************************************************************/

/** @cond INC_HEADER_DEFS_SEC */
/** Filled in Interface API structure for this Instance. */
extern const i3c_api_t g_i3c_on_i3c_w;

/** @endcond */

/***********************************************************************************************************************
 * Public APIs
 **********************************************************************************************************************/
fsp_err_t R_I3C_W_Open(i3c_ctrl_t * const p_api_ctrl, i3c_cfg_t const * const p_cfg);
fsp_err_t R_I3C_W_Enable(i3c_ctrl_t * const p_api_ctrl);
fsp_err_t R_I3C_W_DeviceCfgSet(i3c_ctrl_t * const p_api_ctrl, i3c_device_cfg_t const * const p_device_cfg);
fsp_err_t R_I3C_W_MasterDeviceTableSet(i3c_ctrl_t * const                   p_api_ctrl,
                                       uint32_t                             device_index,
                                       i3c_device_table_cfg_t const * const p_device_table_cfg);
fsp_err_t R_I3C_W_SlaveStatusSet(i3c_ctrl_t * const p_api_ctrl, i3c_device_status_t status);
fsp_err_t R_I3C_W_DeviceSelect(i3c_ctrl_t * const p_api_ctrl, uint32_t device_index, uint32_t bitrate_mode);
fsp_err_t R_I3C_W_DynamicAddressAssignmentStart(i3c_ctrl_t * const            p_api_ctrl,
                                                i3c_address_assignment_mode_t address_assignment_mode,
                                                uint32_t                      starting_device_index,
                                                uint32_t                      device_count);
fsp_err_t R_I3C_W_CommandSend(i3c_ctrl_t * const                     p_api_ctrl,
                              i3c_command_descriptor_t const * const p_command_descriptor);
fsp_err_t R_I3C_W_Write(i3c_ctrl_t * const p_api_ctrl, uint8_t const * const p_data, uint32_t length, bool restart);
fsp_err_t R_I3C_W_Read(i3c_ctrl_t * const p_api_ctrl, uint8_t * const p_data, uint32_t length, bool restart);
fsp_err_t R_I3C_W_IbiWrite(i3c_ctrl_t * const    p_api_ctrl,
                           i3c_ibi_type_t        ibi_type,
                           uint8_t const * const p_data,
                           uint32_t              length);
fsp_err_t R_I3C_W_IbiRead(i3c_ctrl_t * const p_api_ctrl, uint8_t * const p_data, uint32_t length);
fsp_err_t R_I3C_W_Close(i3c_ctrl_t * const p_api_ctrl);
fsp_err_t R_I3C_W_SlaveInfoGet(i3c_ctrl_t * const p_api_ctrl, uint32_t device_index,
                               i3c_slave_info_t * const slave_info);

/*******************************************************************************************************************//**
 * @} (end defgroup I3C_W)
 **********************************************************************************************************************/

/* Common macro for FSP header files. There is also a corresponding FSP_HEADER macro at the top of this file. */
FSP_FOOTER

#endif
