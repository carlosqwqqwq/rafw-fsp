/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/*  PURPOSE: ZBOSS osif radio functions.
 */

#define ZB_TRACE_FILE_ID    21493

#include "rm_ftdf_api.h"
#include "zb_common.h"
#include "zb_osif.h"
#include "common_data.h"

#ifndef MAX_PDU_LEN
 #define MAX_PDU_LEN                    (127)
#endif

#ifndef ZB_MAC_ENERGY_LEVEL_INVALID
 #define ZB_MAC_ENERGY_LEVEL_INVALID    (255u)
#endif

#define ED_SCAN_DEFAULT_TIMEOUT_MS      (50)

#define RM_FTDF_DEFAULT_TX_FRAME_PARAM \
    (ftdf_tx_frame_param_t)            \
    {                                  \
        .channel              = 0,     \
        .repeats              = 0,     \
        .rx_channel_after_tx  = 0,     \
        .tx_repeat_period     = 0,     \
        .tx_at_timestamp      = 0,     \
        .ops.csma_backoffs    = 4,     \
        .ops.is_hdr_upd       = false, \
        .ops.is_a_retx        = false, \
        .ops.csma_ca_enabled  = false, \
        .ops.csl_present      = false, \
        .ops.is_sec_processed = true,  \
        .ops.tx_at            = false  \
    }

#define CCA_TIME_US                     (128)

/* Diagnostic: assert if the TX-done event has not arrived within ZB_TX_STALL_TIMEOUT_MS after frameSend. */
#ifndef ZB_TX_STALL_CHECK
 #define ZB_TX_STALL_CHECK         (1)
#endif

#ifndef ZB_TX_STALL_TIMEOUT_MS
 #define ZB_TX_STALL_TIMEOUT_MS    (500)
#endif

#define DEFAULT_CCA_MODE                (0x03) /* FTDF_CCA_ED_OR_CS */

typedef struct zb_ed_scan_result_s
{
    fsp_err_t  RetCode;
    zb_uint8_t EDValue;
} zb_ed_scan_result_t;

static zb_transceiver_ctx_t * get_ctx (void)
{
    return (zb_transceiver_ctx_t *) &TRANS_CTX();
}

#if ZB_TX_STALL_CHECK
static volatile TickType_t s_tx_start_tick;
#endif

/* Sets or clears the TX-in-progress flag. Setting it also records the start tick for the stall check, so it must
 * be called from task context; clearing is safe from any context (including tx_complete_cb). */
static void set_tx_progress_status (zb_uint8_t tx_in_progress)
{
#if ZB_TX_STALL_CHECK
    if (tx_in_progress)
    {
        s_tx_start_tick = xTaskGetTickCount();
    }
#endif

    TRANS_CTX().tx_in_progress = tx_in_progress;
}

/* Returns non-zero while a TX is in progress. Asserts if the TX-done event has been missing for too long.
 * Must be called from task context (the tick count of the TX start is written by the sending task). */
static zb_uint8_t get_tx_progress_status (void)
{
    zb_uint8_t tx_in_progress = TRANS_CTX().tx_in_progress;

#if ZB_TX_STALL_CHECK
    if (tx_in_progress)
    {
        TickType_t elapsed = xTaskGetTickCount() - s_tx_start_tick;

        if (elapsed >= pdMS_TO_TICKS(ZB_TX_STALL_TIMEOUT_MS))
        {
            TRACE_MSG(TRACE_ERROR,
                      "TX stall: no tx done event for %d ms (failed_tx %d)",
                      (FMT__D_D, (zb_uint32_t) (elapsed * portTICK_PERIOD_MS), TRANS_CTX().failed_tx));
            ZB_ASSERT(0);
        }
    }
#endif

    return tx_in_progress;
}

#ifdef ZB_OSIF_CONFIGURABLE_TX_POWER
zb_ret_t zb_osif_set_transmit_power (zb_uint8_t channel, zb_int8_t power)
{
    (void) channel;

    return (FSP_SUCCESS == gp_zboss_port_ftdf_instance->p_api->txPowerSet(gp_zboss_port_ftdf_instance->
                                                                          p_ctrl, power)) ? RET_OK : RET_ERROR;
}
#endif

