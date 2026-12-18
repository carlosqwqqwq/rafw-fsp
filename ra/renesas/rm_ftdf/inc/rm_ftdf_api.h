/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/*******************************************************************************************************************//**
 * @ingroup RENESAS_CONNECTIVITY_INTERFACES
 * @defgroup RM_FTDF_API FTDF Interface
 * @brief Interface for FTDF communications.
 * @{
 **********************************************************************************************************************/

#ifndef RM_FTDF_API_H
#define RM_FTDF_API_H

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/
#include "bsp_api.h"

/* Common macro for FSP header files. There is also a corresponding FSP_FOOTER macro at the end of this file. */
FSP_HEADER

/*********************************************************************************************************************
 * Typedef definitions
 *********************************************************************************************************************/

/**
 * @brief common types
 */
typedef uint64_t ftdf_time_t;

/**
 * @brief can be used for the following purposes:
 * - stack number if that build supports multipan,
 * - protocol type identifier (ZigBee: @ref RM_FTDF_STACK_ID_ZB or Thread @ref RM_FTDF_STACK_ID_OT)
 *
 */

/** @{ */
typedef enum e_ftdf_stack_id
{
    RM_FTDF_STACK_ID_OT        = 0x00U, /* Thread Protocol */
    RM_FTDF_STACK_ID_ZB        = 0x01U, /* Zigbee Protocol */
    RM_FTDF_STACK_ID_BROADCAST = 0xFEU, /* Broadcast packets */
    RM_FTDF_STACK_ID_UNDEFINED = 0xFFU  /* Packet intended for both stacks */
} ftdf_stack_id_t;

/** @} */

/**
 * @name TX status codes
 * @anchor ftdf_tx_status_t
 */

/** @{ */
typedef enum e_ftdf_tx_status
{
    RM_FTDF_TX_STATUS_OK                   = 0U,  /*!< OK */
    RM_FTDF_TX_STATUS_CHANNEL_BUSY         = 1U,  /*!< CHANNEL_BUSY */
    RM_FTDF_TX_STATUS_LBT_TO_ERROR         = 2U,  /*!< LBT_TO_ERROR */
    RM_FTDF_TX_STATUS_RETRY_COUNT_EXCEEDED = 3U,  /*!< RETRY_COUNT_EXCEEDED */
    RM_FTDF_TX_STATUS_NO_ACK               = 4U,  /*!< NO_ACK */
    RM_FTDF_TX_STATUS_ABORT                = 5U,  /*!< ABORT */
    RM_FTDF_TX_STATUS_UNDEFINED            = 255U /*!< UNDEFINED */
} ftdf_tx_status_t;

/** @} */

/**
 * @name RX status codes
 * @anchor ftdf_rx_status_t
 */

/** @{ */
typedef enum e_ftdf_rx_status
{
    RM_FTDF_RX_STATUS_OK   = 0U,       /*!< OK */
    RM_FTDF_RX_STATUS_FAIL = 1U        /*!< RX_FAIL */
} ftdf_rx_status_t;

/** @} */

/**
 * @brief Parameters of the received frame.
 */
typedef struct st_ftdf_rx_frame_param
{
    uint8_t     channel;           /*!< channel num */
    uint8_t     lqi;               /*!< LQI (correlation at some HW) */
    int8_t      rssi;              /*!< RSSI of the received frame */
    uint8_t     pending_bit;       /*!< Pending bit according to the source matching hw/sw and in Imm-ACK sent automatically */
    uint8_t     secure_enh_ack;    /*!< Secured Enh ACK was sent */
    ftdf_time_t rx_timestamp;      /*!< rx timestamp in us according to the radio clock */
    uint32_t    ack_frame_ctr;     /*!< ACK security frame counter (applicable when `mAckedWithSecEnhAck` is set) */
    uint8_t     ack_key_id;        /*!< ACK security Key Id (applicable when `mAckedWithSecEnhAck` is set) */
} ftdf_rx_frame_param_t;

/**
 * Represents which metrics should be reported.
 */
typedef struct ftdf_link_metrics_cfg_t
{
    bool pduCount      : 1;   /*!< Pdu count (Reserved). */
    bool lqi           : 1;   /*!< Link Quality Indicator. */
    bool linkMargin    : 1;   /*!< Link Margin.*/
    bool rssi          : 1;   /*!< Received Signal Strength Indicator.*/
    uint8_t reserved   : 4;   /*!< Reserved, this is for reference device.*/
} ftdf_link_metrics_cfg_t;

/**
 * @brief Parameters for the transmitted frame.
 */
