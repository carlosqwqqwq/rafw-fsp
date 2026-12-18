/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#include "rm_ftdf.h"
#include "rm_ftdf_api_functions.h"
#include "bsp_cmac.h"

/* "FTDF" in ASCII, used to determine if ftdf is open. */
#define FTDF_OPEN                    (0x46544446ULL)

/* CMAC time overflows at 2^31 value */
#define CMAC_MAX_TIMESTAMP    (UINT32_MAX / 2)

/**
 * The macro for FTDF Logs
 */
#ifndef FTDF_LOG
 #define FTDF_LOG(...)
#endif

/**
 * Note: This is a workaround to allow FTDF API to be binded to a single FTDF instance. To be addressed in the future.
 */
static ftdf_instance_ctrl_t * context_instance;

void rm_ftdf_tx_done_isr (rm_ftdf_instance_t * p_ftdfInstance,
                          ftdf_radio_frame_t * p_txFrame,
                          ftdf_radio_frame_t * p_aAckFrame,
                          ftdf_status_t        ftdfError)
{
    (void) p_ftdfInstance;

    if ((NULL == p_txFrame) || (NULL == p_aAckFrame))
    {
        return;
    }

    if (FTDF_SUCCESS == ftdfError)
    {
        context_instance->tx_ts = p_txFrame->mInfo.mTxInfo.mTxScheduleTime;
    }

    if (NULL != context_instance->callbacks.tx_complete)
    {
        ftdf_tx_conf_t   tx_conf          = {0};
        ftdf_tx_status_t tx_status_mapped = RM_FTDF_TX_STATUS_OK;

        switch (ftdfError)
        {
            case FTDF_SUCCESS:
            {
                tx_status_mapped = RM_FTDF_TX_STATUS_OK;
                break;
            }

            case FTDF_ERROR_CHANNEL_ACCESS_FAILURE:
            {
                tx_status_mapped = RM_FTDF_TX_STATUS_CHANNEL_BUSY;
                break;
            }

            case FTDF_ERROR_NO_ACK:
            {
                tx_status_mapped = RM_FTDF_TX_STATUS_NO_ACK;
                break;
            }

            case FTDF_ERROR_ABORT:
            {
                tx_status_mapped = RM_FTDF_TX_STATUS_ABORT;
                break;
            }

            default:
            {
                tx_status_mapped = RM_FTDF_TX_STATUS_UNDEFINED;
                break;
            }
        }

        tx_conf.status        = tx_status_mapped;
        tx_conf.tx_timestamp  = p_txFrame->mInfo.mTxInfo.mTxScheduleTime;
        tx_conf.csma_backoffs = p_txFrame->mInfo.mTxInfo.mMaxCsmaBackoffs;

        if (NULL != p_aAckFrame)
        {
            tx_conf.p_ack_psdu       = p_aAckFrame->mPsdu;
            tx_conf.ack_psdu_length  = p_aAckFrame->mLength;
            tx_conf.ack_lqi          = p_aAckFrame->mInfo.mRxInfo.mLqi;
            tx_conf.ack_rssi         = p_aAckFrame->mInfo.mRxInfo.mRssi;
            tx_conf.ack_rx_timestamp = p_aAckFrame->mInfo.mRxInfo.mTimestamp;
        }

        context_instance->callbacks.tx_complete(&tx_conf);
    }

    if (RM_FTDF_INVALID_CMAC_CHANNEL == p_txFrame->mInfo.mTxInfo.mRxChannelAfterTxDone)
    {
        context_instance->state = RM_FTDF_STATE_IDLE;
    }
    else
    {
        context_instance->state = RM_FTDF_STATE_RECEIVE;
    }
}

/*
 * Convert RSSI int8 to uin8 representation:
 * 0; if RSSI < trMin
 * 255; if RSSI > trMax
 * 255 * (RSSI - trMin) / (trMax - trMin) otherwise
 */
static uint8_t rm_ftdf_rssi_to_uint8 (int8_t rssi, int8_t trMin, int8_t trMax)
{
    uint32_t res;

    if (rssi < trMin)
    {
        res = 0;
    }
    else if (rssi > trMax)
    {
        res = 255;
    }
    else
    {
        res = 255U * (uint32_t) (rssi - trMin) / (uint32_t) (trMax - trMin);
    }

    return (uint8_t) res;
}

static void rm_ftdf_log_mac_address (const ftdf_ieee_addr_t mac_address)
{
    if (NULL == mac_address)
    {
        return;
    }

    static char mac_address_buffer[128];

    char * p_mac_address_str_pos = mac_address_buffer + sprintf(mac_address_buffer, "mac_addr:");

    for (int mac_address_index = 7; mac_address_index > 0; mac_address_index--)
    {
        p_mac_address_str_pos = p_mac_address_str_pos +
                                sprintf(p_mac_address_str_pos, "%02hx:", mac_address[mac_address_index]);
    }

    sprintf(p_mac_address_str_pos, "%02hx\n\r", mac_address[0]);

    FTDF_LOG("%s", mac_address_buffer);
}

static void rm_ftdf_set_pb_mode (ftdf_instance_ctrl_t * p_ftdfInstance, ftdf_stack_id_t stack_id)
{
    uint8_t fpgm_mod_val = p_ftdfInstance->cfg.framePendingGenMode;

    if (RM_FTDF_STACK_ID_ZB == stack_id)
    {
        fpgm_mod_val = 0x1;
    }
    else if (RM_FTDF_STACK_ID_OT == stack_id)
    {
        fpgm_mod_val = 0x2;
    }
    else if (RM_FTDF_STACK_ID_UNDEFINED == stack_id)
    {
        fpgm_mod_val = 0x0;
    }
    else
    {
        /* Ignore invalid stack ID */
    }

    if (fpgm_mod_val != p_ftdfInstance->cfg.framePendingGenMode)
    {
        p_ftdfInstance->cfg.framePendingGenMode = fpgm_mod_val;
        rm_ftdf_configure(&(p_ftdfInstance->cfg));
    }
}

void rm_ftdf_receive_done_isr (rm_ftdf_instance_t * p_ftdfInstance,
                               ftdf_radio_frame_t * p_rxFrame,
                               ftdf_status_t        ftdfError)
{
    (void) p_ftdfInstance;

    if (NULL == p_rxFrame)
    {
        return;
    }

    if (NULL != context_instance->callbacks.rx_complete)
    {
        if (FTDF_SUCCESS == ftdfError)
        {
            ftdf_rx_frame_param_t params = {0};

            params.lqi = rm_ftdf_rssi_to_uint8(p_rxFrame->mInfo.mRxInfo.mRssi,
                                               context_instance->rssiToLqiThresholdMin,
                                               context_instance->rssiToLqiThresholdMax);
            params.rssi           = p_rxFrame->mInfo.mRxInfo.mRssi;
            params.rx_timestamp   = p_rxFrame->mInfo.mRxInfo.mTimestamp;
            params.secure_enh_ack = p_rxFrame->mInfo.mRxInfo.mAckedWithSecEnhAck;
            params.pending_bit    = p_rxFrame->mInfo.mRxInfo.mAckedWithFramePending;
            params.ack_frame_ctr  = p_rxFrame->mInfo.mRxInfo.mAckFrameCounter;
            params.ack_key_id     = p_rxFrame->mInfo.mRxInfo.mAckKeyId;
            params.channel        = p_rxFrame->mChannel;

            context_instance->callbacks.rx_complete((uint8_t *) p_rxFrame->mPsdu,
                                                    p_rxFrame->mLength,
                                                    &params,
                                                    RM_FTDF_RX_STATUS_OK);
        }
        else
        {
            context_instance->callbacks.rx_complete(NULL, 0, NULL, RM_FTDF_RX_STATUS_FAIL);
        }
    }
}

void rm_ftdf_energy_scan_done_isr (rm_ftdf_instance_t * p_ftdfInstance, int8_t aEnergyScanMaxRssi)
{
    (void) p_ftdfInstance;

    if (NULL != context_instance->callbacks.ed_scan_complete)
    {
        context_instance->callbacks.ed_scan_complete(FSP_SUCCESS,
                                                     aEnergyScanMaxRssi,
                                                     rm_ftdf_rssi_to_uint8(aEnergyScanMaxRssi,
                                                                           context_instance->rssiToEDThresholdMin,
                                                                           context_instance->rssiToEDThresholdMax));
    }

    context_instance->state = RM_FTDF_STATE_IDLE;
}

static uint32_t plat_time_to_CMAC_time (uint32_t plat_time)
{
    return plat_time & CMAC_MAX_TIMESTAMP;
}