zb_int8_t zb_osif_getRssi (void)
{
    return get_ctx()->params.rssi;
}

void mac_osif_hw_init (void)
{
}

void mac_osif_abort_tx (void)
{
}

void zb_transceiver_set_pan_coord (zb_bool_t pan_coord)
{
    (void) pan_coord;
}

void mac_osif_radio_int_enable (void)
{
    gp_zboss_port_ftdf_instance->p_api->interruptsEnable(gp_zboss_port_ftdf_instance->p_ctrl);
}

void mac_osif_radio_int_disable (void)
{
    gp_zboss_port_ftdf_instance->p_api->interruptsDisable(gp_zboss_port_ftdf_instance->p_ctrl);
}

#ifdef ZB_MAC_HARDWARE_PB_MATCHING

void mac_osif_src_match_set_pending_bit_short_addr (zb_uint16_t addr, zb_bool_t value)
{
    fsp_err_t err_code = gp_zboss_port_ftdf_instance->p_api->sourceMatchShortAddressAddWithPendingBitSet(
        gp_zboss_port_ftdf_instance->p_ctrl,
        get_ctx()->stack_id,
        addr,
        value);
    if (FSP_SUCCESS != err_code)
    {
        TRACE_MSG(TRACE_ERROR, "Error mac_osif_src_match_set_pending_bit %d", (FMT__H, err_code));
    }
}

zb_uint8_t mac_osif_src_match_del_short_addr (zb_uint16_t addr)
{
    fsp_err_t err_code = gp_zboss_port_ftdf_instance->p_api->sourceMatchShortAddressDelete(
        gp_zboss_port_ftdf_instance->p_ctrl,
        get_ctx()->stack_id,
        addr);
    if (FSP_SUCCESS != err_code)
    {
        TRACE_MSG(TRACE_ERROR, "Error mac_osif_src_match_del_addr %d", (FMT__H, err_code));
    }

    return MAC_SUCCESS;
}

zb_uint8_t mac_osif_src_match_add_ieee_addr (zb_ieee_addr_t addr)
{
    fsp_err_t err_code = gp_zboss_port_ftdf_instance->p_api->sourceMatchIeeeAddressAdd(
        gp_zboss_port_ftdf_instance->p_ctrl,
        get_ctx()->stack_id,
        addr);
    if (FSP_SUCCESS != err_code)
    {
        TRACE_MSG(TRACE_ERROR, "Error mac_osif_src_match_set_pending_bit %d", (FMT__H, err_code));
    }

    return MAC_SUCCESS;
}

zb_uint8_t mac_osif_src_match_del_ieee_addr (zb_ieee_addr_t addr)
{
    fsp_err_t err_code = gp_zboss_port_ftdf_instance->p_api->sourceMatchIeeeAddressDelete(
            gp_zboss_port_ftdf_instance->p_ctrl,
            get_ctx()->stack_id,
            addr);
    if (FSP_SUCCESS != err_code)
    {
        TRACE_MSG(TRACE_ERROR, "Error mac_osif_src_match_set_pending_bit %d", (FMT__H, err_code));
    }

    return MAC_SUCCESS;
}

void zb_transceiver_src_match_tbl_drop (void)
{
 #ifdef SRC_MATCH_TDL_DROP_NOT_IMPLEMENTED
    rm_ftdf_rc_t rc = RM_FTDF_SourceMatchShortAddressDelete(get_ctx()->stack_id, uint16_t short_addr);
    if (rc != RM_RA_RC_OK)
    {
        TRACE_MSG(TRACE_ERROR, "Error zb_transceiver_src_match_tbl_drop %d", (FMT__H, rc));
    }
 #endif
}

#endif                                 /* ZB_MAC_HARDWARE_PB_MATCHING */

