/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/*******************************************************************************************************************//**
 * @addtogroup RM_FTDF RM_FTDF API
 * @{
 **********************************************************************************************************************/

#ifndef RM_FTDF_H
#define RM_FTDF_H

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/
#include <stdint.h>
#include <stdbool.h>

#include "bsp_cmac.h"
#include "rm_ftdf_api_functions.h"
#include "rm_ftdf_api.h"

/* Common macro for FSP header files. There is also a corresponding FSP_FOOTER macro at the end of this file. */
FSP_HEADER

/**********************************************************************************************************************
 * Macro definitions
 *********************************************************************************************************************/

/**
 * Default number of CSMA backoffs
 */

/** @{ */
#define RM_FTDF_TX_CSMA_BACKOFF_DEFAULT       (4)

/** @} */

/**
 * Defines the range and the default CMAC channel.
 */
#define RM_FTDF_MINIMUM_CMAC_CHANNEL          (11U)
#define RM_FTDF_DEFAULT_CMAC_CHANNEL          (11U)
#define RM_FTDF_MAXIMUM_CMAC_CHANNEL          (26U)
#define RM_FTDF_INVALID_CMAC_CHANNEL          (255U)

/**
 * Defines the RX default sensitivity.
 */
#define RM_FTDF_DEFAULT_RX_SENSITIVITY_DBM    (-100)

/**
 * Defines the RX default duration.
 */
#define RM_FTDF_DEFAULT_RX_DURATION_US        (0)

/**
 * Use optimized memcpy/memset for ARM Cortex-M33
 */
#if defined(__GNUC__)
 #define memcpy                               fast_memcpy
 #define memset                               fast_memset
#endif

/** @} */

/* Bit0 (PDU Count) is reserved and currently not supported */
#define RM_FTDF_LINK_METRICS_FLAG_LQI          (1U << 1)
#define RM_FTDF_LINK_METRICS_FLAG_LINK_MARGIN  (1U << 2)
#define RM_FTDF_LINK_METRICS_FLAG_RSSI         (1U << 3)

/*********************************************************************************************************************
 * Typedef definitions
 *********************************************************************************************************************/

typedef enum
{
    RM_FTDF_STATE_IDLE = 0,
    RM_FTDF_STATE_TRANSMIT,
    RM_FTDF_STATE_RECEIVE,
    RM_FTDF_STATE_ED
} ftdf_state_t;

typedef struct st_ftdf_extended_cfg
{
    cmac_irq_ctx_t * p_cmac_irq_ctx;
    int8_t rssi_to_lqi_default_minimum;
    int8_t rssi_to_lqi_default_maximum;
    int8_t rssi_to_ed_default_minimum;
    int8_t rssi_to_ed_default_maximum;
    int8_t tx_power_default;
    ftdf_ieee_addr_t ieee_eui64_addr;
} ftdf_extended_cfg_t;

typedef struct st_ftdf_instance_ctrl
{
    uint32_t            opened;
    int8_t              tx_power_min;
    int8_t              tx_power_curr;
    int8_t              tx_power_max;
    bool                tx_power_user_set;
    ftdf_state_t        state;
    uint8_t             channel_num;
    uint8_t             page_num;
    bool                promiscuous_mode;
    ftdf_time_t         tx_ts;
    uint16_t            short_addr;
    ftdf_ieee_addr_t    long_addr;
    ftdf_ieee_addr_t    ieee_eui64_addr;
    int8_t              rssiToLqiThresholdMin;
    int8_t              rssiToLqiThresholdMax;
    int8_t              rssiToEDThresholdMin;
    int8_t              rssiToEDThresholdMax;
    ftdf_radio_config_t cfg;
    ftdf_callbacks_t    callbacks;
    const ftdf_cfg_t  * p_cfg;
} ftdf_instance_ctrl_t;

/**********************************************************************************************************************
 * Exported global variables
 **********************************************************************************************************************/

/** @cond INC_HEADER_DEFS_SEC */
/** Filled in Interface API structure for this Instance. */
extern const ftdf_api_t g_ftdf_on_ftdf;

/** @endcond */

/**********************************************************************************************************************
 * Public function prototypes
 **********************************************************************************************************************/