/* TX power is stored per channel in the CMAC, so the user's value has to be sent for every channel that gets used */
static fsp_err_t rm_ftdf_tx_power_apply (ftdf_instance_ctrl_t * p_ctrl, uint8_t channel)
{
    if (p_ctrl->tx_power_user_set)
    {
        FSP_ERROR_RETURN(FTDF_SUCCESS ==
                         rm_ftdf_set_channel_target_power(p_ctrl, channel, 100 * ((int16_t) p_ctrl->tx_power_curr)),
                         FSP_ERR_INVALID_STATE);
    }

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Initialize the FTDF API control block, callbacks, and CMAC-specific context
 *
 * @param[in] p_api_ctrl Pointer to the FTDF API control block
 * @param[in] ftdf_cfg   Pointer to the FTDF interface configuration
 *
 * @retval FSP_SUCCESS The operation completed successfully
 **********************************************************************************************************************/
fsp_err_t RM_FTDF_Open (ftdf_ctrl_t * const p_api_ctrl, ftdf_cfg_t const * const ftdf_cfg)
{
    FSP_ASSERT(NULL != p_api_ctrl);
    FSP_ASSERT(NULL != ftdf_cfg);
    FSP_ASSERT(NULL != ftdf_cfg->p_extend);

    ftdf_instance_ctrl_t * p_ctrl = (ftdf_instance_ctrl_t *) p_api_ctrl;
    FSP_ERROR_RETURN(FTDF_OPEN != p_ctrl->opened, FSP_ERR_ALREADY_OPEN);

    FTDF_LOG(">> RM_FTDF_Open\n\r");

    p_ctrl->p_cfg     = ftdf_cfg;
    p_ctrl->callbacks = ftdf_cfg->callbacks;
    context_instance  = p_ctrl;

    fsp_err_t err = rm_ftdf_init();

    if(err == FSP_ERR_NOT_INITIALIZED)
    {
        FTDF_LOG(">> CMAC is not active or has not been correctly initialized\r\n");
    }

    FSP_ERROR_RETURN(FSP_SUCCESS == err, err);

    p_ctrl->tx_power_min     = 0;
    p_ctrl->tx_power_curr    = 0;
    p_ctrl->tx_power_max     = 0;
    p_ctrl->state            = RM_FTDF_STATE_IDLE;
    p_ctrl->channel_num      = 0U;
    p_ctrl->page_num         = 0U;
    p_ctrl->promiscuous_mode = false;
    p_ctrl->tx_ts            = 0U;
    p_ctrl->short_addr       = 0U;
    p_ctrl->tx_power_user_set = false;
    memset(p_ctrl->long_addr, 0, sizeof(p_ctrl->long_addr));

    ftdf_extended_cfg_t * p_ext = (ftdf_extended_cfg_t *) p_ctrl->p_cfg->p_extend;
    p_ctrl->rssiToLqiThresholdMin = p_ext->rssi_to_lqi_default_minimum;
    p_ctrl->rssiToLqiThresholdMax = p_ext->rssi_to_lqi_default_maximum;
    p_ctrl->rssiToEDThresholdMin  = p_ext->rssi_to_ed_default_minimum;
    p_ctrl->rssiToEDThresholdMax  = p_ext->rssi_to_ed_default_maximum;
    memcpy(p_ctrl->ieee_eui64_addr, p_ext->ieee_eui64_addr, sizeof(p_ctrl->ieee_eui64_addr));
    memset(&p_ctrl->cfg, 0, sizeof(p_ctrl->cfg));

    p_ctrl->cfg.rxRadioDuration  = RM_FTDF_DEFAULT_RX_DURATION_US;
    p_ctrl->cfg.rxSensitivityDbm = RM_FTDF_DEFAULT_RX_SENSITIVITY_DBM;

    rm_ftdf_configure(&(p_ctrl->cfg));

    /* Initialize Transmission Power Value and limits*/
    p_ctrl->tx_power_curr = p_ext->tx_power_default;

    p_ctrl->opened = FTDF_OPEN;
    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * De-initialize the radio API
 *
 * @param[in] p_api_ctrl Pointer to the FTDF API control block
 *
 * @retval FSP_SUCCESS The operation completed successfully
 **********************************************************************************************************************/
fsp_err_t RM_FTDF_Close (ftdf_ctrl_t * const p_api_ctrl)
{
    FSP_ASSERT(NULL != p_api_ctrl);

    ftdf_instance_ctrl_t * p_ctrl = (ftdf_instance_ctrl_t *) p_api_ctrl;
    FSP_ERROR_RETURN(FTDF_OPEN == p_ctrl->opened, FSP_ERR_NOT_OPEN);

    FTDF_LOG(">> RM_FTDF_Close\n\r");

    rm_ftdf_cmd_de_init();

    bsp_cmac_stop();

    p_ctrl->opened = 0U;
    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Update FTDF callbacks at runtime
 *
 * @param[in] p_api_ctrl  Pointer to the FTDF API control block
 * @param[in] p_callbacks Pointer to the FTDF callback table
 *
 * @retval FSP_SUCCESS The operation completed successfully
 **********************************************************************************************************************/
fsp_err_t RM_FTDF_CallbackSet (ftdf_ctrl_t * const p_api_ctrl, const ftdf_callbacks_t * p_callbacks)
{
    FSP_ASSERT(NULL != p_api_ctrl);
    FSP_ASSERT(NULL != p_callbacks);

    ftdf_instance_ctrl_t * p_ctrl = (ftdf_instance_ctrl_t *) p_api_ctrl;
    FSP_ERROR_RETURN(FTDF_OPEN == p_ctrl->opened, FSP_ERR_NOT_OPEN);

    FTDF_LOG(">> RM_FTDF_CallbackSet\n\r");
    FTDF_LOG("p_callbacks: %p\n\r", p_callbacks);

    p_ctrl->callbacks = *p_callbacks;

    return FSP_SUCCESS;
}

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
fsp_err_t RM_FTDF_ChannelSet (ftdf_ctrl_t * const p_api_ctrl, uint8_t page, uint8_t channel)
{
    FSP_ASSERT(NULL != p_api_ctrl);

    ftdf_instance_ctrl_t * p_ctrl = (ftdf_instance_ctrl_t *) p_api_ctrl;
    FSP_ERROR_RETURN(FTDF_OPEN == p_ctrl->opened, FSP_ERR_NOT_OPEN);

    FTDF_LOG(">> RM_FTDF_ChannelSet\n\r");
    FTDF_LOG("channel: %d\n\r", channel);

    if ((channel < RM_FTDF_MINIMUM_CMAC_CHANNEL) ||
        (channel > RM_FTDF_MAXIMUM_CMAC_CHANNEL))
    {
        FSP_RETURN(FSP_ERR_INVALID_CHANNEL);
    }

    bool channel_was_changed = p_ctrl->channel_num != channel || p_ctrl->page_num != page;

    p_ctrl->channel_num = channel;
    p_ctrl->page_num    = page;

    if (channel_was_changed)
    {
        FSP_ERROR_RETURN(FSP_SUCCESS == rm_ftdf_tx_power_apply(p_ctrl, channel), FSP_ERR_INVALID_STATE);
    }

    if ((RM_FTDF_STATE_RECEIVE == p_ctrl->state) && channel_was_changed)
    {
        FSP_ERROR_RETURN(FTDF_SUCCESS == rm_ftdf_radio_sleep(p_api_ctrl), FSP_ERR_INVALID_STATE);

        fsp_err_t ret = RM_FTDF_RxOnSet(p_ctrl);
        FSP_ERROR_RETURN(FSP_SUCCESS == ret, ret);
    }

    return FSP_SUCCESS;
}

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
fsp_err_t RM_FTDF_PromiscuousModeSet (ftdf_ctrl_t * const p_api_ctrl, bool promiscuousMode)
{
    FSP_ASSERT(NULL != p_api_ctrl);

    ftdf_instance_ctrl_t * p_ctrl = (ftdf_instance_ctrl_t *) p_api_ctrl;
    FSP_ERROR_RETURN(FTDF_OPEN == p_ctrl->opened, FSP_ERR_NOT_OPEN);

    FTDF_LOG(">> RM_FTDF_PromiscuousModeSet\n\r");

    FTDF_LOG("mode: %d\n\r", promiscuousMode);

    rm_ftdf_set_promiscuous_mode(p_api_ctrl, promiscuousMode);

    p_ctrl->promiscuous_mode = promiscuousMode;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Get the current promiscuous mode setting
 *
 * @param[in]  p_api_ctrl        Pointer to the FTDF API control block
 * @param[out] p_promiscuousMode `true` if promiscuous mode is enabled, `false` otherwise
 *
 * @retval FSP_SUCCESS The operation completed successfully
 **********************************************************************************************************************/
fsp_err_t RM_FTDF_PromiscuousModeGet (ftdf_ctrl_t * const p_api_ctrl, bool * p_promiscuousMode)
{
    FSP_ASSERT(NULL != p_api_ctrl);
    FSP_ASSERT(NULL != p_promiscuousMode);

    ftdf_instance_ctrl_t * p_ctrl = (ftdf_instance_ctrl_t *) p_api_ctrl;
    FSP_ERROR_RETURN(FTDF_OPEN == p_ctrl->opened, FSP_ERR_NOT_OPEN);

    FTDF_LOG(">> RM_FTDF_PromiscuousModeGet\n\r");

    *p_promiscuousMode = p_ctrl->promiscuous_mode;

    return FSP_SUCCESS;
}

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
fsp_err_t RM_FTDF_MacAddressSet (ftdf_ctrl_t * const p_api_ctrl, ftdf_stack_id_t stack_id, const ftdf_ieee_addr_t mac_addr)
{
    FSP_ASSERT(NULL != p_api_ctrl);
    FSP_ASSERT(NULL != mac_addr);
    FSP_PARAMETER_NOT_USED(stack_id);

    ftdf_instance_ctrl_t * p_ctrl = (ftdf_instance_ctrl_t *) p_api_ctrl;
    FSP_ERROR_RETURN(FTDF_OPEN == p_ctrl->opened, FSP_ERR_NOT_OPEN);

    FTDF_LOG(">> RM_FTDF_MacAddressSet\n\r");

    rm_ftdf_log_mac_address(mac_addr);

    rm_ftdf_set_long_address(p_api_ctrl, (uint8_t *) mac_addr);

    return FSP_SUCCESS;
}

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
fsp_err_t RM_FTDF_MacAddressGet (ftdf_ctrl_t * const p_api_ctrl, ftdf_stack_id_t stack_id, ftdf_ieee_addr_t out_mac_addr)
{
    FSP_ASSERT(NULL != p_api_ctrl);
    FSP_ASSERT(NULL != out_mac_addr);
    FSP_PARAMETER_NOT_USED(stack_id);

    ftdf_instance_ctrl_t * p_ctrl = (ftdf_instance_ctrl_t *) p_api_ctrl;
    FSP_ERROR_RETURN(FTDF_OPEN == p_ctrl->opened, FSP_ERR_NOT_OPEN);

    FTDF_LOG(">> RM_FTDF_MacAddressGet\n\r");

    rm_ftdf_get_ieee_eui64(p_api_ctrl, out_mac_addr);

    return FSP_SUCCESS;
}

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
fsp_err_t RM_FTDF_PanIdSet (ftdf_ctrl_t * const p_api_ctrl, ftdf_stack_id_t stack_id, uint16_t pan_id)
{
    FSP_ASSERT(NULL != p_api_ctrl);
    FSP_PARAMETER_NOT_USED(stack_id);

    ftdf_instance_ctrl_t * p_ctrl = (ftdf_instance_ctrl_t *) p_api_ctrl;
    FSP_ERROR_RETURN(FTDF_OPEN == p_ctrl->opened, FSP_ERR_NOT_OPEN);

    FTDF_LOG(">> RM_FTDF_PanIdSet\n\r");

    rm_ftdf_set_pan_id(p_api_ctrl, pan_id);

    return FSP_SUCCESS;
}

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
fsp_err_t RM_FTDF_ShortAddressSet (ftdf_ctrl_t * const p_api_ctrl, ftdf_stack_id_t stack_id, uint16_t short_addr)
{
    FSP_ASSERT(NULL != p_api_ctrl);
    FSP_PARAMETER_NOT_USED(stack_id);

    ftdf_instance_ctrl_t * p_ctrl = (ftdf_instance_ctrl_t *) p_api_ctrl;
    FSP_ERROR_RETURN(FTDF_OPEN == p_ctrl->opened, FSP_ERR_NOT_OPEN);

    FTDF_LOG(">> RM_FTDF_ShortAddressSet\n\r");

    FTDF_LOG("short_addr: 0x%04x\n\r", short_addr);

    rm_ftdf_set_short_address(p_api_ctrl, short_addr);
    p_ctrl->short_addr = short_addr;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Get the local short address used for incoming packet filtering
 *
 * The address can be set by @see RM_FTDF_ShortAddressSet()
 *
 * @param[in]  p_api_ctrl   Pointer to the FTDF API control block
 * @param[in]  stack_id     Stack id, @see rm_ftdf_stack_id_t
 * @param[out] p_short_addr Buffer to receive the short address
 *
 * @retval FSP_SUCCESS The operation completed successfully
 **********************************************************************************************************************/
fsp_err_t RM_FTDF_ShortAddressGet (ftdf_ctrl_t * const p_api_ctrl, ftdf_stack_id_t stack_id, uint16_t * p_short_addr)
{
    FSP_ASSERT(NULL != p_api_ctrl);
    FSP_ASSERT(NULL != p_short_addr);
    FSP_PARAMETER_NOT_USED(stack_id);

    ftdf_instance_ctrl_t * p_ctrl = (ftdf_instance_ctrl_t *) p_api_ctrl;
    FSP_ERROR_RETURN(FTDF_OPEN == p_ctrl->opened, FSP_ERR_NOT_OPEN);

    FTDF_LOG(">> RM_FTDF_ShortAddressGet\n\r");

    *p_short_addr = p_ctrl->short_addr;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Set the local long address used for incoming packet filtering
 *
 * Setting the long address to all `0xFF` disables filtering by long address
 *
 * @param[in] p_api_ctrl  Pointer to the FTDF API control block
 * @param[in] stack_id    Stack id, @see rm_ftdf_stack_id_t
 * @param[in] p_long_addr Pointer to the long address to set
 *
 * @retval FSP_SUCCESS The operation completed successfully
 **********************************************************************************************************************/
fsp_err_t RM_FTDF_LongAddressSet (ftdf_ctrl_t * const p_api_ctrl, ftdf_stack_id_t stack_id, const uint8_t * p_long_addr)
{
    FSP_ASSERT(NULL != p_api_ctrl);
    FSP_ASSERT(NULL != p_long_addr);
    FSP_PARAMETER_NOT_USED(stack_id);

    ftdf_instance_ctrl_t * p_ctrl = (ftdf_instance_ctrl_t *) p_api_ctrl;
    FSP_ERROR_RETURN(FTDF_OPEN == p_ctrl->opened, FSP_ERR_NOT_OPEN);

    FTDF_LOG(">> RM_FTDF_LongAddressSet\n\r");

    rm_ftdf_set_long_address(p_api_ctrl, p_long_addr);
    memcpy(p_ctrl->long_addr, p_long_addr, LONG_ADDR_LEN);

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Get the local long address used for incoming packet filtering
 *
 * The address can be set by @see RM_FTDF_LongAddressSet()
 *
 * @param[in]  p_api_ctrl  Pointer to the FTDF API control block
 * @param[in]  stack_id    Stack id, @see rm_ftdf_stack_id_t
 * @param[out] p_long_addr Buffer to receive the long address.
 *
 * @retval FSP_SUCCESS The operation completed successfully
 **********************************************************************************************************************/
fsp_err_t RM_FTDF_LongAddressGet (ftdf_ctrl_t * const p_api_ctrl, ftdf_stack_id_t stack_id, uint8_t * p_long_addr)
{
    FSP_ASSERT(NULL != p_api_ctrl);
    FSP_ASSERT(NULL != p_long_addr);
    FSP_PARAMETER_NOT_USED(stack_id);

    ftdf_instance_ctrl_t * p_ctrl = (ftdf_instance_ctrl_t *) p_api_ctrl;
    FSP_ERROR_RETURN(FTDF_OPEN == p_ctrl->opened, FSP_ERR_NOT_OPEN);

    FTDF_LOG(">> RM_FTDF_LongAddressGet\n\r");

    memcpy(p_long_addr, p_ctrl->long_addr, LONG_ADDR_LEN);

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Get the factory-assigned IEEE EUI-64 for the SoC
 *
 * @param[in]  p_api_ctrl   Pointer to the FTDF API control block
 * @param[in]  stack_id     Stack id, @see rm_ftdf_stack_id_t
 * @param[out] p_ieee_eui64 Buffer to receive the IEEE EUI-64 value
 *
 * @retval FSP_SUCCESS The operation completed successfully
 **********************************************************************************************************************/
fsp_err_t RM_FTDF_IeeeEui64Get (ftdf_ctrl_t * const p_api_ctrl, ftdf_stack_id_t stack_id, uint8_t * p_ieee_eui64)
{
    FSP_ASSERT(NULL != p_api_ctrl);
    FSP_ASSERT(NULL != p_ieee_eui64);
    FSP_PARAMETER_NOT_USED(stack_id);

    ftdf_instance_ctrl_t * p_ctrl = (ftdf_instance_ctrl_t *) p_api_ctrl;
    FSP_ERROR_RETURN(FTDF_OPEN == p_ctrl->opened, FSP_ERR_NOT_OPEN);

    FTDF_LOG(">> RM_FTDF_IeeeEui64Get\n\r");

    /* Temporary workaround - provide the application-configured EUI-64 address
     * instead of getting factory-assigned SoC IEEE EUI-64.
     * To get factory-assigned EUI-64, use: rm_ftdf_get_ieee_eui64(p_api_ctrl, p_ieee_eui64); */
    memcpy(p_ieee_eui64, p_ctrl->ieee_eui64_addr, sizeof(p_ctrl->ieee_eui64_addr));

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Add device short address into the source matching table and set its pending bit state
 *
 * @param[in] p_api_ctrl  Pointer to the FTDF API control block
 * @param[in] stack_id    Stack id, @see rm_ftdf_stack_id_t used to set the pending bit mode
 * @param[in] short_addr  Short address is a key value for the source matching table
 * @param[in] pending_bit `true` to set the pending bit when a source matching address is found in thread mode
 *
 * @retval FSP_SUCCESS           The operation completed successfully
 * @retval FSP_ERR_INVALID_STATE The radio is not in a valid state
 **********************************************************************************************************************/
fsp_err_t RM_FTDF_SourceMatchShortAddressAddWithPendingBitSet (ftdf_ctrl_t   * p_api_ctrl,
                                                               ftdf_stack_id_t stack_id,
                                                               uint16_t        short_addr,
                                                               bool            pending_bit)
{
    FSP_ASSERT(NULL != p_api_ctrl);

    ftdf_instance_ctrl_t * p_ctrl = (ftdf_instance_ctrl_t *) p_api_ctrl;
    FSP_ERROR_RETURN(FTDF_OPEN == p_ctrl->opened, FSP_ERR_NOT_OPEN);

    FTDF_LOG(">> RM_FTDF_SourceMatchShortAddressAddWithPendingBitSet\r\n");

    rm_ftdf_set_pb_mode(p_ctrl, stack_id);

    FSP_ERROR_RETURN(FTDF_SUCCESS == rm_ftdf_add_src_match_short_entry(p_api_ctrl, short_addr, pending_bit),
                     FSP_ERR_INVALID_STATE);

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Remove device short address from the source matching table
 *
 * @param[in] p_api_ctrl Pointer to the FTDF API control block
 * @param[in] stack_id   Stack id, @see rm_ftdf_stack_id_t used to specify the pending bit mode
 * @param[in] short_addr Short address is a key value for the source matching table
 *
 * @retval FSP_SUCCESS           The operation completed successfully
 * @retval FSP_ERR_INVALID_STATE The radio is not in a valid state
 **********************************************************************************************************************/
fsp_err_t RM_FTDF_SourceMatchShortAddressDelete (ftdf_ctrl_t * const p_api_ctrl, ftdf_stack_id_t stack_id,
                                                 uint16_t short_addr)
{
    FSP_ASSERT(NULL != p_api_ctrl);
    FSP_PARAMETER_NOT_USED(stack_id);

    ftdf_instance_ctrl_t * p_ctrl = (ftdf_instance_ctrl_t *) p_api_ctrl;
    FSP_ERROR_RETURN(FTDF_OPEN == p_ctrl->opened, FSP_ERR_NOT_OPEN);

    FTDF_LOG(">> RM_FTDF_SourceMatchShortAddressDelete\n\r");

    FSP_ERROR_RETURN(FTDF_SUCCESS == rm_ftdf_clear_src_match_short_entry(p_api_ctrl, short_addr),
                     FSP_ERR_INVALID_STATE);

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Add a long address to the source matching table
 *
 * @param[in] p_api_ctrl Pointer to the FTDF API control block
 * @param[in] stack_id   Stack id, @see rm_ftdf_stack_id_t used to set the pending bit mode
 * @param[in] mac_addr   Long address is a key for the source matching table
 *
 * @retval FSP_SUCCESS           The operation completed successfully
 * @retval FSP_ERR_INVALID_STATE The radio is not in a valid state
 **********************************************************************************************************************/
fsp_err_t RM_FTDF_SourceMatchIeeeAddressAdd (ftdf_ctrl_t          * p_api_ctrl,
                                             ftdf_stack_id_t        stack_id,
                                             const ftdf_ieee_addr_t mac_addr)
{
    FSP_ASSERT(NULL != p_api_ctrl);
    FSP_ASSERT(NULL != mac_addr);

    ftdf_instance_ctrl_t * p_ctrl = (ftdf_instance_ctrl_t *) p_api_ctrl;
    FSP_ERROR_RETURN(FTDF_OPEN == p_ctrl->opened, FSP_ERR_NOT_OPEN);

    FTDF_LOG(">> RM_FTDF_SourceMatchIeeeAddressAdd\n\r");

    rm_ftdf_log_mac_address(mac_addr);

    rm_ftdf_set_pb_mode(p_ctrl, stack_id);

    FSP_ERROR_RETURN(FTDF_SUCCESS == rm_ftdf_add_src_match_ext_entry(p_api_ctrl, (uint8_t *) mac_addr),
                     FSP_ERR_INVALID_STATE);

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Remove a long address from the source matching table
 *
 * @param[in] p_api_ctrl Pointer to the FTDF API control block
 * @param[in] stack_id   Stack id, @see rm_ftdf_stack_id_t used to set the pending bit mode
 * @param[in] mac_addr   Long address is a key for the source matching table
 *
 * @retval FSP_SUCCESS           The operation completed successfully
 * @retval FSP_ERR_INVALID_STATE The radio is not in a valid state
 **********************************************************************************************************************/
fsp_err_t RM_FTDF_SourceMatchIeeeAddressDelete (ftdf_ctrl_t          * p_api_ctrl,
                                                ftdf_stack_id_t        stack_id,
                                                const ftdf_ieee_addr_t mac_addr)
{
    FSP_ASSERT(NULL != p_api_ctrl);
    FSP_ASSERT(NULL != mac_addr);
    FSP_PARAMETER_NOT_USED(stack_id);

    ftdf_instance_ctrl_t * p_ctrl = (ftdf_instance_ctrl_t *) p_api_ctrl;
    FSP_ERROR_RETURN(FTDF_OPEN == p_ctrl->opened, FSP_ERR_NOT_OPEN);

    FTDF_LOG(">> RM_FTDF_SourceMatchIeeeAddressDelete\n\r");

    rm_ftdf_log_mac_address(mac_addr);

    FSP_ERROR_RETURN(FTDF_SUCCESS == rm_ftdf_clear_src_match_ext_entry(p_api_ctrl, (uint8_t *) mac_addr),
                     FSP_ERR_INVALID_STATE);

    return FSP_SUCCESS;
}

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
fsp_err_t RM_FTDF_TxTimestampGet (ftdf_ctrl_t * const p_api_ctrl, ftdf_time_t * p_time_us)
{
    FSP_ASSERT(NULL != p_api_ctrl);
    FSP_ASSERT(NULL != p_time_us);

    ftdf_instance_ctrl_t * p_ctrl = (ftdf_instance_ctrl_t *) p_api_ctrl;
    FSP_ERROR_RETURN(FTDF_OPEN == p_ctrl->opened, FSP_ERR_NOT_OPEN);

    FTDF_LOG(">> RM_FTDF_TxTimestampGet\n\r");

    *p_time_us = p_ctrl->tx_ts;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Start an ED scan on the current channel
 *
 * @param[in] p_api_ctrl       Pointer to the FTDF API control block
 * @param[in] scan_duration_ms ED scan duration in milliseconds
 *
 * @retval FSP_SUCCESS           The operation completed successfully
 * @retval FSP_ERR_INVALID_STATE The radio is not in a valid state
 **********************************************************************************************************************/
fsp_err_t RM_FTDF_EDScanStart (ftdf_ctrl_t * const p_api_ctrl, uint16_t scan_duration_ms)
{
    FSP_ASSERT(NULL != p_api_ctrl);

    ftdf_instance_ctrl_t * p_ctrl = (ftdf_instance_ctrl_t *) p_api_ctrl;
    FSP_ERROR_RETURN(FTDF_OPEN == p_ctrl->opened, FSP_ERR_NOT_OPEN);

    FTDF_LOG(">> RM_FTDF_EDScanStart\n\r");

    FTDF_LOG("scan_duration_ms: %u\n\r", scan_duration_ms);

    fsp_err_t              ret    = RM_FTDF_RxOffSet(p_api_ctrl);
    FSP_ERROR_RETURN(FSP_SUCCESS == ret, ret);
    FSP_ERROR_RETURN(FTDF_SUCCESS == rm_ftdf_energy_scan(p_api_ctrl, p_ctrl->channel_num, scan_duration_ms),
                     FSP_ERR_INVALID_STATE);

    p_ctrl->state = RM_FTDF_STATE_ED;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Turn on background RX on the current channel
 *
 * @param[in] p_api_ctrl Pointer to the FTDF API control block
 *
 * @retval FSP_SUCCESS           The operation completed successfully
 * @retval FSP_ERR_INVALID_STATE The radio is not in a valid state
 * @retval FSP_ERR_IN_USE        The radio is busy
 **********************************************************************************************************************/
fsp_err_t RM_FTDF_RxOnSet (ftdf_ctrl_t * const p_api_ctrl)
{
    FSP_ASSERT(NULL != p_api_ctrl);

    ftdf_instance_ctrl_t * p_ctrl = (ftdf_instance_ctrl_t *) p_api_ctrl;
    FSP_ERROR_RETURN(FTDF_OPEN == p_ctrl->opened, FSP_ERR_NOT_OPEN);

    FTDF_LOG(">> RM_FTDF_RxOnSet\n\r");

    ftdf_state_t  state    = p_ctrl->state;
    ftdf_status_t ftdf_sts = FTDF_SUCCESS;

    FSP_ERROR_RETURN(RM_FTDF_STATE_TRANSMIT != p_ctrl->state, FSP_ERR_IN_USE);

    ftdf_sts = rm_ftdf_receive(p_api_ctrl, p_ctrl->channel_num);
    state    = RM_FTDF_STATE_RECEIVE;

    FSP_ERROR_RETURN(FTDF_SUCCESS == ftdf_sts, FSP_ERR_INVALID_STATE);

    if (state != p_ctrl->state)
    {
        p_ctrl->state = state;
    }

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Turn off background RX on the current channel
 *
 * @param[in] p_api_ctrl Pointer to the FTDF API control block
 *
 * @retval FSP_SUCCESS           The operation completed successfully
 * @retval FSP_ERR_INVALID_STATE The radio is not in a valid state
 **********************************************************************************************************************/
fsp_err_t RM_FTDF_RxOffSet (ftdf_ctrl_t * const p_api_ctrl)
{
    FSP_ASSERT(NULL != p_api_ctrl);

    ftdf_instance_ctrl_t * p_ctrl = (ftdf_instance_ctrl_t *) p_api_ctrl;
    FSP_ERROR_RETURN(FTDF_OPEN == p_ctrl->opened, FSP_ERR_NOT_OPEN);

    FTDF_LOG(">> RM_FTDF_RxOffSet\n\r");

    ftdf_state_t           state    = p_ctrl->state;
    ftdf_status_t          ftdf_sts = FTDF_SUCCESS;

    if (RM_FTDF_STATE_RECEIVE <= p_ctrl->state)
    {
        ftdf_sts = rm_ftdf_radio_sleep(p_api_ctrl);
        state    = RM_FTDF_STATE_IDLE;
    }

    FSP_ERROR_RETURN(FTDF_SUCCESS == ftdf_sts, FSP_ERR_INVALID_STATE);

    if (state != p_ctrl->state)
    {
        p_ctrl->state = state;
    }

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Get the current background RX state
 *
 * @param[in]  p_api_ctrl Pointer to the FTDF API control block
 * @param[out] p_rx_state `true` if background RX is enabled, `false` otherwise
 *
 * @retval FSP_SUCCESS The operation completed successfully
 **********************************************************************************************************************/
fsp_err_t RM_FTDF_RxStateGet (ftdf_ctrl_t * const p_api_ctrl, bool * p_rx_state)
{
    FSP_ASSERT(NULL != p_api_ctrl);
    FSP_ASSERT(NULL != p_rx_state);

    ftdf_instance_ctrl_t * p_ctrl = (ftdf_instance_ctrl_t *) p_api_ctrl;
    FSP_ERROR_RETURN(FTDF_OPEN == p_ctrl->opened, FSP_ERR_NOT_OPEN);

    FTDF_LOG(">> RM_FTDF_RxStateGet\n\r");

    if ((RM_FTDF_STATE_RECEIVE == p_ctrl->state) ||
        (RM_FTDF_STATE_ED == p_ctrl->state))
    {
        *p_rx_state = true;
    }
    else
    {
        *p_rx_state = false;
    }

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Get the current idle state
 *
 * @param[in]  p_api_ctrl   Pointer to the FTDF API control block
 * @param[out] p_idle_state `true` if the radio is in sleep mode, `false` otherwise
 *
 * @retval FSP_SUCCESS The operation completed successfully
 **********************************************************************************************************************/
fsp_err_t RM_FTDF_IdleStateGet (ftdf_ctrl_t * const p_api_ctrl, bool * p_idle_state)
{
    FSP_ASSERT(NULL != p_api_ctrl);
    FSP_ASSERT(NULL != p_idle_state);

    ftdf_instance_ctrl_t * p_ctrl = (ftdf_instance_ctrl_t *) p_api_ctrl;
    FSP_ERROR_RETURN(FTDF_OPEN == p_ctrl->opened, FSP_ERR_NOT_OPEN);

    FTDF_LOG(">> RM_FTDF_IdleStateGet\n\r");

    if (RM_FTDF_STATE_IDLE == p_ctrl->state)
    {
        *p_idle_state = true;
    }
    else
    {
        *p_idle_state = false;
    }

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Set the TX power on the current channel
 *
 * @param[in] p_api_ctrl   Pointer to the FTDF API control block
 * @param[in] tx_power_dbm TX power in dBm
 *
 * @retval FSP_SUCCESS           The operation completed successfully
 * @retval FSP_ERR_INVALID_STATE The radio is not in a valid state
 **********************************************************************************************************************/
fsp_err_t RM_FTDF_TxPowerSet (ftdf_ctrl_t * const p_api_ctrl, int8_t tx_power_dbm)
{
    FSP_ASSERT(NULL != p_api_ctrl);

    ftdf_instance_ctrl_t * p_ctrl = (ftdf_instance_ctrl_t *) p_api_ctrl;
    FSP_ERROR_RETURN(FTDF_OPEN == p_ctrl->opened, FSP_ERR_NOT_OPEN);

    FTDF_LOG(">> RM_FTDF_TxPowerSet\n\r");

    if ((0 == p_ctrl->tx_power_min) && (0 == p_ctrl->tx_power_max))
    {
        rm_ftdf_get_radio_tx_pwr_limits(p_api_ctrl, &p_ctrl->tx_power_max, &p_ctrl->tx_power_min);
        FTDF_LOG("TX power limits - min: %d | max: %d\n\r", p_ctrl->tx_power_min, p_ctrl->tx_power_max);
    }

    if (tx_power_dbm < p_ctrl->tx_power_min)
    {
        FTDF_LOG("'tx_power_dbm' is below radio limits (req: %d | min: %d)\n\r", tx_power_dbm, p_ctrl->tx_power_min);
        tx_power_dbm = p_ctrl->tx_power_min;
    }
    else if (tx_power_dbm > p_ctrl->tx_power_max)
    {
        FTDF_LOG("'tx_power_dbm' is above radio limits (req: %d | max: %d)\n\r", tx_power_dbm, p_ctrl->tx_power_max);
        tx_power_dbm = p_ctrl->tx_power_max;
    }
    else
    {
        /* NOTHING TO DO */
    }

    FTDF_LOG("tx_power_dbm: %d\n\r", tx_power_dbm);

    /* Channel 0 means no channel was selected yet; the value is applied on the first RM_FTDF_ChannelSet() */
    if (0U != p_ctrl->channel_num)
    {
        /* Convert `tx_power_dbm` from dBm to centi-dBm (0.01 dBm units) */
        FSP_ERROR_RETURN(FTDF_SUCCESS ==
                         rm_ftdf_set_channel_target_power(p_api_ctrl,
                                                          p_ctrl->channel_num,
                                                          100 * ((int16_t) tx_power_dbm)),
                         FSP_ERR_INVALID_STATE);
    }

    p_ctrl->tx_power_curr     = tx_power_dbm;
    p_ctrl->tx_power_user_set = true;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Get the current channel TX power level
 *
 * @param[in]  p_api_ctrl     Pointer to the FTDF API control block
 * @param[out] p_tx_power_dbm Buffer to receive the TX power in dBm
 *
 * @retval FSP_SUCCESS The operation completed successfully
 **********************************************************************************************************************/
fsp_err_t RM_FTDF_TxPowerGet (ftdf_ctrl_t * const p_api_ctrl, int8_t * p_tx_power_dbm)
{
    FSP_ASSERT(NULL != p_api_ctrl);
    FSP_ASSERT(NULL != p_tx_power_dbm);

    ftdf_instance_ctrl_t * p_ctrl = (ftdf_instance_ctrl_t *) p_api_ctrl;
    FSP_ERROR_RETURN(FTDF_OPEN == p_ctrl->opened, FSP_ERR_NOT_OPEN);

    FTDF_LOG(">> RM_FTDF_TxPowerGet\n\r");

    *p_tx_power_dbm = p_ctrl->tx_power_curr;

    return FSP_SUCCESS;
}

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
fsp_err_t RM_FTDF_FrameSend (ftdf_ctrl_t                 * p_api_ctrl,
                             const uint8_t               * p_frame_buffer,
                             uint8_t                       frame_len,
                             const ftdf_tx_frame_param_t * p_params)
{
    FSP_ASSERT(NULL != p_api_ctrl);
    FSP_ASSERT(NULL != p_frame_buffer);
    FSP_ASSERT(NULL != p_params);

    ftdf_instance_ctrl_t * p_ctrl = (ftdf_instance_ctrl_t *) p_api_ctrl;
    FSP_ERROR_RETURN(FTDF_OPEN == p_ctrl->opened, FSP_ERR_NOT_OPEN);

    FTDF_LOG(">> RM_FTDF_FrameSend\n\r");

    FSP_ASSERT(frame_len > 0U);

    FTDF_LOG("p_params: %p\n\r", p_params);

    ftdf_radio_frame_t txFrame =
    {
        .mPsdu                               = p_frame_buffer,
        .mLength                             = frame_len,
        .mChannel                            = p_params->channel,
        .mRadioType                          = 3,
        .mInfo.mTxInfo.mTxRepeatPeriod       = p_params->tx_repeat_period,
        .mInfo.mTxInfo.mTxScheduleTime       = 0,
        .mInfo.mTxInfo.mMaxCsmaBackoffs      = p_params->ops.csma_backoffs,
        .mInfo.mTxInfo.mFrameRepeat          = p_params->repeats,
        .mInfo.mTxInfo.mRxChannelAfterTxDone = p_params->rx_channel_after_tx,
        .mInfo.mTxInfo.mIsHeaderUpdated      = p_params->ops.is_hdr_upd,
        .mInfo.mTxInfo.mIsARetx              = p_params->ops.is_a_retx,
        .mInfo.mTxInfo.mCsmaCaEnabled        = p_params->ops.csma_ca_enabled,
        .mInfo.mTxInfo.mCslPresent           = p_params->ops.csl_present,
        .mInfo.mTxInfo.mIsSecurityProcessed  = p_params->ops.is_sec_processed,

        /* Frame encryption key */
        .mInfo.mTxInfo.mAesKey               = p_params->aes_key,
        /* Frame counter value associated with this transmission */
        .mInfo.mTxInfo.mFrameCounter         = p_params->frame_counter,
        /* The next sample time, in microseconds */
        .mInfo.mTxInfo.mCslSampleTime        = p_params->csl_sample_time,
        /* Offset of the CSL Phase field in the frame, in bytes. Valid only if mCslPresent is set. */
        .mInfo.mTxInfo.mCslPhaseOffset       = p_params->csl_phase_offset,
        /* CSL period in units of 10 symbols */
        .mInfo.mTxInfo.mCslPeriod            = p_params->csl_period,
        /* Security level for this transmission */
        .mInfo.mTxInfo.mSecurityLevel        = p_params->security_level,
        /* Authenticated MHR length for RSS AES-CCM processing */
        .mInfo.mTxInfo.mMhrLength            = p_params->mhr_length
    };

    /* If p_params->channel is 0x00, use the channel set in the context for transmission (default behavior) */
    if (0x00 == txFrame.mChannel)
    {
        txFrame.mChannel = p_ctrl->channel_num;
    }
    else if (txFrame.mChannel != p_ctrl->channel_num)
    {
        FSP_ERROR_RETURN(FSP_SUCCESS == rm_ftdf_tx_power_apply(p_ctrl, txFrame.mChannel), FSP_ERR_INVALID_STATE);
    }
    else
    {
        /* The context channel already has the TX power applied */
    }

    /* If p_params->rx_channel_after_tx is 0x00, use the channel set in the context for reception (default behavior) */
    if (0x00 == txFrame.mInfo.mTxInfo.mRxChannelAfterTxDone)
    {
        /* Disable the radio after TX if it was disabled before TX
         * Otherwise, re-enable RX after TX on the previously set channel
         */
        bool idleState = false;  // Initialize with a default value
        fsp_err_t err = RM_FTDF_IdleStateGet(p_api_ctrl, &idleState);
        FSP_ERROR_RETURN(FSP_SUCCESS == err, FSP_ERR_INVALID_STATE);
        txFrame.mInfo.mTxInfo.mRxChannelAfterTxDone = idleState ? RM_FTDF_INVALID_CMAC_CHANNEL : p_ctrl->channel_num;
    }
    else
    {
        /* RX will be enabled after TX on the channel requested from the upper-layer
         * We need to update the channel in the context to the new one
         */
        if (txFrame.mInfo.mTxInfo.mRxChannelAfterTxDone != p_ctrl->channel_num)
        {
            FSP_ERROR_RETURN(FSP_SUCCESS ==
                             rm_ftdf_tx_power_apply(p_ctrl, txFrame.mInfo.mTxInfo.mRxChannelAfterTxDone),
                             FSP_ERR_INVALID_STATE);
        }

        p_ctrl->channel_num = txFrame.mInfo.mTxInfo.mRxChannelAfterTxDone;
    }

    if (p_params->ops.tx_at)
    {
        FTDF_LOG("TX at: %d\n\r", p_params->tx_at_timestamp);

        txFrame.mInfo.mTxInfo.mTxDelay        = FTDF_DELAYED_TX;
        txFrame.mInfo.mTxInfo.mTxScheduleTime = plat_time_to_CMAC_time(p_params->tx_at_timestamp);
    }

    FTDF_LOG("TX frame props: 0x%02x\n\r", p_params->ops);

    FSP_ERROR_RETURN(FTDF_SUCCESS == rm_ftdf_transmit(p_api_ctrl, &txFrame), FSP_ERR_INVALID_STATE);

    p_ctrl->state = RM_FTDF_STATE_TRANSMIT;

    return FSP_SUCCESS;
}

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
fsp_err_t RM_FTDF_ReceiveAt (ftdf_ctrl_t * const p_api_ctrl, uint8_t channel, uint32_t start_us, uint32_t duration_us)
{
    FSP_ASSERT(NULL != p_api_ctrl);

    ftdf_instance_ctrl_t * p_ctrl = (ftdf_instance_ctrl_t *) p_api_ctrl;
    FSP_ERROR_RETURN(FTDF_OPEN == p_ctrl->opened, FSP_ERR_NOT_OPEN);

    FTDF_LOG(">> RM_FTDF_ReceiveAt\n\r");

    FSP_ASSERT(start_us > 0U);
    FSP_ASSERT(duration_us > 0U);

    FTDF_LOG("start_us:    %lu\n\r", start_us);
    FTDF_LOG("duration_us: %lu\n\r", duration_us);

    start_us = plat_time_to_CMAC_time(start_us);

    /**
     * Temporary workaround to ensure correct functioning of the receive at function.
     * Currently RM_FTDF_ReceiveAt() assumes it will only be called from Idle Radio.
     */
    if (RM_FTDF_STATE_RECEIVE == p_ctrl->state)
    {
        rm_ftdf_radio_sleep(p_api_ctrl);
    }

    /* If a channel is 0x00, use the channel saved in context*/
    if (0x00 == channel)
    {
        channel = p_ctrl->channel_num;
    }
    else if (channel != p_ctrl->channel_num)
    {
        FSP_ERROR_RETURN(FSP_SUCCESS == rm_ftdf_tx_power_apply(p_ctrl, channel), FSP_ERR_INVALID_STATE);
    }
    else
    {
        /* The context channel already has the TX power applied */
    }

    FSP_ERROR_RETURN(FTDF_SUCCESS == rm_ftdf_receive_at(p_api_ctrl, channel, start_us, duration_us),
                     FSP_ERR_INVALID_STATE);

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Turn the radio off, put it into idle mode
 *
 * @param[in] p_api_ctrl Pointer to the FTDF API control block
 *
 * @retval FSP_SUCCESS           The operation completed successfully
 * @retval FSP_ERR_INVALID_STATE The radio is not in a valid state
 * @retval FSP_ERR_IN_USE        The radio is busy
 **********************************************************************************************************************/
fsp_err_t RM_FTDF_IdleSet (ftdf_ctrl_t * const p_api_ctrl)
{
    FSP_ASSERT(NULL != p_api_ctrl);

    ftdf_instance_ctrl_t * p_ctrl = (ftdf_instance_ctrl_t *) p_api_ctrl;
    FSP_ERROR_RETURN(FTDF_OPEN == p_ctrl->opened, FSP_ERR_NOT_OPEN);

    FTDF_LOG(">> RM_FTDF_IdleSet\n\r");

    FSP_ERROR_RETURN(((RM_FTDF_STATE_RECEIVE == p_ctrl->state) ||
                      (RM_FTDF_STATE_IDLE == p_ctrl->state)),
                     FSP_ERR_IN_USE);
    FSP_ERROR_RETURN(FTDF_SUCCESS == rm_ftdf_radio_sleep(p_api_ctrl), FSP_ERR_INVALID_STATE);

    p_ctrl->state = RM_FTDF_STATE_IDLE;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Enable radio interrupts or unlock the radio access mutex
 *
 * @param[in] p_api_ctrl Pointer to the FTDF API control block
 *
 * @retval FSP_SUCCESS The operation completed successfully
 **********************************************************************************************************************/
fsp_err_t RM_FTDF_InterruptsEnable (ftdf_ctrl_t * const p_api_ctrl)
{
    FSP_ASSERT(NULL != p_api_ctrl);

    ftdf_instance_ctrl_t * p_ctrl = (ftdf_instance_ctrl_t *) p_api_ctrl;
    FSP_ERROR_RETURN(FTDF_OPEN == p_ctrl->opened, FSP_ERR_NOT_OPEN);

    FTDF_LOG(">> RM_FTDF_InterruptsEnable\n\r");

    NVIC_EnableIRQ(((ftdf_extended_cfg_t *) p_ctrl->p_cfg->p_extend)->p_cmac_irq_ctx->irq);

    return FSP_SUCCESS;
}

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
fsp_err_t RM_FTDF_InterruptsDisable (ftdf_ctrl_t * const p_api_ctrl)
{
    FSP_ASSERT(NULL != p_api_ctrl);

    ftdf_instance_ctrl_t * p_ctrl = (ftdf_instance_ctrl_t *) p_api_ctrl;
    FSP_ERROR_RETURN(FTDF_OPEN == p_ctrl->opened, FSP_ERR_NOT_OPEN);

    FTDF_LOG(">> RM_FTDF_InterruptsDisable\n\r");

    NVIC_DisableIRQ(((ftdf_extended_cfg_t *) p_ctrl->p_cfg->p_extend)->p_cmac_irq_ctx->irq);

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Enable automatic immediate ACK (Auto-Imm-ACK) transmission by the HW or radio level
 *
 * @param[in] p_api_ctrl Pointer to the FTDF API control block
 *
 * @retval FSP_SUCCESS The operation completed successfully
 **********************************************************************************************************************/
fsp_err_t RM_FTDF_AutoImmAckEnable (ftdf_ctrl_t * const p_api_ctrl)
{
    FSP_ASSERT(NULL != p_api_ctrl);

    ftdf_instance_ctrl_t * p_ctrl = (ftdf_instance_ctrl_t *) p_api_ctrl;
    FSP_ERROR_RETURN(FTDF_OPEN == p_ctrl->opened, FSP_ERR_NOT_OPEN);

    FTDF_LOG(">> RM_FTDF_AutoImmAckEnable\n\r");

    p_ctrl->cfg.autoAckMode = 0x1;

    rm_ftdf_configure(&p_ctrl->cfg);

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Disable automatic immediate ACK (Auto-Imm-ACK) transmission by the HW or radio level
 *
 * @param[in] p_api_ctrl Pointer to the FTDF API control block
 *
 * @retval FSP_SUCCESS The operation completed successfully
 **********************************************************************************************************************/
fsp_err_t RM_FTDF_AutoImmAckDisable (ftdf_ctrl_t * const p_api_ctrl)
{
    FSP_ASSERT(NULL != p_api_ctrl);

    ftdf_instance_ctrl_t * p_ctrl = (ftdf_instance_ctrl_t *) p_api_ctrl;
    FSP_ERROR_RETURN(FTDF_OPEN == p_ctrl->opened, FSP_ERR_NOT_OPEN);

    FTDF_LOG(">> RM_FTDF_AutoImmAckDisable\n\r");

    p_ctrl->cfg.autoAckMode = 0x0;

    rm_ftdf_configure(&p_ctrl->cfg);

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Enable automatic enhanced ACK (Auto-Enh-ACK) transmission on supported HW or radio level
 *
 * @param[in] p_api_ctrl Pointer to the FTDF API control block
 *
 * @retval FSP_SUCCESS The operation completed successfully
 **********************************************************************************************************************/
fsp_err_t RM_FTDF_AutoEnhAckEnable (ftdf_ctrl_t * const p_api_ctrl)
{
    FSP_ASSERT(NULL != p_api_ctrl);

    ftdf_instance_ctrl_t * p_ctrl = (ftdf_instance_ctrl_t *) p_api_ctrl;
    FSP_ERROR_RETURN(FTDF_OPEN == p_ctrl->opened, FSP_ERR_NOT_OPEN);

    FTDF_LOG(">> RM_FTDF_AutoEnhAckEnable\n\r");

    p_ctrl->cfg.autoAckMode = 0x2;

    rm_ftdf_configure(&p_ctrl->cfg);

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Disable automatic enhanced ACK (Auto-Enh-ACK) transmission on supported HW or radio level
 *
 * @param[in] p_api_ctrl Pointer to the FTDF API control block
 *
 * @retval FSP_SUCCESS The operation completed successfully
 **********************************************************************************************************************/
fsp_err_t RM_FTDF_AutoEnhAckDisable (ftdf_ctrl_t * const p_api_ctrl)
{
    FSP_ASSERT(NULL != p_api_ctrl);

    ftdf_instance_ctrl_t * p_ctrl = (ftdf_instance_ctrl_t *) p_api_ctrl;
    FSP_ERROR_RETURN(FTDF_OPEN == p_ctrl->opened, FSP_ERR_NOT_OPEN);

    FTDF_LOG(">> RM_FTDF_AutoEnhAckDisable\n\r");

    p_ctrl->cfg.autoAckMode = 0x0;

    rm_ftdf_configure(&p_ctrl->cfg);

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Convert Link Metrics configuration from bit-field structure to internal bitmask format.
 *
 * @param[in] link_metrics_config Link Metrics configuration specified by the API user
 *
 * @retval uint8_t Bitmask representing the requested Link Metrics
 **********************************************************************************************************************/
static uint8_t rm_ftdf_link_metrics_cfg_to_flags (ftdf_link_metrics_cfg_t link_metrics_config)
{
    uint8_t link_metrics_flags = 0U;

    if (link_metrics_config.lqi)
    {
        link_metrics_flags |= RM_FTDF_LINK_METRICS_FLAG_LQI;
    }

    if (link_metrics_config.linkMargin)
    {
        link_metrics_flags |= RM_FTDF_LINK_METRICS_FLAG_LINK_MARGIN;
    }

    if (link_metrics_config.rssi)
    {
        link_metrics_flags |= RM_FTDF_LINK_METRICS_FLAG_RSSI;
    }

    return link_metrics_flags;
}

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
fsp_err_t RM_FTDF_EnhAckLinkMetricsConfig(ftdf_ctrl_t * const      p_api_ctrl,
                                          ftdf_link_metrics_cfg_t  link_metrics_config,
                                          uint16_t                 short_addr,
                                          const ftdf_ieee_addr_t   ext_addr)
{
    FSP_ASSERT(NULL != p_api_ctrl);
    FSP_ASSERT(NULL != ext_addr);

    ftdf_instance_ctrl_t * p_ctrl = (ftdf_instance_ctrl_t *) p_api_ctrl;
    uint8_t                link_metrics_flg;
    FSP_ERROR_RETURN(FTDF_OPEN == p_ctrl->opened, FSP_ERR_NOT_OPEN);

    FTDF_LOG(">> RM_FTDF_EnhAckLinkMetricsConfig\n\r");

    link_metrics_flg = rm_ftdf_link_metrics_cfg_to_flags(link_metrics_config);

    FSP_ERROR_RETURN(FTDF_SUCCESS == rm_ftdf_set_link_metrics(p_api_ctrl, link_metrics_flg, short_addr, ext_addr),
                     FSP_ERR_INVALID_STATE);

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Get the current 32-bit radio time in microseconds
 *
 * @param[in]  p_api_ctrl Pointer to the FTDF API control block
 * @param[out] p_time_us  Pointer to the output timestamp in microseconds
 *
 * @retval FSP_SUCCESS The operation completed successfully
 **********************************************************************************************************************/
fsp_err_t RM_FTDF_TimeUsNow32BitGet (ftdf_ctrl_t * const p_api_ctrl, uint32_t * p_time_us)
{
    FSP_ASSERT(NULL != p_api_ctrl);
    FSP_ASSERT(NULL != p_time_us);

    ftdf_instance_ctrl_t * p_ctrl = (ftdf_instance_ctrl_t *) p_api_ctrl;
    FSP_ERROR_RETURN(FTDF_OPEN == p_ctrl->opened, FSP_ERR_NOT_OPEN);

    FTDF_LOG(">> RM_FTDF_TimeUsNow32BitGet\n\r");

    *p_time_us = rm_ftdf_radio_get_now(p_api_ctrl);

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Get the current 64-bit radio time in microseconds
 *
 * @warning, currently return value limited to 32-bit
 *
 * @param[in]  p_api_ctrl Pointer to the FTDF API control block
 * @param[out] p_time_us  Pointer to the output timestamp, @see rm_ftdf_time_t in microseconds
 *
 * @retval FSP_SUCCESS The operation completed successfully
 **********************************************************************************************************************/
fsp_err_t RM_FTDF_TimeUsNow64BitGet (ftdf_ctrl_t * const p_api_ctrl, ftdf_time_t * p_time_us)
{
    FSP_ASSERT(NULL != p_api_ctrl);
    FSP_ASSERT(NULL != p_time_us);

    ftdf_instance_ctrl_t * p_ctrl = (ftdf_instance_ctrl_t *) p_api_ctrl;
    FSP_ERROR_RETURN(FTDF_OPEN == p_ctrl->opened, FSP_ERR_NOT_OPEN);

    FTDF_LOG(">> RM_FTDF_TimeUsNow64BitGet\n\r");

    *p_time_us = rm_ftdf_radio_get_now(p_api_ctrl);

    return FSP_SUCCESS;
}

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
fsp_err_t RM_FTDF_MacKeySet (ftdf_ctrl_t   * p_api_ctrl,
                             uint8_t         key_mode,
                             uint8_t         key_id,
                             const uint8_t * prev_key,
                             const uint8_t * curr_key,
                             const uint8_t * next_key)
{
    FSP_ASSERT(NULL != p_api_ctrl);
    FSP_ASSERT(NULL != prev_key);
    FSP_ASSERT(NULL != curr_key);
    FSP_ASSERT(NULL != next_key);

    ftdf_instance_ctrl_t * p_ctrl = (ftdf_instance_ctrl_t *) p_api_ctrl;
    FSP_ERROR_RETURN(FTDF_OPEN == p_ctrl->opened, FSP_ERR_NOT_OPEN);

    FTDF_LOG(">> RM_FTDF_MacKeySet\n\r");

    rm_ftdf_set_mac_key(p_api_ctrl, key_mode, key_id, (ftdf_mac_key_t *) prev_key, (ftdf_mac_key_t *) curr_key,
                        (ftdf_mac_key_t *) next_key);

    return FSP_SUCCESS;
}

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
fsp_err_t RM_FTDF_CslEnable (ftdf_ctrl_t          * p_api_ctrl,
                             uint32_t               csl_period,
                             uint16_t               short_addr,
                             const ftdf_ieee_addr_t long_addr)
{
    FSP_ASSERT(NULL != p_api_ctrl);
    FSP_ASSERT(NULL != long_addr);

    ftdf_instance_ctrl_t * p_ctrl = (ftdf_instance_ctrl_t *) p_api_ctrl;
    FSP_ERROR_RETURN(FTDF_OPEN == p_ctrl->opened, FSP_ERR_NOT_OPEN);

    FTDF_LOG(">> RM_FTDF_CslEnable\n\r");

    if (FTDF_SUCCESS != rm_ftdf_enable_csl(p_api_ctrl, csl_period, short_addr, (uint8_t *) long_addr))
    {
        FTDF_LOG("Failed to enable Csl\n\r");

        FSP_RETURN(FSP_ERR_INVALID_STATE);
    }

    return FSP_SUCCESS;
}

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
fsp_err_t RM_FTDF_CslSampleTimeUpdate (ftdf_ctrl_t * const p_api_ctrl, uint32_t csl_sample_time_us)
{
    FSP_ASSERT(NULL != p_api_ctrl);

    ftdf_instance_ctrl_t * p_ctrl = (ftdf_instance_ctrl_t *) p_api_ctrl;
    FSP_ERROR_RETURN(FTDF_OPEN == p_ctrl->opened, FSP_ERR_NOT_OPEN);

    FTDF_LOG(">> RM_FTDF_CslSampleTimeUpdate\n\r");

    rm_ftdf_update_csl_sample_time(p_api_ctrl, csl_sample_time_us);

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Set the current MAC frame counter value
 *
 * @param[in] p_api_ctrl        Pointer to the FTDF API control block
 * @param[in] mac_frame_counter MAC frame counter value
 *
 * @retval FSP_SUCCESS The operation completed successfully
 **********************************************************************************************************************/
fsp_err_t RM_FTDF_MacFrameCounterSet (ftdf_ctrl_t * const p_api_ctrl, uint32_t mac_frame_counter)
{
    FSP_ASSERT(NULL != p_api_ctrl);

    ftdf_instance_ctrl_t * p_ctrl = (ftdf_instance_ctrl_t *) p_api_ctrl;
    FSP_ERROR_RETURN(FTDF_OPEN == p_ctrl->opened, FSP_ERR_NOT_OPEN);

    FTDF_LOG(">> RM_FTDF_MacFrameCounterSet\n\r");

    FTDF_LOG("Frame Counter: %lu\r\n", mac_frame_counter);

    rm_ftdf_radio_set_mac_frame_counter(p_api_ctrl, mac_frame_counter);

    return FSP_SUCCESS;
}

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
fsp_err_t RM_FTDF_CcaConfig (ftdf_ctrl_t * const p_api_ctrl,
                             uint8_t       cca_mode,
                             uint16_t      cca_duration_us,
                             int8_t        cca_threshold_dbm)
{
    FSP_ASSERT(NULL != p_api_ctrl);

    ftdf_instance_ctrl_t * p_ctrl = (ftdf_instance_ctrl_t *) p_api_ctrl;
    FSP_ERROR_RETURN(FTDF_OPEN == p_ctrl->opened, FSP_ERR_NOT_OPEN);

    FTDF_LOG(">> RM_FTDF_CcaConfig\n\r");

    FSP_ASSERT(FTDF_CCA_ED_OR_CS >= cca_mode);
    FSP_ASSERT(0U < cca_duration_us);
    FSP_ASSERT(0 > cca_threshold_dbm);

    FTDF_LOG("cca_mode:          %u\n\r", cca_mode);
    FTDF_LOG("cca_duration_us:   %u\n\r", cca_duration_us);
    FTDF_LOG("cca_threshold_dbm: %d\n\r", cca_threshold_dbm);

    p_ctrl->cfg.ccaMode         = cca_mode;
    p_ctrl->cfg.ccaDuration     = cca_duration_us;
    p_ctrl->cfg.ccaThresholdDbm = cca_threshold_dbm;

    if (FTDF_SUCCESS != rm_ftdf_configure(&p_ctrl->cfg))
    {
        FTDF_LOG("Failed to enable CCA\n\r");

        FSP_RETURN(FSP_ERR_INVALID_STATE);
    }

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Set the minimum RSSI threshold used for frame reception
 *
 * @param[in] p_api_ctrl           Pointer to the FTDF API control block
 * @param[in] energy_threshold_dbm Threshold in dBm in [-128, 127]
 *
 * @retval FSP_SUCCESS           The operation completed successfully
 * @retval FSP_ERR_INVALID_STATE The radio is not in a valid state
 **********************************************************************************************************************/
fsp_err_t RM_FTDF_MinimumEnergyThresholdSet (ftdf_ctrl_t * const p_api_ctrl, int8_t energy_threshold_dbm)
{
    FSP_ASSERT(NULL != p_api_ctrl);

    ftdf_instance_ctrl_t * p_ctrl = (ftdf_instance_ctrl_t *) p_api_ctrl;
    FSP_ERROR_RETURN(FTDF_OPEN == p_ctrl->opened, FSP_ERR_NOT_OPEN);

    FTDF_LOG(">> RM_FTDF_MinimumEnergyThresholdSet\n\r");
    FTDF_LOG("minEnergyThreshold: %d\n\r", energy_threshold_dbm);

    p_ctrl->cfg.rxSensitivityDbm = energy_threshold_dbm;

    if (FTDF_SUCCESS != rm_ftdf_configure(&p_ctrl->cfg))
    {
        FTDF_LOG("Failed to configure Minimum Energy Threshold\n\r");

        FSP_RETURN(FSP_ERR_INVALID_STATE);
    }

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Get the receiver sensitivity
 *
 * @param[in]  p_api_ctrl                 Pointer to the FTDF API control block
 * @param[out] p_receiver_sensitivity_dbm Buffer to receive the sensitivity value in dBm
 *
 * @retval FSP_SUCCESS The operation completed successfully
 **********************************************************************************************************************/
fsp_err_t RM_FTDF_ReceiverSensitivityGet (ftdf_ctrl_t * const p_api_ctrl, int8_t * p_receiver_sensitivity_dbm)
{
    FSP_ASSERT(NULL != p_api_ctrl);
    FSP_ASSERT(NULL != p_receiver_sensitivity_dbm);

    ftdf_instance_ctrl_t * p_ctrl = (ftdf_instance_ctrl_t *) p_api_ctrl;
    FSP_ERROR_RETURN(FTDF_OPEN == p_ctrl->opened, FSP_ERR_NOT_OPEN);

    FTDF_LOG(">> RM_FTDF_ReceiverSensitivityGet\n\r");

    /** TODO: Verify receiver sensitivity mechanism */
    *p_receiver_sensitivity_dbm = RM_FTDF_DEFAULT_RX_SENSITIVITY_DBM;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Set the receive duration interval
 *
 * @param[in] p_api_ctrl     Pointer to the FTDF API control block
 * @param[in] rx_duration_us Time for the receiver to be on, in microseconds
 *
 * @retval FSP_SUCCESS           The operation completed successfully
 * @retval FSP_ERR_INVALID_STATE The radio is not in a valid state
 **********************************************************************************************************************/
fsp_err_t RM_FTDF_RxDurationSet (ftdf_ctrl_t * const p_api_ctrl, uint32_t rx_duration_us)
{
    FSP_ASSERT(NULL != p_api_ctrl);

    ftdf_instance_ctrl_t * p_ctrl = (ftdf_instance_ctrl_t *) p_api_ctrl;
    FSP_ERROR_RETURN(FTDF_OPEN == p_ctrl->opened, FSP_ERR_NOT_OPEN);

    FTDF_LOG(">> RM_FTDF_RxDurationSet\n\r");
    FTDF_LOG("rxDurationUs: %lu\n\r", rx_duration_us);

    p_ctrl->cfg.rxRadioDuration = rx_duration_us;

    if (FTDF_SUCCESS != rm_ftdf_configure(&p_ctrl->cfg))
    {
        FTDF_LOG("Failed to configure the Receive Duration\n\r");

        FSP_RETURN(FSP_ERR_INVALID_STATE);
    }

    return FSP_SUCCESS;
}

const ftdf_api_t g_ftdf_on_ftdf =
{
    .open               = RM_FTDF_Open,
    .close              = RM_FTDF_Close,
    .callbackSet        = RM_FTDF_CallbackSet,
    .channelSet         = RM_FTDF_ChannelSet,
    .promiscuousModeSet = RM_FTDF_PromiscuousModeSet,
    .promiscuousModeGet = RM_FTDF_PromiscuousModeGet,
    .macAddressSet      = RM_FTDF_MacAddressSet,
    .macAddressGet      = RM_FTDF_MacAddressGet,
    .panIdSet           = RM_FTDF_PanIdSet,
    .shortAddressSet    = RM_FTDF_ShortAddressSet,
    .shortAddressGet    = RM_FTDF_ShortAddressGet,
    .longAddressSet     = RM_FTDF_LongAddressSet,
    .longAddressGet     = RM_FTDF_LongAddressGet,
    .ieeeEui64Get       = RM_FTDF_IeeeEui64Get,
    .sourceMatchShortAddressAddWithPendingBitSet = RM_FTDF_SourceMatchShortAddressAddWithPendingBitSet,
    .sourceMatchShortAddressDelete               = RM_FTDF_SourceMatchShortAddressDelete,
    .sourceMatchIeeeAddressAdd    = RM_FTDF_SourceMatchIeeeAddressAdd,
    .sourceMatchIeeeAddressDelete = RM_FTDF_SourceMatchIeeeAddressDelete,
    .txTimestampGet               = RM_FTDF_TxTimestampGet,
    .edScanStart               = RM_FTDF_EDScanStart,
    .rxOnSet                   = RM_FTDF_RxOnSet,
    .rxOffSet                  = RM_FTDF_RxOffSet,
    .rxStateGet                = RM_FTDF_RxStateGet,
    .idleStateGet              = RM_FTDF_IdleStateGet,
    .txPowerSet                = RM_FTDF_TxPowerSet,
    .txPowerGet                = RM_FTDF_TxPowerGet,
    .frameSend                 = RM_FTDF_FrameSend,
    .receiveAt                 = RM_FTDF_ReceiveAt,
    .idleSet                   = RM_FTDF_IdleSet,
    .interruptsEnable          = RM_FTDF_InterruptsEnable,
    .interruptsDisable         = RM_FTDF_InterruptsDisable,
    .autoImmAckEnable          = RM_FTDF_AutoImmAckEnable,
    .autoImmAckDisable         = RM_FTDF_AutoImmAckDisable,
    .autoEnhAckEnable          = RM_FTDF_AutoEnhAckEnable,
    .autoEnhAckDisable         = RM_FTDF_AutoEnhAckDisable,
    .enhAckLinkMetricsConfig   = RM_FTDF_EnhAckLinkMetricsConfig,
    .timeUsNow32BitGet         = RM_FTDF_TimeUsNow32BitGet,
    .timeUsNow64BitGet         = RM_FTDF_TimeUsNow64BitGet,
    .macKeySet                 = RM_FTDF_MacKeySet,
    .cslEnable                 = RM_FTDF_CslEnable,
    .cslSampleTimeUpdate       = RM_FTDF_CslSampleTimeUpdate,
    .macFrameCounterSet        = RM_FTDF_MacFrameCounterSet,
    .ccaConfig                 = RM_FTDF_CcaConfig,
    .minimumEnergyThresholdSet = RM_FTDF_MinimumEnergyThresholdSet,
    .receiverSensitivityGet    = RM_FTDF_ReceiverSensitivityGet,
    .rxDurationSet             = RM_FTDF_RxDurationSet
};