void zb_transceiver_set_short_addr (zb_uint16_t addr)
{
    fsp_err_t err_code = gp_zboss_port_ftdf_instance->p_api->shortAddressSet(
        gp_zboss_port_ftdf_instance->p_ctrl,
        get_ctx()->stack_id,
        addr);
    if (FSP_SUCCESS != err_code)
    {
        TRACE_MSG(TRACE_ERROR, "Error zb_transceiver_set_short_addr %d", (FMT__H, err_code));
    }
}

void zb_transceiver_set_pan_id (zb_uint16_t pan_id)
{
    fsp_err_t err_code = gp_zboss_port_ftdf_instance->p_api->panIdSet(gp_zboss_port_ftdf_instance->p_ctrl,
                                                                      get_ctx()->stack_id, pan_id);
    if (FSP_SUCCESS != err_code)
    {
        TRACE_MSG(TRACE_ERROR, "Error zb_transceiver_set_short_addr %d", (FMT__H, err_code));
    }
}

void mac_osif_update_long_mac (void)
{
    fsp_err_t err_code = gp_zboss_port_ftdf_instance->p_api->macAddressSet(
        gp_zboss_port_ftdf_instance->p_ctrl,
        get_ctx()->stack_id,
        MAC_PIB().mac_extended_address);
    if (FSP_SUCCESS != err_code)
    {
        TRACE_MSG(TRACE_ERROR, "Error mac_osif_update_long_mac %d", (FMT__H, err_code));
    }
}

void zb_transceiver_get_energy_level (zb_uint8_t * elev_value)
{
    zb_ed_scan_result_t result;
    *elev_value = ZB_MAC_ENERGY_LEVEL_INVALID;

    /* Issues:
     * - ZBOSS does not use a callback mechanism to obtain ED scan results and invoke this function after "scan duration"
     * with a beacon interval accuracy. However, the ED scan procedure itself may not be complete at this point.
     * - Currently, the radio frequency and FreeRTOS speeds differ by ~1%.
     * Solution: Use the FreeRTOS queue synchronization mechanism. As soon as rm_ftdf ED Scan completes,
     * it adds a message to the queue. zb_transceiver_get_energy_level() waits for results in blocking mode for 50 ms,
     * which is sufficient to prevent potential timing issues. */
    if (xQueueReceive(get_ctx()->ed_queue, &result, pdMS_TO_TICKS(ED_SCAN_DEFAULT_TIMEOUT_MS)) == pdPASS)
    {
        if (result.RetCode == FSP_SUCCESS)
        {
            *elev_value = result.EDValue;
        }
        else
        {
            TRACE_MSG(TRACE_ERROR, "Error zb_transceiver_get_energy_level %d", (FMT__H, result.RetCode));
        }
    }
    else
    {
        TRACE_MSG(TRACE_ERROR, "ED Scan timeout", (FMT__0));
    }
}

void mac_osif_start_get_rssi (zb_uint32_t scan_duration_bi)
{
    zb_uint32_t scan_duration_ms = ZB_TIME_BEACON_INTERVAL_TO_MSEC(scan_duration_bi);
    if (scan_duration_ms > UINT16_MAX)
    {
        scan_duration_ms = UINT16_MAX;
    }

    fsp_err_t err_code;
    xQueueReset(get_ctx()->ed_queue);

    err_code =
        gp_zboss_port_ftdf_instance->p_api->edScanStart(gp_zboss_port_ftdf_instance->p_ctrl,
                                                        (zb_uint16_t) scan_duration_ms);
    if (FSP_SUCCESS != err_code)
    {
        TRACE_MSG(TRACE_ERROR, "Error mac_osif_start_get_rssi %d", (FMT__H, err_code));
    }
}

void zb_transceiver_set_channel (zb_uint8_t channel_number)
{
    fsp_err_t err_code = gp_zboss_port_ftdf_instance->p_api->channelSet(gp_zboss_port_ftdf_instance->p_ctrl,
                                                                        0, channel_number);
    if (FSP_SUCCESS != err_code)
    {
        TRACE_MSG(TRACE_ERROR, "Error zb_transceiver_set_channel %d", (FMT__H, err_code));
    }
}