fsp_err_t RM_FTDF_Open(ftdf_ctrl_t * const p_api_ctrl, ftdf_cfg_t const * const ftdf_cfg);
fsp_err_t RM_FTDF_Close(ftdf_ctrl_t * const p_api_ctrl);
fsp_err_t RM_FTDF_CallbackSet(ftdf_ctrl_t * const p_api_ctrl, const ftdf_callbacks_t * p_callbacks);
fsp_err_t RM_FTDF_ChannelSet(ftdf_ctrl_t * const p_api_ctrl, uint8_t page, uint8_t channel);
fsp_err_t RM_FTDF_PromiscuousModeSet(ftdf_ctrl_t * const p_api_ctrl, bool promiscuousMode);
fsp_err_t RM_FTDF_PromiscuousModeGet(ftdf_ctrl_t * const p_api_ctrl, bool * p_promiscuousMode);
fsp_err_t RM_FTDF_MacAddressSet(ftdf_ctrl_t * const    p_api_ctrl,
                                ftdf_stack_id_t        stack_id,
                                const ftdf_ieee_addr_t mac_addr);
fsp_err_t RM_FTDF_MacAddressGet(ftdf_ctrl_t * const p_api_ctrl, ftdf_stack_id_t stack_id,
                                ftdf_ieee_addr_t out_mac_addr);
fsp_err_t RM_FTDF_PanIdSet(ftdf_ctrl_t * const p_api_ctrl, ftdf_stack_id_t stack_id, uint16_t pan_id);
fsp_err_t RM_FTDF_ShortAddressSet(ftdf_ctrl_t * const p_api_ctrl, ftdf_stack_id_t stack_id, uint16_t short_addr);
fsp_err_t RM_FTDF_ShortAddressGet(ftdf_ctrl_t * const p_api_ctrl, ftdf_stack_id_t stack_id, uint16_t * p_short_addr);
fsp_err_t RM_FTDF_LongAddressSet(ftdf_ctrl_t * const p_api_ctrl, ftdf_stack_id_t stack_id, const uint8_t * p_long_addr);
fsp_err_t RM_FTDF_LongAddressGet(ftdf_ctrl_t * const p_api_ctrl, ftdf_stack_id_t stack_id, uint8_t * p_long_addr);
fsp_err_t RM_FTDF_IeeeEui64Get(ftdf_ctrl_t * const p_api_ctrl, ftdf_stack_id_t stack_id, uint8_t * p_ieee_eui64);
fsp_err_t RM_FTDF_SourceMatchShortAddressAddWithPendingBitSet(ftdf_ctrl_t * const p_api_ctrl,
                                                              ftdf_stack_id_t     stack_id,
                                                              uint16_t            short_addr,
                                                              bool                pending_bit);
fsp_err_t RM_FTDF_SourceMatchShortAddressDelete(ftdf_ctrl_t * const p_api_ctrl,
                                                ftdf_stack_id_t     stack_id,
                                                uint16_t            short_addr);
fsp_err_t RM_FTDF_SourceMatchIeeeAddressAdd(ftdf_ctrl_t * const    p_api_ctrl,
                                            ftdf_stack_id_t        stack_id,
                                            const ftdf_ieee_addr_t mac_addr);
fsp_err_t RM_FTDF_SourceMatchIeeeAddressDelete(ftdf_ctrl_t * const    p_api_ctrl,
                                               ftdf_stack_id_t        stack_id,
                                               const ftdf_ieee_addr_t mac_addr);
fsp_err_t RM_FTDF_TxTimestampGet(ftdf_ctrl_t * const p_api_ctrl, ftdf_time_t * p_time_us);
fsp_err_t RM_FTDF_EDScanStart(ftdf_ctrl_t * const p_api_ctrl, uint16_t scan_duration_ms);
fsp_err_t RM_FTDF_RxOnSet(ftdf_ctrl_t * const p_api_ctrl);
fsp_err_t RM_FTDF_RxOffSet(ftdf_ctrl_t * const p_api_ctrl);
fsp_err_t RM_FTDF_RxStateGet(ftdf_ctrl_t * const p_api_ctrl, bool * p_rx_state);
fsp_err_t RM_FTDF_IdleStateGet(ftdf_ctrl_t * const p_api_ctrl, bool * p_idle_state);
fsp_err_t RM_FTDF_TxPowerSet(ftdf_ctrl_t * const p_api_ctrl, int8_t tx_power_dbm);
fsp_err_t RM_FTDF_TxPowerGet(ftdf_ctrl_t * const p_api_ctrl, int8_t * p_tx_power_dbm);
fsp_err_t RM_FTDF_FrameSend(ftdf_ctrl_t * const           p_api_ctrl,
                            const uint8_t               * p_frame_buffer,
                            uint8_t                       frame_len,
                            const ftdf_tx_frame_param_t * p_params);
