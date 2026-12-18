/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#ifndef RM_FTDF_API_FUNCTIONS_H
#define RM_FTDF_API_FUNCTIONS_H

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#include <stdio.h>

#include "bsp_api.h"
#include "rm_ftdf_api.h"

#define MAX_PDU_LEN                (127)
#define LONG_ADDR_LEN              (8)
#define IEEE_EUI64_LEN             (8)
#define EXT_ADDR_LEN               (8)
#define EVENT_TRACE_NUM_ENTRIES    (10)
#define MAX_EVENT_PAYLOAD          (64)

/**********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/

typedef enum e_ftdf_status
{
    FTDF_SUCCESS,
    FTDF_ERROR_CHANNEL_ACCESS_FAILURE,
    FTDF_ERROR_NO_ACK,
    FTDF_ERROR_ABORT,
    FTDF_ERROR_NO_BUFS,
    FTDF_ERROR_FAIL,
    FTDF_ERROR_INVALID_PARAMETER
} ftdf_status_t;

typedef enum e_ftdf_cca_mode
{
    FTDF_CCA_ED        = 0x00,         /* Energy detection as Clear Channel Assessment (CCA) mode */
    FTDF_CCA_CS        = 0x01,         /* Carrier Sense as Clear Channel Assessment (CCA) mode */
    FTDF_CCA_ED_AND_CS = 0x02,         /* Both Energy detection and Carrier Sense in combination as Clear Channel Assessment (CCA) mode */
    FTDF_CCA_ED_OR_CS  = 0x03,         /* Energy detection or Carrier Sense as Clear Channel Assessment (CCA) mode */
} ftdf_cca_mode_t;

typedef enum e_ftdf_transmission_type
{
    FTDF_TX_NOW     = 0,
    FTDF_DELAYED_TX = 1,
} ftdf_transmission_type_t;

typedef struct st_ftdf_radio_frame
{
    const uint8_t * mPsdu;             ///< The PSDU.
    uint8_t         mLength;           ///< Length of the PSDU.
    uint8_t         mChannel;          ///< Channel used to transmit/receive the frame.
    uint8_t         mRadioType;        ///< Radio link type - should be ignored by radio driver.

    /**
     * The union of transmit and receive information for a radio frame.
     */
    union
    {
        // Structure representing radio frame transmit information.
        struct
        {
            const ftdf_mac_key_t * mAesKey;    /// Reserved [The key material used for AES-CCM frame security].
            // otRadioIeInfo *mIeInfo;         /// Reserved [The pointer to the Header IE(s) related information].
            uint32_t mTxRepeatPeriod;          // Delay in microseconds between repeated frames
            uint32_t mTxDelay;                 // Delayed Tx
            uint32_t mTxScheduleTime;          // time in microseconds, referenced to radio clock. For a “transmit” command, config the target send time (after CCA if needed). For a “tx done” event, it specifies the actual transmit time by the radio.
            uint32_t mFrameCounter;            // Frame counter value associated with this transmission.
            uint32_t mCslSampleTime;           // The next sample time, in microseconds.
            uint16_t mCslPhaseOffset;          // Offset of the CSL Phase field in the frame, in bytes. Valid only if mCslPresent is set.
            uint16_t mCslPeriod;               // CSL period in units of 10 symbols.
            uint8_t  mSecurityLevel;           // Security level for this transmission.
            uint8_t  mMhrLength;               // Authenticated MHR length for RSS AES-CCM processing.
            uint8_t  mMaxCsmaBackoffs;         // For a “transmit” command, it is the max allowed backoffs before CCA failure. set mMaxCsmaBackoffs=0, with mCsmaCaEnabled=1, for CCA with no CSMA. For a “tx done” event, it specifies the actual number of CSMA backoffs
            uint8_t  mFrameRepeat;             // Number of times to repeat the frame Transmission
            uint8_t  mRxChannelAfterTxDone;    // Automatically switch to “continuous receive” with this channel, after current tx is done. Should be set to “oxFF” to disable continuous rx after tx
            bool     mIsHeaderUpdated     : 1; // Indicates whether frame counter and CSL IEs are updated in the header.
            bool     mIsARetx             : 1; ///< Indicates whether the frame is a retransmission or not.
            bool     mCsmaCaEnabled       : 1; ///< Set to true to enable CSMA-CA for this packet, false otherwise.
            bool     mCslPresent          : 1; ///< Set to true if CSL header IE is present.
            bool     mIsSecurityProcessed : 1; ///< True if SubMac should skip the AES processing of this frame.
        } mTxInfo;

        // Structure representing radio frame receive information.
        struct
        {
            uint32_t mTimestamp;             // The time of the local radio clock in microseconds when the end of Rx SFD
            uint32_t mAckFrameCounter;       ///< ACK security frame counter (applicable when `mAckedWithSecEnhAck` is set).
            uint8_t  mAckKeyId;              ///< ACK security key index (applicable when `mAckedWithSecEnhAck` is set).
            int8_t   mRssi;                  ///< Received signal strength indicator in dBm for received frames.
            uint8_t  mLqi;                   ///< Reserved (Link Quality Indicator for received frames)
            // Flags
            bool mAckedWithFramePending : 1; ///< This indicates if this frame was acknowledged with frame pending set.
            bool mAckedWithSecEnhAck    : 1; ///< This indicates if this frame was acknowledged with secured enhance ACK.
        } mRxInfo;
    } mInfo;
} ftdf_radio_frame_t;