void mac_osif_send_packet (zb_bufid_t buf, zb_uint8_t wait_type)
{
    fsp_err_t                   err_code;
    zb_uint8_t                  tx_in_progress;
    ftdf_tx_frame_param_t       tx_params       = RM_FTDF_DEFAULT_TX_FRAME_PARAM;
    zb_mcps_data_req_params_t * data_req_params = ZB_BUF_GET_PARAM(buf, zb_mcps_data_req_params_t);
    TRACE_MSG(TRACE_MAC1, "mac_osif_send_packet buf %hd wait_type %d", (FMT__H_H, buf, wait_type));

    switch (wait_type)
    {
        case ZB_MAC_TX_WAIT_ACK:
        {
            break;
        }

        case ZB_MAC_TX_WAIT_CSMACA:
        {
            tx_params.ops.csma_ca_enabled = true;
            break;
        }

        case ZB_MAC_TX_WAIT_ZGP:
        {
            tx_params.repeats           = ZB_ZGPD_GPFS_SIZE - 1;
            tx_params.tx_repeat_period  = 192;
            tx_params.ops.csma_backoffs = 0;
            if (data_req_params->src_addr.tx_at)
            {
                tx_params.ops.tx_at       = true;
                tx_params.tx_at_timestamp = data_req_params->src_addr.tx_at;
            }

            break;
        }

        case ZB_MAC_TX_WAIT_NONE:
        {
            break;
        }

        case ZB_MAC_TX_WAIT_CSL:
        {
            tx_params.ops.csl_present = true;
            break;
        }

        default:
            TRACE_MSG(TRACE_ERROR, "Unknown wait_type %d passed to mac_osif_send_packet()", (FMT__H, wait_type));
            ZB_ASSERT(0);
    }

    tx_in_progress = get_tx_progress_status();
    if (tx_in_progress)
    {
        TRANS_CTX().tx_status = ZB_TRANS_CHANNEL_BUSY_ERROR;

        /*TX is impossible*/
        ZB_MAC_SET_TX_INT_STATUS_BIT();
        ZB_MAC_SET_TRANS_INT();

        return;
    }

    set_tx_progress_status(1);
    err_code = gp_zboss_port_ftdf_instance->p_api->frameSend(gp_zboss_port_ftdf_instance->p_ctrl,
                                                             zb_buf_begin(buf), (zb_uint8_t)zb_buf_len(buf),
                                                             &tx_params);

    if (FSP_SUCCESS != err_code)
    {
        TRACE_MSG(TRACE_ERROR, "Error mac_osif_send_packet %d", (FMT__H, err_code));
        TRANS_CTX().tx_status = ZB_TRANS_CHANNEL_BUSY_ERROR;
        ZB_MAC_SET_TX_INT_STATUS_BIT();
        ZB_MAC_SET_TRANS_INT();

        /* clear flag otherwise radio's callback will never be invoked  */
        set_tx_progress_status(0);
    }
}

void mac_osif_trans_set_rx_on_off (int rx_on)
{
    fsp_err_t  err_code       = FSP_SUCCESS;
    zb_uint8_t tx_in_progress = 0;

    TRACE_MSG(TRACE_MAC1, "mac_osif_trans_set_rx_on_off %d", (FMT__D, rx_on));

    if (!rx_on)
    {
        ZB_RADIO_INT_DISABLE();
        tx_in_progress = get_tx_progress_status();
        ZB_RADIO_INT_ENABLE();

        /* enter radio into sleep mode only when radio is not transmitting a packet */
        if (!tx_in_progress)
        {
            err_code = gp_zboss_port_ftdf_instance->p_api->rxOffSet(gp_zboss_port_ftdf_instance->p_ctrl);
        }
    }
    else
    {
        err_code = gp_zboss_port_ftdf_instance->p_api->rxOnSet(gp_zboss_port_ftdf_instance->p_ctrl);
    }

    if (FSP_SUCCESS != err_code)
    {
        TRACE_MSG(TRACE_ERROR, "Error mac_osif_trans_set_rx_on_off %d", (FMT__H, err_code));
    }
}