fsp_err_t RM_FTDF_ReceiveAt(ftdf_ctrl_t * const p_api_ctrl, uint8_t channel, uint32_t start_us, uint32_t duration_us);
fsp_err_t RM_FTDF_IdleSet(ftdf_ctrl_t * const p_api_ctrl);
fsp_err_t RM_FTDF_InterruptsEnable(ftdf_ctrl_t * const p_api_ctrl);
fsp_err_t RM_FTDF_InterruptsDisable(ftdf_ctrl_t * const p_api_ctrl);
fsp_err_t RM_FTDF_AutoImmAckEnable(ftdf_ctrl_t * const p_api_ctrl);
fsp_err_t RM_FTDF_AutoImmAckDisable(ftdf_ctrl_t * const p_api_ctrl);
fsp_err_t RM_FTDF_AutoEnhAckEnable(ftdf_ctrl_t * const p_api_ctrl);
fsp_err_t RM_FTDF_AutoEnhAckDisable(ftdf_ctrl_t * const p_api_ctrl);
fsp_err_t RM_FTDF_EnhAckLinkMetricsConfig(ftdf_ctrl_t * const      p_api_ctrl,
                                          ftdf_link_metrics_cfg_t  link_metrics_config,
                                          uint16_t                 short_addr,
                                          const ftdf_ieee_addr_t   ext_addr);
fsp_err_t RM_FTDF_TimeUsNow32BitGet(ftdf_ctrl_t * const p_api_ctrl, uint32_t * p_time_us);
fsp_err_t RM_FTDF_TimeUsNow64BitGet(ftdf_ctrl_t * const p_api_ctrl, ftdf_time_t * p_time_us);
fsp_err_t RM_FTDF_MacKeySet(ftdf_ctrl_t * const p_api_ctrl,
                            uint8_t             key_mode,
                            uint8_t             key_id,
                            const uint8_t     * prev_key,
                            const uint8_t     * curr_key,
                            const uint8_t     * next_key);
fsp_err_t RM_FTDF_CslEnable(ftdf_ctrl_t * const    p_api_ctrl,
                            uint32_t               csl_period,
                            uint16_t               short_addr,
                            const ftdf_ieee_addr_t long_addr);
fsp_err_t RM_FTDF_CslSampleTimeUpdate(ftdf_ctrl_t * const p_api_ctrl, uint32_t csl_sample_time_us);
fsp_err_t RM_FTDF_MacFrameCounterSet(ftdf_ctrl_t * const p_api_ctrl, uint32_t mac_frame_counter);
fsp_err_t RM_FTDF_CcaConfig(ftdf_ctrl_t * const p_api_ctrl,
                            uint8_t             cca_mode,
                            uint16_t            cca_duration_us,
                            int8_t              cca_threshold_dbm);
fsp_err_t RM_FTDF_MinimumEnergyThresholdSet(ftdf_ctrl_t * const p_api_ctrl, int8_t energy_threshold_dbm);
fsp_err_t RM_FTDF_ReceiverSensitivityGet(ftdf_ctrl_t * const p_api_ctrl, int8_t * p_receiver_sensitivity_dbm);
fsp_err_t RM_FTDF_RxDurationSet(ftdf_ctrl_t * const p_api_ctrl, uint32_t rx_duration_us);

/** @} */

/*******************************************************************************************************************//**
 * @} (end addtogroup RM_FTDF)
 **********************************************************************************************************************/

/* Common macro for SSP header files. There is also a corresponding FSP_HEADER macro at the top of this file. */
FSP_FOOTER

#endif                                 /* RM_FTDF_H */