typedef struct st_ftdf_radio_config
{
    int8_t          ccaThresholdDbm;
    uint16_t        ccaDuration;         // in microseconds
    uint8_t         autoAckMode;         // 0-autoAck disabled , 1-ImmAck enabled no EnhAck, 2-autoAck enabled (Imm and Enh)
    uint8_t         framePendingGenMode; // 0-disabled, 1 - enabled when responding to data request commands only(Zigbee mode), Pending bit will bet set to “1” when ACKing to an unknown device(not in the source match table) 2 - enabled when responding to data or mac commands(Thread mode).When ACKing to an unknown device(not in the source match table), pendingBit will be “0”.
    ftdf_cca_mode_t ccaMode;             // 0x0 represents use of Energy detection as Clear Channel Assessment (CCA) mode
    // 0x1 represents use of Carrier Sense as Clear Channel Assessment (CCA) mode
    // 0x2 represents use of both Energy detection and Carrier Sense in combination as Clear       Channel Assessment (CCA) mode
    int8_t   rxSensitivityDbm;           // RX sensitivity in dBm
    uint32_t rxRadioDuration;            // RX window duration in microseconds
} ftdf_radio_config_t;

typedef void rm_ftdf_instance_t;

/**********************************************************************************************************************
 * Public APIs
 **********************************************************************************************************************/
fsp_err_t     rm_ftdf_init(void);
void          rm_ftdf_set_pan_id(rm_ftdf_instance_t * aInstance, uint16_t panId);
void          rm_ftdf_set_short_address(rm_ftdf_instance_t * aInstance, uint16_t shortAddr);
void          rm_ftdf_set_long_address(rm_ftdf_instance_t * aInstance, const uint8_t * longAddr);
void          rm_ftdf_get_ieee_eui64(rm_ftdf_instance_t * aInstance, uint8_t * aIeeeEui64);
void          rm_ftdf_set_promiscuous_mode(rm_ftdf_instance_t * aInstance, bool enable);
ftdf_status_t rm_ftdf_enable_csl(rm_ftdf_instance_t * ftdfInstance,
                                 uint32_t             aCslPeriod,
                                 uint16_t             aShortAddr,
                                 const uint8_t      * aExtAddr);
void          rm_ftdf_update_csl_sample_time(rm_ftdf_instance_t * aInstance, uint32_t aCslSampleTime);
ftdf_status_t rm_ftdf_add_src_match_short_entry(rm_ftdf_instance_t * aInstance, uint16_t shortAddress,
                                                bool dataPending);
ftdf_status_t rm_ftdf_add_src_match_ext_entry(rm_ftdf_instance_t * aInstance, const uint8_t * aExtAddress);
ftdf_status_t rm_ftdf_clear_src_match_short_entry(rm_ftdf_instance_t * aInstance, uint16_t shortAddress);
ftdf_status_t rm_ftdf_clear_src_match_ext_entry(rm_ftdf_instance_t * aInstance, const uint8_t * aExtAddress);
ftdf_status_t rm_ftdf_energy_scan(rm_ftdf_instance_t * aInstance, uint8_t aScanChannel, uint16_t aScanDuration);
ftdf_status_t rm_ftdf_transmit(rm_ftdf_instance_t * aInstance, ftdf_radio_frame_t * txFrame);
ftdf_status_t rm_ftdf_receive_at(rm_ftdf_instance_t * aInstance, uint8_t aChannel, uint32_t aStart, uint32_t aDuration);
ftdf_status_t rm_ftdf_receive(rm_ftdf_instance_t * aInstance, uint8_t aChannel);
ftdf_status_t rm_ftdf_radio_sleep(rm_ftdf_instance_t * aInstance);
ftdf_status_t rm_ftdf_configure(ftdf_radio_config_t * config);
void          rm_ftdf_set_mac_key(rm_ftdf_instance_t   * ftdfInstance,
                                  uint8_t                aKeyIdMode,
                                  uint8_t                aKeyId,
                                  const ftdf_mac_key_t * aPrevKey,
                                  const ftdf_mac_key_t * aCurrKey,
                                  const ftdf_mac_key_t * aNextKey);
ftdf_status_t rm_ftdf_set_channel_target_power(rm_ftdf_instance_t * aInstance, uint8_t aChannel, int16_t aTargetPower);
uint32_t      rm_ftdf_radio_get_now(rm_ftdf_instance_t * aInstance);
void          rm_ftdf_radio_set_mac_frame_counter(rm_ftdf_instance_t * aInstance, uint32_t aMacFrameCounter);
void          rm_ftdf_get_radio_tx_pwr_limits(rm_ftdf_instance_t * aInstance, int8_t * aMaxTxPwr, int8_t * aMinTxPwr);
void          rm_ftdf_event_trace_init(void * instance, void * p_buffer, uint32_t buffer_size, uint8_t debug_level);
void          rm_ftdf_buffers_init(void * p_buffer);
void          rm_ftdf_cmd_de_init(void);
void          rm_ftdf_mailbox_rx_complete(const uint8_t * buf, uint16_t len);
void          rm_ftdf_energy_scan_done_isr(rm_ftdf_instance_t * p_ftdfInstance, int8_t aEnergyScanMaxRssi);
void          rm_ftdf_tx_done_isr(rm_ftdf_instance_t * p_ftdfInstance,
                                  ftdf_radio_frame_t * p_txFrame,
                                  ftdf_radio_frame_t * p_aAckFrame,
                                  ftdf_status_t        ftdfError);
void rm_ftdf_receive_done_isr(rm_ftdf_instance_t * p_ftdfInstance,
                              ftdf_radio_frame_t * p_rxFrame,
                              ftdf_status_t        ftdfError);
ftdf_status_t rm_ftdf_set_link_metrics(rm_ftdf_instance_t * ftdfInstance,
                                        uint8_t              link_metrics_flags,
                                        uint16_t             short_addr,
                                        const uint8_t * ext_addr);

#endif                                 /* RM_FTDF_API_FUNCTIONS_H */