zb_bool_t zb_transceiver_get_rx_on_off (void)
{
    bool rxState;
    gp_zboss_port_ftdf_instance->p_api->rxStateGet(gp_zboss_port_ftdf_instance->p_ctrl, &rxState);

    return rxState ? ZB_TRUE : ZB_FALSE;
}

zb_bool_t zb_transceiver_get_radio_on_off (void)
{
    bool idleState;
    gp_zboss_port_ftdf_instance->p_api->idleStateGet(gp_zboss_port_ftdf_instance->p_ctrl, &idleState);

    return idleState ? ZB_FALSE : ZB_TRUE;
}

void zb_transceiver_set_auto_ack (zb_bool_t auto_ack)
{
    fsp_err_t err_code;

    if (ZB_TRUE == auto_ack)
    {
        err_code =
            gp_zboss_port_ftdf_instance->p_api->autoImmAckEnable(gp_zboss_port_ftdf_instance->p_ctrl);
    }
    else
    {
        err_code =
            gp_zboss_port_ftdf_instance->p_api->autoImmAckDisable(gp_zboss_port_ftdf_instance->p_ctrl);
    }

    if (FSP_SUCCESS != err_code)
    {
        TRACE_MSG(TRACE_ERROR, "Error zb_transceiver_set_auto_ack %d", (FMT__H, err_code));
    }
}

void zb_transceiver_set_tx_power (zb_int8_t power)
{
    fsp_err_t err_code = gp_zboss_port_ftdf_instance->p_api->txPowerSet(gp_zboss_port_ftdf_instance->p_ctrl,
                                                                        power);
    if (FSP_SUCCESS != err_code)
    {
        TRACE_MSG(TRACE_ERROR, "Error zb_transceiver_set_tx_power %d", (FMT__H, err_code));
    }
}

void zb_transceiver_get_tx_power (zb_int8_t * power)
{
    fsp_err_t err_code = gp_zboss_port_ftdf_instance->p_api->txPowerGet(gp_zboss_port_ftdf_instance->p_ctrl,
                                                                        power);
    if (FSP_SUCCESS != err_code)
    {
        TRACE_MSG(TRACE_ERROR, "Error zb_transceiver_get_tx_power %d", (FMT__H, err_code));
    }
}

static zb_int16_t mac_get_received_data_status (zb_uint8_t * p_psdu, zb_uint8_t pending_bit)
{
    zb_int16_t status = MAC_SUCCESS;

#if defined ZB_ROUTER_ROLE
    zb_uint8_t * cmd_ptr;
    zb_mac_mhr_t mhr;

    TRACE_MSG(TRACE_MAC3, ">> mac_get_received_data_status", (FMT__0));

    /* Condition [a]
     * Return MAC_NO_DATA only in response to Data Request with Frame pending == 0.
     * In case of Frame pending == 1 and all other packets return MAC_SUCCESS.
     */
    cmd_ptr  = &(p_psdu[0]);
    cmd_ptr += zb_parse_mhr_ptr(&mhr, cmd_ptr);

    if ((ZB_FCF_GET_FRAME_TYPE(mhr.frame_control) == MAC_FRAME_COMMAND) &&
        (*cmd_ptr == MAC_CMD_DATA_REQUEST) && !pending_bit)
    {
        status = MAC_NO_DATA;
    }

#else                                  /* if !ZB_ROUTER_ROLE */

    /* Condition [b]
     * PB source matching has meaning for router role only. */

    ZVUNUSED(p_psdu);
    ZVUNUSED(pending_bit);
#endif                                 /* ZB_ROUTER_ROLE */

    TRACE_MSG(TRACE_MAC3, "<< mac_get_received_data_status %d", (FMT__D, status));

    return status;
}

static void disable_auto_ack(zb_uint8_t param)
{
    ZVUNUSED(param);
    zb_transceiver_set_auto_ack(ZB_FALSE);
}