typedef struct st_ftdf_tx_frame_flags
{
    uint8_t csma_backoffs    : 3;      /*!< For a “transmit” command, it is the max allowed backoffs before CCA failure. set mMaxCsmaBackoffs=0, with mCsmaCaEnabled=1, for CCA with no CSMA. For a “tx done” event, it specifies the actual number of CSMA backoffs */
    uint8_t is_hdr_upd       : 1;      /*!< Indicates whether frame counter and CSL IEs are updated in the header. */
    uint8_t is_a_retx        : 1;      /*!< Indicates whether the frame is a retransmission or not. */
    uint8_t csma_ca_enabled  : 1;      /*!< Set to true to enable CSMA-CA for this packet, false otherwise. */
    uint8_t csl_present      : 1;      /*!< Set to true if CSL header IE is present */
    uint8_t is_sec_processed : 1;      /*!< True if SubMac should skip the AES processing of this frame. */
    uint8_t tx_at            : 1;      /*!< True: Start transmission at "tx_at_timestamp". False: Start transmission right away */
} ftdf_tx_frame_flags_t;


#define RM_FTDF_MAC_KEY_SIZE          (16)

typedef struct st_ftdf_mac_key
{
    uint8_t m8[RM_FTDF_MAC_KEY_SIZE];     ///< 16 bytes.
} ftdf_mac_key_t;

/**
 * @brief Parameters for packet TX operation
 */

typedef struct st_ftdf_tx_frame_param
{
    uint8_t                channel;             /*!< Channel to transmit the frame (0x00 - use the reception channel for transmission) */
    uint8_t                repeats;             /*!< Number of transmit repeats for GreenPower frame */
    uint32_t               tx_repeat_period;    /*!< Delay in microseconds between repeated frames */
    uint32_t               tx_at_timestamp;     /*!< Start transmission at a given radio-timestamp */
    uint8_t                rx_channel_after_tx; /*!< Channel to start reception after end of transmission, 0x00 keep behaviour stored in internal context */

    const ftdf_mac_key_t * aes_key;
    uint32_t               frame_counter;       /*!< Frame counter value associated with this transmission */
    uint32_t               csl_sample_time;     /*!< The next sample time, in microseconds */
    uint16_t               csl_phase_offset;    /*!< Offset of the CSL Phase field in the frame, in bytes. Valid only if mCslPresent is set */
    uint16_t               csl_period;          /*!< CSL period in units of 10 symbols */
    uint8_t                security_level;      /*!< Security level for this transmission */
    uint8_t                mhr_length;          /*!< Authenticated MHR length for RSS AES-CCM processing */

    ftdf_tx_frame_flags_t  ops;
} ftdf_tx_frame_param_t;

/**
 * @brief Parameters for packet TX complete
 */
typedef struct st_ftdf_tx_conf
{
    uint8_t         status;            /*!< TX status */
    uint32_t        tx_timestamp;      /*!< Timestamp is TX complete */
    uint8_t         ack_lqi;           /*!< LQI of MAC ACK received */
    int8_t          ack_rssi;          /*!< RSSI of MAC ACK received */
    uint32_t        ack_rx_timestamp;  /*!< ACK rx timestamp in us according to the radio clock */
    const uint8_t * p_ack_psdu;        /*!< The ACK PSDU */
    uint8_t         ack_psdu_length;   /*!< Length of the ACK PSDU */
    uint8_t         csma_backoffs;     /*!< Specifies the actual number of CSMA backoffs */
} ftdf_tx_conf_t;

/**
 * @brief High-level callback to allocate a buffer for a single packet.
 *
 * The buffer is either to be freed by calling @ref ftdf_buf_free_func_t or passed up into @ref ftdf_received_func_t.
 *
 *  @return pointer to the buffer (bytes array)
 */
typedef uint8_t * (* ftdf_buf_alloc_func_t)(void);

/**
 * @brief High-level callback to free buffer allocated by the call of @ref ftdf_buf_alloc_func_t.
 *
 *  @param[in] p_buf - pointer returned by @ref ftdf_buf_alloc_func_t
 */
typedef void (* ftdf_buf_free_func_t)(uint8_t * p_buf);

/**
 * @brief High-level callback to packet receive indication for the upper layer.
 *
 * @param[in] p_buf - packet body. The buffer is allocated by the call to @ref ftdf_buf_alloc_func_t. The callee should free the buffer
 * @param[in] len - packet body length
 * @param[in] p_params - parameters of the received packet. May be allocated in the caller stack
 * @param[in] status - RX status @ref ftdf_rx_status_t, 0 if RX is ok
 */
typedef void (* ftdf_rx_complete_func_t)(uint8_t * p_buf, uint8_t len, ftdf_rx_frame_param_t * p_params,
                                         ftdf_rx_status_t status);

/**
 * @brief Callback called when TX (optionally with waiting for ACK rx) is done
 *
 * @param[in] p_tx_conf - pointer to TX completion information
 */
typedef void (* ftdf_tx_complete_func_t)(const ftdf_tx_conf_t * p_tx_conf);

/**
 * @brief Callback called when ED scan is completed
 *
 * @param[in] status - Scan status, 0 if scan is ok
 * @param[in] max_rssi - Max RSSI in [-128, 127] dBm
 * @param[in] ed_value - ED value [0, 255] units
 */
typedef void (* ftdf_ed_scan_complete_func_t)(fsp_err_t status, int8_t max_rssi, uint8_t ed_value);