static void received_cb (uint8_t * buf, uint8_t len, ftdf_rx_frame_param_t * params, ftdf_rx_status_t status)
{
    zb_bufid_t   buf_id;
    zb_uint8_t * b_p;
    zb_uint8_t * data_ptr;

    (void) status;

    /*  DROP packets with invalid length */
    if ((len < ZB_MAC_ACK_FRAME_LEN) || (len > MAX_PDU_LEN))
    {
        return;
    }

    TRACE_ENTER_INT();

    TRACE_MSG(TRACE_MAC1, ">> received_cb", (FMT__0));

    /*Packed received with correct CRC, PANID and address*/

    b_p = ZB_RING_BUFFER_PUT_RESERVE(&MAC_CTX().mac_rx_queue);
    if (b_p)
    {
        buf_id   = *b_p;
        data_ptr = zb_buf_initial_alloc(buf_id, len + ZB_MAC_EXTRA_DATA_SIZE);

        /*Copy received data*/
        ZB_MEMCPY(data_ptr, buf, len);

        /*Put LQI, RSSI*/
        ZB_MAC_SET_LQI(buf_id, params->lqi);
        ZB_MAC_SET_RSSI(buf_id, params->rssi);

        /* Put timestamp (usec) into the packet tail */
        *ZB_BUF_GET_PARAM(buf_id, zb_time_t) = (zb_time_t)params->rx_timestamp;

        /* Additional buffer status for Data Request command */
        zb_buf_set_status(buf_id, mac_get_received_data_status(buf, params->pending_bit));
        ZB_RING_BUFFER_FLUSH_PUT(&MAC_CTX().mac_rx_queue);
        ZB_MAC_SET_RX_INT_STATUS_BIT();
        ZB_MAC_SET_TRANS_INT();

        /* don't acknowledge future packets if we don't have memory to accept them */
        if (ZB_RING_BUFFER_IS_FULL(&MAC_CTX().mac_rx_queue))
        {
            /* Should not be called from ISR callback directly */
            ZB_SCHEDULE_CALLBACK(disable_auto_ack, 0);
        }

#ifdef ZB_USE_SLEEP
        zb_set_bits_within_group_from_isr(DATA_WAKE_BIT);
#endif
    }

    TRACE_LEAVE_INT();
}

static zb_uint8_t rm_ftdf_tx_status_to_zb_status (ftdf_tx_status_t status)
{
    switch (status)
    {
        case RM_FTDF_TX_STATUS_OK:
        {
            return ZB_TRANS_TX_OK;
        }

        case RM_FTDF_TX_STATUS_CHANNEL_BUSY:
        {
            return ZB_TRANS_CHANNEL_BUSY_ERROR;
        }

        case RM_FTDF_TX_STATUS_NO_ACK:
        {
            return ZB_TRANS_NO_ACK;
        }

        case RM_FTDF_TX_STATUS_UNDEFINED:
        default:
            ;
    }

    /* We do not have any "undefined" status in ZBOSS MAC TX status list, just return 0xFF */
    return ZB_UINT8_MAX;
}

#define FRAME_PENDING_MASK    (0x10)

static void tx_complete_cb (const ftdf_tx_conf_t * tx_conf)
{
    TRACE_ENTER_INT();

    TRACE_MSG(TRACE_MAC1, ">> tx_complete_cb ", (FMT__0));

    if (RM_FTDF_TX_STATUS_OK == tx_conf->status)
    {
        zb_bool_t pend;

        /*Set MAC flags*/
        TRANS_CTX().tx_status      = ZB_TRANS_TX_OK;
        TRANS_CTX().tx_timestamp   = (zb_time_t)tx_conf->tx_timestamp;
        set_tx_progress_status(0);

        ZB_MAC_SET_TX_INT_STATUS_BIT();
        ZB_MAC_SET_TRANS_INT();

        if ((tx_conf->p_ack_psdu != NULL) && (tx_conf->ack_psdu_length == ZB_MAC_TX_ACK_FRAME_LEN))
        {
            uint16_t fcf = (uint16_t) (tx_conf->p_ack_psdu[0] | tx_conf->p_ack_psdu[1] << 8);
            pend = ZB_U2B(fcf & FRAME_PENDING_MASK);
            if (pend)
            {
                TRACE_MSG(TRACE_MACLL3, "TX ok, ACK received, pending", (FMT__0));
                ZB_MAC_SET_ACK_RECEIVED(1);
            }
            else
            {
                TRACE_MSG(TRACE_MACLL3, "TX ok, ACK received, no pending", (FMT__0));
                ZB_MAC_SET_ACK_RECEIVED(0);
            }

            TRANS_CTX().tx_status = 0;
        }
    }
    else
    {
        TRACE_MSG(TRACE_ERROR, "mac_transmit_failed, %d ", (FMT__H, tx_conf->status));
        set_tx_progress_status(0);
        TRANS_CTX().failed_tx++;
        TRANS_CTX().tx_status = rm_ftdf_tx_status_to_zb_status(tx_conf->status);
        ZB_MAC_SET_TX_INT_STATUS_BIT();
        ZB_MAC_SET_TRANS_INT();
    }

    TRACE_LEAVE_INT();
}

static void ed_scan_complete_cb (fsp_err_t status, int8_t max_rssi, uint8_t ed_value)
{
    ZVUNUSED(max_rssi);
    BaseType_t          xHigherPriorityTaskWoken = pdFALSE;
    zb_ed_scan_result_t result = {.RetCode = status, .EDValue = ed_value};
    (void) xQueueOverwriteFromISR(get_ctx()->ed_queue, &result, &xHigherPriorityTaskWoken);
    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}

void zb_osif_radio_api_init (void)
{
    fsp_err_t err_code;

    err_code = gp_zboss_port_ftdf_instance->p_api->open(gp_zboss_port_ftdf_instance->p_ctrl,
                                                        gp_zboss_port_ftdf_instance->p_cfg);
    if (FSP_SUCCESS != err_code)
    {
        TRACE_MSG(TRACE_ERROR, "Radio API initialization error with code %d", (FMT__H, err_code));
    }
}

void zb_mac_transport_init (void)
{
    fsp_err_t err_code;

    get_ctx()->callbacks.rx_complete      = &received_cb;
    get_ctx()->callbacks.tx_complete      = &tx_complete_cb;
    get_ctx()->callbacks.ed_scan_complete = &ed_scan_complete_cb;

    get_ctx()->stack_id = RM_FTDF_STACK_ID_ZB;

    get_ctx()->ed_queue = xQueueCreate(1, sizeof(zb_ed_scan_result_t));
    ZB_ASSERT(get_ctx()->ed_queue);

    err_code =
        gp_zboss_port_ftdf_instance->p_api->callbackSet(gp_zboss_port_ftdf_instance->p_ctrl,
                                                        &(get_ctx()->callbacks));
    if (FSP_SUCCESS != err_code)
    {
        TRACE_MSG(TRACE_ERROR, "FTDF callbacks update error with code %d", (FMT__H, err_code));
    }

    err_code = gp_zboss_port_ftdf_instance->p_api->ccaConfig(gp_zboss_port_ftdf_instance->p_ctrl,
                                                             DEFAULT_CCA_MODE, CCA_TIME_US,
                                                             ZBOSS_PORT_CFG_FTDF_DEFAULT_CCA_THRESHOLD);
    if (FSP_SUCCESS != err_code)
    {
        TRACE_MSG(TRACE_ERROR, "FTDF CCA configuration error with code %d", (FMT__H, err_code));
    }

    zb_transceiver_set_short_addr(0xffff);
}

zb_time_t osif_transceiver_time_get (void)
{
    /* The value is used by the NCP device after being converted from usec to msec */
    return (zb_time_t) (((uint64_t) xTaskGetTickCount() * 1000000ULL) / configTICK_RATE_HZ);
}