/**
 * @brief Callback called when Enh ACK must be generated
 *
 * @param[in] p_rx_buffer - pointer to received frame buffer
 * @param[in] len - received frame length
 * @param[in] p_frame_param - parameters of the received packet
 * @param[out] pp_enh_ack - output pointer to generated Enh-ACK buffer
 * @param[out] p_enh_ack_len - output pointer to generated Enh-ACK length
 * @return true if Enh-ACK was generated, false otherwise
 */
typedef bool (* ftdf_gen_enh_ack_func_t)(uint8_t * p_rx_buffer, uint8_t len, ftdf_rx_frame_param_t * p_frame_param,
                                         uint8_t ** pp_enh_ack, uint8_t * p_enh_ack_len);

/**
 * @brief The definition of upper layer callbacks for radio Ll API
 */
typedef struct st_ftdf_callbacks
{
    ftdf_rx_complete_func_t      rx_complete;      /*!< Upper level callback called to pass received packet up from the radio layer  */
    ftdf_tx_complete_func_t      tx_complete;      /*!< Upper level callback called by the radio level when TX is complete  */
    ftdf_ed_scan_complete_func_t ed_scan_complete; /*!< Upper level callback called to pass ED scan result from the radio layer  */
} ftdf_callbacks_t;

/**
 * @brief the type for storing value of extended address
 */
typedef uint8_t ftdf_ieee_addr_t[8];

/** FTDF middleware configuration block */
typedef struct st_ftdf_cfg
{
    ftdf_callbacks_t callbacks;
    void const     * p_extend;         ///< Pointer to extended configuration by instance of interface.
} ftdf_cfg_t;

/** FTDF control block. gAllocate an instance specific control block to pass into the FTDF API calls.
 */
typedef void ftdf_ctrl_t;

/** FTDF APIs */
typedef struct st_ftdf_api
{
    /*******************************************************************************************************************//**
     * Initialize the FTDF API control block, callbacks, and CMAC-specific context
     *
     * @param[in] p_api_ctrl Pointer to the FTDF API control block
     * @param[in] ftdf_cfg   Pointer to the FTDF interface configuration
     *
     * @retval FSP_SUCCESS The operation completed successfully
     **********************************************************************************************************************/
    fsp_err_t (* open)(ftdf_ctrl_t * const p_api_ctrl, ftdf_cfg_t const * const ftdf_cfg);

    /*******************************************************************************************************************//**
     * De-initialize the radio API
     *
     * @param[in] p_api_ctrl Pointer to the FTDF API control block
     *
     * @retval FSP_SUCCESS The operation completed successfully
     **********************************************************************************************************************/
    fsp_err_t (* close)(ftdf_ctrl_t * const p_api_ctrl);

    /*******************************************************************************************************************//**
     * Set the working page and channel
     *
     * @param[in] p_api_ctrl Pointer to the FTDF API control block
     * @param[in] page       Radio page. #. 0 for 2.4 GHz
     * @param[in] channel    Channel number
     *
     * @retval FSP_SUCCESS             The operation completed successfully
     * @retval FSP_ERR_INVALID_CHANNEL The requested channel is outside the supported range
     * @retval FSP_ERR_INVALID_STATE   The radio is not in a valid state
     **********************************************************************************************************************/
    fsp_err_t (* channelSet)(ftdf_ctrl_t * const p_api_ctrl, uint8_t page, uint8_t channel);

    /*******************************************************************************************************************//**
     * Update FTDF callbacks at runtime
     *
     * @param[in] p_api_ctrl  Pointer to the FTDF API control block
     * @param[in] p_callbacks Pointer to the FTDF callback table
     *
     * @retval FSP_SUCCESS The operation completed successfully
     **********************************************************************************************************************/
    fsp_err_t (* callbackSet)(ftdf_ctrl_t * const p_api_ctrl, const ftdf_callbacks_t * p_callbacks);

    /*******************************************************************************************************************//**
     * Set promiscuous mode
     *
     * This mode can be used to implement a sniffer
     *
     * @param[in] p_api_ctrl      Pointer to the FTDF API control block
     * @param[in] promiscuousMode `true` to enable promiscuous mode, `false` to disable it
     *
     * @retval FSP_SUCCESS The operation completed successfully
     **********************************************************************************************************************/
    fsp_err_t (* promiscuousModeSet)(ftdf_ctrl_t * const p_api_ctrl, bool promiscuousMode);

    /*******************************************************************************************************************//**
     * Get the current promiscuous mode setting
     *
     * @param[in]  p_api_ctrl        Pointer to the FTDF API control block
     * @param[out] p_promiscuousMode `true` if promiscuous mode is enabled, `false` otherwise
     *
     * @retval FSP_SUCCESS The operation completed successfully
     **********************************************************************************************************************/
    fsp_err_t (* promiscuousModeGet)(ftdf_ctrl_t * const p_api_ctrl, bool * p_promiscuousMode);

    /*******************************************************************************************************************//**
     * Set the long IEEE address for the specified stack
     *
     * Note that HW may or may not support different long addresses per stack id even in a multipan build
     *
     * @param[in] p_api_ctrl Pointer to the FTDF API control block
     * @param[in] stack_id   Stack number if that build supports multipan, ignored otherwise
     * @param[in] mac_addr   Long address
     *
     * @retval FSP_SUCCESS The operation completed successfully
     **********************************************************************************************************************/
    fsp_err_t (* macAddressSet)(ftdf_ctrl_t * const p_api_ctrl, ftdf_stack_id_t stack_id,
                                const ftdf_ieee_addr_t mac_addr);

    /*******************************************************************************************************************//**
     * Get the current long IEEE address
     *
     * The address can be either set by @see RM_FTDF_MacAddressSet() or fetched from the HW
     *
     * @param[in]  p_api_ctrl   Pointer to the FTDF API control block
     * @param[in]  stack_id     Stack number if that build supports multipan, ignored otherwise
     * @param[out] out_mac_addr Buffer to receive the long address
     *
     * @retval FSP_SUCCESS The operation completed successfully
     **********************************************************************************************************************/
    fsp_err_t (* macAddressGet)(ftdf_ctrl_t * const p_api_ctrl, ftdf_stack_id_t stack_id,
                                ftdf_ieee_addr_t out_mac_addr);

    /*******************************************************************************************************************//**
     * Set the local PAN ID to filter incoming packets
     *
     * Setting the PAN ID to `0xFFFF` disables filtering by PAN ID
     *
     * @param[in] p_api_ctrl Pointer to the FTDF API control block
     * @param[in] stack_id   Stack number if the build supports multipan, ignored otherwise
     * @param[in] pan_id     PAN ID to set
     *
     * @retval FSP_SUCCESS The operation completed successfully
     **********************************************************************************************************************/
    fsp_err_t (* panIdSet)(ftdf_ctrl_t * const p_api_ctrl, ftdf_stack_id_t stack_id, uint16_t pan_id);

    /*******************************************************************************************************************//**
     * Set the local short address to filter incoming packets
     *
     * Setting the short address to `0xFFFF` disables filtering by short address
     *
     * @param[in] p_api_ctrl Pointer to the FTDF API control block
     * @param[in] stack_id   Stack number if that build supports multipan, ignored otherwise
     * @param[in] short_addr Short address to set
     *
     * @retval FSP_SUCCESS The operation completed successfully
     **********************************************************************************************************************/
    fsp_err_t (* shortAddressSet)(ftdf_ctrl_t * const p_api_ctrl, ftdf_stack_id_t stack_id, uint16_t short_addr);

    /*******************************************************************************************************************//**
     * Get the local short address used for incoming packet filtering
     *
     * The address can be set by @see RM_FTDF_ShortAddressSet()
     *
     * @param[in]  p_api_ctrl   Pointer to the FTDF API control block
     * @param[in]  stack_id     Stack id, @see ftdf_stack_id_t
     * @param[out] p_short_addr Buffer to receive the short address
     *
     * @retval FSP_SUCCESS The operation completed successfully
     **********************************************************************************************************************/
    fsp_err_t (* shortAddressGet)(ftdf_ctrl_t * const p_api_ctrl, ftdf_stack_id_t stack_id, uint16_t * p_short_addr);

    /*******************************************************************************************************************//**
     * Set the local long address used for incoming packet filtering
     *
     * Setting the long address to all `0xFF` disables filtering by long address
     *
     * @param[in] p_api_ctrl  Pointer to the FTDF API control block
     * @param[in] stack_id    Stack id, @see ftdf_stack_id_t
     * @param[in] p_long_addr Pointer to the long address to set
     *
     * @retval FSP_SUCCESS The operation completed successfully
     **********************************************************************************************************************/
    fsp_err_t (* longAddressSet)(ftdf_ctrl_t * const p_api_ctrl, ftdf_stack_id_t stack_id, const uint8_t * p_long_addr);

    /*******************************************************************************************************************//**
     * Get the local long address used for incoming packet filtering
     *
     * The address can be set by @see RM_FTDF_LongAddressSet()
     *
     * @param[in]  p_api_ctrl  Pointer to the FTDF API control block
     * @param[in]  stack_id    Stack id, @see ftdf_stack_id_t
     * @param[out] p_long_addr Buffer to receive the long address.
     *
     * @retval FSP_SUCCESS The operation completed successfully
     **********************************************************************************************************************/
    fsp_err_t (* longAddressGet)(ftdf_ctrl_t * const p_api_ctrl, ftdf_stack_id_t stack_id, uint8_t * p_long_addr);

    /*******************************************************************************************************************//**
     * Get the factory-assigned IEEE EUI-64 for the SoC
     *
     * @param[in]  p_api_ctrl   Pointer to the FTDF API control block
     * @param[in]  stack_id     Stack id, @see ftdf_stack_id_t
     * @param[out] p_ieee_eui64 Buffer to receive the IEEE EUI-64 value
     *
     * @retval FSP_SUCCESS The operation completed successfully
     **********************************************************************************************************************/
    fsp_err_t (* ieeeEui64Get)(ftdf_ctrl_t * const p_api_ctrl, ftdf_stack_id_t stack_id, uint8_t * p_ieee_eui64);

    /*******************************************************************************************************************//**
     * Add device short address into the source matching table and set its pending bit state
     *
     * @param[in] p_api_ctrl  Pointer to the FTDF API control block
     * @param[in] stack_id    Stack id, @see ftdf_stack_id_t used to set the pending bit mode
     * @param[in] short_addr  Short address is a key value for the source matching table
     * @param[in] pending_bit `true` to set the pending bit when a source matching address is found in thread mode
     *
     * @retval FSP_SUCCESS           The operation completed successfully
     * @retval FSP_ERR_INVALID_STATE The radio is not in a valid state
     **********************************************************************************************************************/
    fsp_err_t (* sourceMatchShortAddressAddWithPendingBitSet)(ftdf_ctrl_t * const p_api_ctrl, ftdf_stack_id_t stack_id,
                                                              uint16_t short_addr, bool pending_bit);

    /*******************************************************************************************************************//**
     * Remove device short address from the source matching table
     *
     * @param[in] p_api_ctrl Pointer to the FTDF API control block
     * @param[in] stack_id   Stack id, @see ftdf_stack_id_t used to specify the pending bit mode
     * @param[in] short_addr Short address is a key value for the source matching table
     *
     * @retval FSP_SUCCESS           The operation completed successfully
     * @retval FSP_ERR_INVALID_STATE The radio is not in a valid state
     **********************************************************************************************************************/
    fsp_err_t (* sourceMatchShortAddressDelete)(ftdf_ctrl_t * const p_api_ctrl, ftdf_stack_id_t stack_id,
                                                uint16_t short_addr);

    /*******************************************************************************************************************//**
     * Add a long address to the source matching table
     *
     * @param[in] p_api_ctrl Pointer to the FTDF API control block
     * @param[in] stack_id   Stack id, @see ftdf_stack_id_t used to set the pending bit mode
     * @param[in] mac_addr   Long address is a key for the source matching table
     *
     * @retval FSP_SUCCESS           The operation completed successfully
     * @retval FSP_ERR_INVALID_STATE The radio is not in a valid state
     **********************************************************************************************************************/
    fsp_err_t (* sourceMatchIeeeAddressAdd)(ftdf_ctrl_t * const p_api_ctrl, ftdf_stack_id_t stack_id,
                                            const ftdf_ieee_addr_t mac_addr);

    /*******************************************************************************************************************//**
     * Remove a long address from the source matching table
     *
     * @param[in] p_api_ctrl Pointer to the FTDF API control block
     * @param[in] stack_id   Stack id, @see ftdf_stack_id_t used to set the pending bit mode
     * @param[in] mac_addr   Long address is a key for the source matching table
     *
     * @retval FSP_SUCCESS           The operation completed successfully
     * @retval FSP_ERR_INVALID_STATE The radio is not in a valid state
     **********************************************************************************************************************/
    fsp_err_t (* sourceMatchIeeeAddressDelete)(ftdf_ctrl_t * const p_api_ctrl, ftdf_stack_id_t stack_id,
                                               const ftdf_ieee_addr_t mac_addr);

    /*******************************************************************************************************************//**
     * Get the timestamp of the last transmitted packet
     *
     * To be used mainly at MAC certification time
     *
     * @param[in]  p_api_ctrl Pointer to the FTDF API control block
     * @param[out] p_time_us  Pointer to the output timestamp in microseconds
     *
     * @retval FSP_SUCCESS The operation completed successfully
     **********************************************************************************************************************/
    fsp_err_t (* txTimestampGet)(ftdf_ctrl_t * const p_api_ctrl, ftdf_time_t * p_time_us);

    /*******************************************************************************************************************//**
     * Start an ED scan on the current channel
     *
     * @param[in] p_api_ctrl       Pointer to the FTDF API control block
     * @param[in] scan_duration_ms ED scan duration in milliseconds
     *
     * @retval FSP_SUCCESS           The operation completed successfully
     * @retval FSP_ERR_INVALID_STATE The radio is not in a valid state
     **********************************************************************************************************************/
    fsp_err_t (* edScanStart)(ftdf_ctrl_t * const p_api_ctrl, uint16_t scan_duration_ms);

    /*******************************************************************************************************************//**
     * Turn on background RX on the current channel
     *
     * @param[in] p_api_ctrl Pointer to the FTDF API control block
     *
     * @retval FSP_SUCCESS           The operation completed successfully
     * @retval FSP_ERR_INVALID_STATE The radio is not in a valid state
     * @retval FSP_ERR_IN_USE        The radio is busy
     **********************************************************************************************************************/
    fsp_err_t (* rxOnSet)(ftdf_ctrl_t * const p_api_ctrl);

    /*******************************************************************************************************************//**
     * Turn off background RX on the current channel
     *
     * @param[in] p_api_ctrl Pointer to the FTDF API control block
     *
     * @retval FSP_SUCCESS           The operation completed successfully
     * @retval FSP_ERR_INVALID_STATE The radio is not in a valid state
     **********************************************************************************************************************/
    fsp_err_t (* rxOffSet)(ftdf_ctrl_t * const p_api_ctrl);

    /*******************************************************************************************************************//**
     * Get the current background RX state
     *
     * @param[in]  p_api_ctrl Pointer to the FTDF API control block
     * @param[out] p_rx_state `true` if background RX is enabled, `false` otherwise
     *
     * @retval FSP_SUCCESS The operation completed successfully
     **********************************************************************************************************************/
    fsp_err_t (* rxStateGet)(ftdf_ctrl_t * const p_api_ctrl, bool * p_rx_state);

    /*******************************************************************************************************************//**
     * Get the current idle state
     *
     * @param[in]  p_api_ctrl   Pointer to the FTDF API control block
     * @param[out] p_idle_state `true` if the radio is in sleep mode, `false` otherwise
     *
     * @retval FSP_SUCCESS The operation completed successfully
     **********************************************************************************************************************/
    fsp_err_t (* idleStateGet)(ftdf_ctrl_t * const p_api_ctrl, bool * p_idle_state);

    /*******************************************************************************************************************//**
     * Set the TX power on the current channel
     *
     * @param[in] p_api_ctrl   Pointer to the FTDF API control block
     * @param[in] tx_power_dbm TX power in dBm
     *
     * @retval FSP_SUCCESS           The operation completed successfully
     * @retval FSP_ERR_INVALID_STATE The radio is not in a valid state
     **********************************************************************************************************************/
    fsp_err_t (* txPowerSet)(ftdf_ctrl_t * const p_api_ctrl, int8_t tx_power_dbm);

    /*******************************************************************************************************************//**
     * Get the current channel TX power level
     *
     * @param[in]  p_api_ctrl     Pointer to the FTDF API control block
     * @param[out] p_tx_power_dbm Buffer to receive the TX power in dBm
     *
     * @retval FSP_SUCCESS The operation completed successfully
     **********************************************************************************************************************/
    fsp_err_t (* txPowerGet)(ftdf_ctrl_t * const p_api_ctrl, int8_t * p_tx_power_dbm);

    /*******************************************************************************************************************//**
     * Initiate packet TX operation
     *
     * Depending on the parameters, it can be a TX frame data (beacon, command), GPFS, CSL, or Enh-ACK.
     * @see ftdf_tx_complete_func_t is called when TX operation, optionally with ACK reception completed
     *
     * @param[in] p_api_ctrl     Pointer to the FTDF API control block
     * @param[in] p_frame_buffer Pointer to the packet data
     * @param[in] frame_len      Packet length
     * @param[in] p_params       Pointer to TX parameters
     *
     * @retval FSP_SUCCESS           The operation completed successfully
     * @retval FSP_ERR_INVALID_STATE The radio is not in a valid state
     **********************************************************************************************************************/
    fsp_err_t (* frameSend)(ftdf_ctrl_t * const p_api_ctrl, const uint8_t * p_frame_buffer, uint8_t frame_len,
                            const ftdf_tx_frame_param_t * p_params);

    /*******************************************************************************************************************//**
     * Schedule a radio reception window at a specific time and duration
     *
     * @param[in] p_api_ctrl  Pointer to the FTDF API control block
     * @param[in] channel     Channel to perform timed reception. Use `0x00` to keep the channel, set by @see RM_FTDF_ChannelSet()
     * @param[in] start_us    Receive window start time relative to the local radio clock
     * @param[in] duration_us Receive window duration in microseconds, measured by the local radio clock
     *
     * @retval FSP_SUCCESS           The operation completed successfully
     * @retval FSP_ERR_INVALID_STATE The radio is not in a valid state
     **********************************************************************************************************************/
    fsp_err_t (* receiveAt)(ftdf_ctrl_t * const p_api_ctrl, uint8_t channel, uint32_t start_us, uint32_t duration_us);

    /*******************************************************************************************************************//**
     * Turn the radio off, put it into idle mode
     *
     * @param[in] p_api_ctrl Pointer to the FTDF API control block
     *
     * @retval FSP_SUCCESS           The operation completed successfully
     * @retval FSP_ERR_INVALID_STATE The radio is not in a valid state
     * @retval FSP_ERR_IN_USE        The radio is busy
     **********************************************************************************************************************/
    fsp_err_t (* idleSet)(ftdf_ctrl_t * const p_api_ctrl);

    /*******************************************************************************************************************//**
     * Enable radio interrupts or unlock the radio access mutex
     *
     * @param[in] p_api_ctrl Pointer to the FTDF API control block
     *
     * @retval FSP_SUCCESS The operation completed successfully
     **********************************************************************************************************************/
    fsp_err_t (* interruptsEnable)(ftdf_ctrl_t * const p_api_ctrl);

    /*******************************************************************************************************************//**
     * Disable radio interrupts or lock the radio access mutex
     *
     * This protects data structures accessed by the main loop and by the radio callbacks (which might be called in ISR or another thread/task).
     * Disabling interrupts (or its equivalent by locking mutex etc) guarantees that no callback will be called until interrupt enable
     *
     * @param[in] p_api_ctrl Pointer to the FTDF API control block
     *
     * @retval FSP_SUCCESS The operation completed successfully
     **********************************************************************************************************************/
    fsp_err_t (* interruptsDisable)(ftdf_ctrl_t * const p_api_ctrl);

    /*******************************************************************************************************************//**
     * Enable automatic immediate ACK (Auto-Imm-ACK) transmission by the HW or radio level
     *
     * @param[in] p_api_ctrl Pointer to the FTDF API control block
     *
     * @retval FSP_SUCCESS The operation completed successfully
     **********************************************************************************************************************/
    fsp_err_t (* autoImmAckEnable)(ftdf_ctrl_t * const p_api_ctrl);

    /*******************************************************************************************************************//**
     * Disable automatic immediate ACK (Auto-Imm-ACK) transmission by the HW or radio level
     *
     * @param[in] p_api_ctrl Pointer to the FTDF API control block
     *
     * @retval FSP_SUCCESS The operation completed successfully
     **********************************************************************************************************************/
    fsp_err_t (* autoImmAckDisable)(ftdf_ctrl_t * const p_api_ctrl);

    /*******************************************************************************************************************//**
     * Enable automatic enhanced ACK (Auto-Enh-ACK) transmission on supported HW or radio level
     *
     * @param[in] p_api_ctrl Pointer to the FTDF API control block
     *
     * @retval FSP_SUCCESS The operation completed successfully
     **********************************************************************************************************************/
    fsp_err_t (* autoEnhAckEnable)(ftdf_ctrl_t * const p_api_ctrl);

    /*******************************************************************************************************************//**
     * Disable automatic enhanced ACK (Auto-Enh-ACK) transmission on supported HW or radio level
     *
     * @param[in] p_api_ctrl Pointer to the FTDF API control block
     *
     * @retval FSP_SUCCESS The operation completed successfully
     **********************************************************************************************************************/
    fsp_err_t (* autoEnhAckDisable)(ftdf_ctrl_t * const p_api_ctrl);

    /*******************************************************************************************************************//**
     * Configure Link Metrics information to be included in Enhanced ACKs for the specified requester.
     *
     * @param[in] p_api_ctrl Pointer to the FTDF API control block
     * @param[in] link_metrics_config Represents which metrics should be reported.
     * @param[in] short_addr Short address of the node requesting Link Metrics
     * @param[in] ext_addr Extended address of the node requesting Link Metrics
     *
     * @retval FSP_SUCCESS The operation completed successfully
     **********************************************************************************************************************/
    fsp_err_t (* enhAckLinkMetricsConfig)(ftdf_ctrl_t * const p_api_ctrl,
                                          ftdf_link_metrics_cfg_t link_metrics_config,
                                          uint16_t short_addr,
                                          const ftdf_ieee_addr_t ext_addr);

    /*******************************************************************************************************************//**
     * Get the current 32-bit radio time in microseconds
     *
     * @param[in]  p_api_ctrl Pointer to the FTDF API control block
     * @param[out] p_time_us  Pointer to the output timestamp in microseconds
     *
     * @retval FSP_SUCCESS The operation completed successfully
     **********************************************************************************************************************/
    fsp_err_t (* timeUsNow32BitGet)(ftdf_ctrl_t * const p_api_ctrl, uint32_t * p_time_us);

    /*******************************************************************************************************************//**
     * Get the current 64-bit radio time in microseconds
     *
     * @warning, currently return value limited to 32-bit
     *
     * @param[in]  p_api_ctrl Pointer to the FTDF API control block
     * @param[out] p_time_us  Pointer to the output timestamp, @see ftdf_time_t in microseconds
     *
     * @retval FSP_SUCCESS The operation completed successfully
     **********************************************************************************************************************/
    fsp_err_t (* timeUsNow64BitGet)(ftdf_ctrl_t * const p_api_ctrl, ftdf_time_t * p_time_us);

    /*******************************************************************************************************************//**
     * Update the MAC keys and key index
     *
     * @param[in] p_api_ctrl Pointer to the FTDF API control block
     * @param[in] key_mode   Key ID mode
     * @param[in] key_id     Current MAC key index
     * @param[in] prev_key   Pointer to the previous MAC key
     * @param[in] curr_key   Pointer to the current MAC key
     * @param[in] next_key   Pointer to the next MAC key
     *
     * @retval FSP_SUCCESS The operation completed successfully
     **********************************************************************************************************************/
    fsp_err_t (* macKeySet)(ftdf_ctrl_t * const p_api_ctrl, uint8_t key_mode, uint8_t key_id, const uint8_t * prev_key,
                            const uint8_t * curr_key, const uint8_t * next_key);

    /*******************************************************************************************************************//**
     * Enable or disable the CSL receiver
     *
     * @param[in] p_api_ctrl Pointer to the FTDF API control block
     * @param[in] csl_period CSL period in units of 10 symbols. Use `0` to disable CSL
     * @param[in] short_addr Short source address of the CSL receiver peer
     * @param[in] long_addr  MAC address of the CSL receiver peer
     *
     * @retval FSP_SUCCESS           The operation completed successfully
     * @retval FSP_ERR_INVALID_STATE The radio is not in a valid state
     **********************************************************************************************************************/
    fsp_err_t (* cslEnable)(ftdf_ctrl_t * const p_api_ctrl, uint32_t csl_period, uint16_t short_addr,
                            const ftdf_ieee_addr_t long_addr);

    /*******************************************************************************************************************//**
     * Update the CSL sample time in the radio
     *
     * @param[in] p_api_ctrl         Pointer to the FTDF API control block
     * @param[in] csl_sample_time_us The next sample time, in microseconds. It is
     *                               the time when the first symbol of the MHR of
     *                               the frame is expected
     *
     * @retval FSP_SUCCESS The operation completed successfully
     **********************************************************************************************************************/
    fsp_err_t (* cslSampleTimeUpdate)(ftdf_ctrl_t * const p_api_ctrl, uint32_t csl_sample_time_us);

    /*******************************************************************************************************************//**
     * Set the current MAC frame counter value
     *
     * @param[in] p_api_ctrl        Pointer to the FTDF API control block
     * @param[in] mac_frame_counter MAC frame counter value
     *
     * @retval FSP_SUCCESS The operation completed successfully
     **********************************************************************************************************************/
    fsp_err_t (* macFrameCounterSet)(ftdf_ctrl_t * const p_api_ctrl, uint32_t mac_frame_counter);

    /*******************************************************************************************************************//**
     * Configure CCA (Clear Channel Assessment)
     *
     * @param[in] p_api_ctrl        Pointer to the FTDF API control block
     * @param[in] cca_mode          CCA mode:
     *                              `0x0` Energy detection
     *                              `0x1` Carrier Sense
     *                              `0x2` Energy detection and Carrier Sense in combination
     * @param[in] cca_duration_us   CCA sensing duration in microseconds
     * @param[in] cca_threshold_dbm Energy-detection threshold in dBm
     *
     * @retval FSP_SUCCESS           The operation completed successfully
     * @retval FSP_ERR_INVALID_STATE The radio is not in a valid state
     **********************************************************************************************************************/
    fsp_err_t (* ccaConfig)(ftdf_ctrl_t * const p_api_ctrl, uint8_t cca_mode, uint16_t cca_duration_us,
                            int8_t cca_threshold_dbm);

    /*******************************************************************************************************************//**
     * Set the minimum RSSI threshold used for frame reception
     *
     * @param[in] p_api_ctrl           Pointer to the FTDF API control block
     * @param[in] energy_threshold_dbm Threshold in dBm in [-128, 127]
     *
     * @retval FSP_SUCCESS           The operation completed successfully
     * @retval FSP_ERR_INVALID_STATE The radio is not in a valid state
     **********************************************************************************************************************/
    fsp_err_t (* minimumEnergyThresholdSet)(ftdf_ctrl_t * const p_api_ctrl, int8_t energy_threshold_dbm);

    /*******************************************************************************************************************//**
     * Get the receiver sensitivity
     *
     * @param[in]  p_api_ctrl                 Pointer to the FTDF API control block
     * @param[out] p_receiver_sensitivity_dbm Buffer to receive the sensitivity value in dBm
     *
     * @retval FSP_SUCCESS The operation completed successfully
     **********************************************************************************************************************/
    fsp_err_t (* receiverSensitivityGet)(ftdf_ctrl_t * const p_api_ctrl, int8_t * p_receiver_sensitivity_dbm);

    /*******************************************************************************************************************//**
     * Set the receive duration interval
     *
     * @param[in] p_api_ctrl     Pointer to the FTDF API control block
     * @param[in] rx_duration_us Time for the receiver to be on, in microseconds
     *
     * @retval FSP_SUCCESS           The operation completed successfully
     * @retval FSP_ERR_INVALID_STATE The radio is not in a valid state
     **********************************************************************************************************************/
    fsp_err_t (* rxDurationSet)(ftdf_ctrl_t * const p_api_ctrl, uint32_t rx_duration_us);
} ftdf_api_t;

typedef struct st_ftdf_instance
{
    ftdf_ctrl_t      * p_ctrl;
    ftdf_cfg_t const * p_cfg;
    ftdf_api_t const * p_api;
} ftdf_instance_t;

/*******************************************************************************************************************//**
 * @} (end defgroup RM_FTDF_API)
 **********************************************************************************************************************/

/* Common macro for SSP header files. There is also a corresponding FSP_HEADER macro at the top of this file. */
FSP_FOOTER

#endif                                 /* RM_FTDF_API_H */
