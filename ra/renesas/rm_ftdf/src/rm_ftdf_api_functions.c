/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/***********************************************************************************************************************
 * Includes   <System Includes> , "Project Includes"
 ***********************************************************************************************************************/
#include "rm_ftdf_api_functions.h"
#include "rm_ftdf_api_mailbox_structs.h"
#include "bsp_api.h"
#include "hci_mailbox.h"
#include "mbox_ipc.h"

/***********************************************************************************************************************
 * Private global variables and functions
 ***********************************************************************************************************************/

#define TEST_MBOX_BUF_LEN         (MBOX_BUFFER_SIZE - 8)
#define NUM_OF_RX_BUFFERS         (3)

/* Total memory required: mailbox header + Tx + Rx buffers + Ack */
#define FTDF_BUFFER_SIZE          (TEST_MBOX_BUF_LEN + MAX_PDU_LEN + (MAX_PDU_LEN * NUM_OF_RX_BUFFERS) + MAX_PDU_LEN)

#if BSP_MCU_GROUP_RA6B1
 #define CM_LL_TIMER_30_M1_REG    (*(volatile uint32_t *) (0x50001010))
#endif

static uint8_t ftdf_mbox_buffer[FTDF_BUFFER_SIZE];

typedef struct st_ftdf_ctx
{
    ftdf_event_mailbox_t * g_event_data;
    const uint8_t        * original_tx_payload_ptr;
    int8_t                 min_tx_power;
    int8_t                 max_tx_power;
} ftdf_ctx_t;

static ftdf_ctx_t     rm_ftdf_ctx = {0};
static bool           rm_ftdf_wait_for_mbox_tx_complete = false;
static hci_mbox_err_t mbox_tx_write_err                 = HCI_MBOX_NO_ERROR;

static void rm_ftdf_mbox_tx_complete_cb (uint8_t status)
{
    FSP_PARAMETER_NOT_USED(status);
    rm_ftdf_wait_for_mbox_tx_complete = false;
}

static void rm_ftdf_mailbox_write (const uint8_t * cmd, uint16_t cmd_len)
{
    rm_ftdf_wait_for_mbox_tx_complete = true;
    mbox_tx_write_err                 = hci_mbox_host_write(MBOX_PROTO_FTDF, cmd, cmd_len, rm_ftdf_mbox_tx_complete_cb);
    while (rm_ftdf_wait_for_mbox_tx_complete)
    {
        // Wait for the transmit to complete
    }
}

fsp_err_t rm_ftdf_init (void)
{
    uint32_t timeout = 10;

    /* Verify that cmac is active. */
    while (!bsp_cmac_is_active() && timeout)
    {
        R_BSP_SoftwareDelay(10, BSP_DELAY_UNITS_MILLISECONDS);
        timeout--;
    }

    FSP_ERROR_RETURN(0 != timeout, FSP_ERR_NOT_INITIALIZED);

    // Dedicate a memory for mbox buffer
    rm_ftdf_ctx.g_event_data = (ftdf_event_mailbox_t *) ftdf_mbox_buffer;

    /* Initialize Mbox interface. */
    hci_mbox_host_init(MBOX_PROTO_FTDF, NULL);

    /* NOTE: This is a workaround to avoid CMAC startup HF */
    R_BSP_SoftwareDelay(10, BSP_DELAY_UNITS_MILLISECONDS);

    /* Arm read for first event from controller. */
    hci_mbox_host_read(MBOX_PROTO_FTDF, (uint8_t *) rm_ftdf_ctx.g_event_data, rm_ftdf_mailbox_rx_complete);

    rm_ftdf_buffers_init((uint8_t *) ftdf_mbox_buffer + TEST_MBOX_BUF_LEN);

    return FSP_SUCCESS;
}

// Set PAN ID for 802.15.4 address filtering
void rm_ftdf_set_pan_id (rm_ftdf_instance_t * aInstance, uint16_t panId)
{
    // Prepare parameters for set PAN ID command
    static ftdf_command_mailbox_t cmdMailbox = {0};

    cmdMailbox.cmd = CMD_SET_PAN_ID;
    cmdMailbox.params.s_setPanIdParams.instance = aInstance;
    cmdMailbox.params.s_setPanIdParams.panId    = panId;
    cmdMailbox.message_length = sizeof(ftdf_command_mailbox_t);
    rm_ftdf_mailbox_write((uint8_t *) &cmdMailbox, cmdMailbox.message_length);
}

// Set a short address for 802.15.4 address filtering.
void rm_ftdf_set_short_address (rm_ftdf_instance_t * aInstance, uint16_t shortAddr)
{
    // Prepare parameters for set short address command
    static ftdf_command_mailbox_t cmdMailbox = {0};

    cmdMailbox.cmd = CMD_SET_SHORT_ADDRESS;
    cmdMailbox.params.s_setShortAddrParams.instance  = aInstance;
    cmdMailbox.params.s_setShortAddrParams.shortAddr = shortAddr;
    cmdMailbox.message_length = sizeof(ftdf_command_mailbox_t);
    rm_ftdf_mailbox_write((uint8_t *) &cmdMailbox, cmdMailbox.message_length);
}

// Set long address for 802.15.4 address filtering.
void rm_ftdf_set_long_address (rm_ftdf_instance_t * aInstance, const uint8_t * longAddr)
{
    // Prepare parameters for set long address command
    static ftdf_command_mailbox_t cmdMailbox = {0};

    cmdMailbox.cmd = CMD_SET_LONG_ADDRESS;
    cmdMailbox.params.s_setLongAddrParams.instance = aInstance;
    memcpy(cmdMailbox.params.s_setLongAddrParams.longAddr, longAddr, LONG_ADDR_LEN);
    cmdMailbox.message_length = sizeof(ftdf_command_mailbox_t);
    rm_ftdf_mailbox_write((uint8_t *) &cmdMailbox, cmdMailbox.message_length);
}

// Gets the factory-assigned IEEE EUI-64 for the SOC.
// This function was not tested yet.
void rm_ftdf_get_ieee_eui64 (rm_ftdf_instance_t * aInstance, uint8_t * aIeeeEui64)
{
    static ftdf_command_mailbox_t cmdMailbox = {0};

    // Initialize the parameters structure
    memset(&cmdMailbox.params.s_getIeeeEui64Params, 0, sizeof(cmdMailbox.params.s_getIeeeEui64Params));
    if (aIeeeEui64 == NULL)
    {

        // Handle allocation failure (e.g., logging an error, returning, etc.)
        return;                        // or handle the error appropriately
    }

    cmdMailbox.cmd = CMD_GET_IEEE_EUI64;
    cmdMailbox.params.s_getIeeeEui64Params.instance = aInstance;

    // Copy the data from aIeeeEui64 to the fixed-size array in cmdMailbox
    memcpy(cmdMailbox.params.s_getIeeeEui64Params.ieeeEui64, aIeeeEui64, IEEE_EUI64_LEN);
    cmdMailbox.message_length = sizeof(ftdf_command_mailbox_t);

    rm_ftdf_mailbox_write((uint8_t *) &cmdMailbox, cmdMailbox.message_length);
}

// When enabled, all PAN ID and addresses should be accepted
void rm_ftdf_set_promiscuous_mode (rm_ftdf_instance_t * aInstance, bool promiscuousMode)
{
    // Prepare parameters for set promiscuous mode command
    static ftdf_command_mailbox_t cmdMailbox = {0};

    cmdMailbox.cmd = CMD_SET_PROMISCUOUS_MODE;
    cmdMailbox.params.s_promiscuousModeParams.instance = aInstance;
    cmdMailbox.params.s_promiscuousModeParams.enable   = promiscuousMode;
    cmdMailbox.message_length = sizeof(ftdf_command_mailbox_t);
    rm_ftdf_mailbox_write((uint8_t *) &cmdMailbox, cmdMailbox.message_length);
}

// Enable or disable CSL receiver. Use for generating enhanced ACKs
ftdf_status_t rm_ftdf_enable_csl (rm_ftdf_instance_t * ftdfInstance,
                                  uint32_t             aCslPeriod,
                                  uint16_t             aShortAddr,
                                  const uint8_t      * aLongAddr)
{
    // Prepare parameters for enable CSL command
    static ftdf_command_mailbox_t cmdMailbox = {0};

    cmdMailbox.cmd = CMD_ENABLE_CSL;
    cmdMailbox.params.s_enableCslParams.instance  = ftdfInstance;
    cmdMailbox.params.s_enableCslParams.cslPeriod = aCslPeriod;
    cmdMailbox.params.s_enableCslParams.shortAddr = aShortAddr;
    memcpy(cmdMailbox.params.s_enableCslParams.extAddr, aLongAddr, EXT_ADDR_LEN);
    cmdMailbox.message_length = sizeof(ftdf_command_mailbox_t);

    rm_ftdf_mailbox_write((uint8_t *) &cmdMailbox, cmdMailbox.message_length);

    return FTDF_SUCCESS;
}

// [in] aCslSampleTimeUs The next sample time, in microseconds
void rm_ftdf_update_csl_sample_time (rm_ftdf_instance_t * aInstance, uint32_t aCslSampleTimeUs)
{
    // Prepare parameters for update CSL sample time command
    static ftdf_command_mailbox_t cmdMailbox = {0};

    cmdMailbox.cmd = CMD_UPDATE_CSL_SAMPLE_TIME;
    cmdMailbox.params.s_updateCslSampleTimeParams.instance      = aInstance;
    cmdMailbox.params.s_updateCslSampleTimeParams.cslSampleTime = aCslSampleTimeUs;
    cmdMailbox.message_length = sizeof(ftdf_command_mailbox_t);

    rm_ftdf_mailbox_write((uint8_t *) &cmdMailbox, cmdMailbox.message_length);
}

ftdf_status_t rm_ftdf_add_src_match_short_entry (rm_ftdf_instance_t * aInstance, uint16_t shortAddr, bool pendingBit)
{
    // Prepare parameters for address source match short entry command
    static ftdf_command_mailbox_t cmdMailbox = {0};

    cmdMailbox.cmd = CMD_ADD_SOURCE_MATCH_SHORT_ENTRY;
    cmdMailbox.params.s_addSrcMatchShortEntryParams.instance     = aInstance;
    cmdMailbox.params.s_addSrcMatchShortEntryParams.shortAddress = shortAddr;
    cmdMailbox.params.s_addSrcMatchShortEntryParams.dataPending  = pendingBit;
    cmdMailbox.message_length = sizeof(ftdf_command_mailbox_t);

    rm_ftdf_mailbox_write((uint8_t *) &cmdMailbox, cmdMailbox.message_length);

    return FTDF_SUCCESS;
}

ftdf_status_t rm_ftdf_add_src_match_ext_entry (rm_ftdf_instance_t * aInstance, const uint8_t * aMacAddr)
{
    // Prepare parameters for address source match external entry command
    static ftdf_command_mailbox_t cmdMailbox = {0};

    cmdMailbox.cmd = CMD_ADD_SOURCE_MATCH_EXTERNAL_ENTRY;
    cmdMailbox.params.s_addSrcMatchExtEntryParams.instance = aInstance;
    memcpy(cmdMailbox.params.s_addSrcMatchExtEntryParams.extAddress, aMacAddr, EXT_ADDR_LEN);
    cmdMailbox.message_length = sizeof(ftdf_command_mailbox_t);

    rm_ftdf_mailbox_write((uint8_t *) &cmdMailbox, cmdMailbox.message_length);

    return FTDF_SUCCESS;
}

ftdf_status_t rm_ftdf_clear_src_match_short_entry (rm_ftdf_instance_t * aInstance, uint16_t shortAddr)
{
    // Prepare parameters for clear source match short entry command
    static ftdf_command_mailbox_t cmdMailbox = {0};

    cmdMailbox.cmd = CMD_CLEAR_SOURCE_MATCH_SHORT_ENTRY;
    cmdMailbox.params.s_clearSrcMatchShortEntryParams.instance     = aInstance;
    cmdMailbox.params.s_clearSrcMatchShortEntryParams.shortAddress = shortAddr;
    cmdMailbox.message_length = sizeof(ftdf_command_mailbox_t);

    rm_ftdf_mailbox_write((uint8_t *) &cmdMailbox, cmdMailbox.message_length);

    return FTDF_SUCCESS;
}

ftdf_status_t rm_ftdf_clear_src_match_ext_entry (rm_ftdf_instance_t * aInstance, const uint8_t * aMacAddr)
{
    // Prepare parameters for clear source match external entry command
    static ftdf_command_mailbox_t cmdMailbox = {0};

    cmdMailbox.cmd = CMD_CLEAR_SOURCE_MATCH_EXTERNAL_ENTRY;
    cmdMailbox.params.s_clearSrcMatchExtEntryParams.instance = aInstance;
    memcpy(cmdMailbox.params.s_clearSrcMatchExtEntryParams.extAddress, aMacAddr, EXT_ADDR_LEN);
    cmdMailbox.message_length = sizeof(ftdf_command_mailbox_t);

    rm_ftdf_mailbox_write((uint8_t *) &cmdMailbox, cmdMailbox.message_length);

    return FTDF_SUCCESS;
}

ftdf_status_t rm_ftdf_energy_scan (rm_ftdf_instance_t * aInstance, uint8_t aScanChannel, uint16_t aScanDurationMs)
{
    // Prepare parameters for energy scan command
    static ftdf_command_mailbox_t cmdMailbox = {0};

    cmdMailbox.cmd = CMD_ENERGY_SCAN;
    cmdMailbox.params.s_energyScanParams.instance     = aInstance;
    cmdMailbox.params.s_energyScanParams.scanChannel  = aScanChannel;
    cmdMailbox.params.s_energyScanParams.scanDuration = aScanDurationMs;
    cmdMailbox.message_length = sizeof(ftdf_command_mailbox_t);

    rm_ftdf_mailbox_write((uint8_t *) &cmdMailbox, cmdMailbox.message_length);

    return FTDF_SUCCESS;
}

ftdf_status_t rm_ftdf_transmit (rm_ftdf_instance_t * aInstance, ftdf_radio_frame_t * txFrame)
{
    // Prepare parameters for a transmit command
    static ftdf_command_mailbox_t cmdMailbox = {0};

    cmdMailbox.cmd = CMD_TRANSMIT;
    cmdMailbox.params.s_transmitParams.instance = aInstance;
    cmdMailbox.message_length = sizeof(ftdf_command_mailbox_t);

    // Allocate and copy the PSDU
    rm_ftdf_ctx.original_tx_payload_ptr = txFrame->mPsdu;

    cmdMailbox.params.s_transmitParams.txFrame.mPsdu      = txFrame->mPsdu;
    cmdMailbox.params.s_transmitParams.txFrame.mLength    = txFrame->mLength;
    cmdMailbox.params.s_transmitParams.txFrame.mChannel   = txFrame->mChannel;
    cmdMailbox.params.s_transmitParams.txFrame.mRadioType = txFrame->mRadioType;

    memcpy(&cmdMailbox.params.s_transmitParams.txFrame.mInfo.mTxInfo, &txFrame->mInfo.mTxInfo,
           sizeof(txFrame->mInfo.mTxInfo));

    rm_ftdf_mailbox_write((uint8_t *) &cmdMailbox, cmdMailbox.message_length);

    return FTDF_SUCCESS;
}

ftdf_status_t rm_ftdf_receive_at (rm_ftdf_instance_t * aInstance,
                                  uint8_t              aChannel,
                                  uint32_t             aStartUs,
                                  uint32_t             aDurationUs)
{
    // Prepare parameters for receiveAt command
    static ftdf_command_mailbox_t cmdMailbox = {0};

    cmdMailbox.cmd = CMD_RECEIVE_AT;
    cmdMailbox.params.s_receiveAtParams.instance = aInstance;
    cmdMailbox.params.s_receiveAtParams.channel  = aChannel;
    cmdMailbox.params.s_receiveAtParams.start    = aStartUs;
    cmdMailbox.params.s_receiveAtParams.duration = aDurationUs;
    cmdMailbox.message_length = sizeof(ftdf_command_mailbox_t);

    rm_ftdf_mailbox_write((uint8_t *) &cmdMailbox, cmdMailbox.message_length);

    return FTDF_SUCCESS;
}

ftdf_status_t rm_ftdf_receive (rm_ftdf_instance_t * aInstance, uint8_t aChannel)
{
    // Prepare parameters for receive command
    static ftdf_command_mailbox_t cmdMailbox = {0};

    cmdMailbox.cmd = CMD_RECEIVE;
    cmdMailbox.params.s_receiveParams.instance = aInstance;
    cmdMailbox.params.s_receiveParams.channel  = aChannel;
    cmdMailbox.message_length = sizeof(ftdf_command_mailbox_t);

    rm_ftdf_mailbox_write((uint8_t *) &cmdMailbox, cmdMailbox.message_length);

    return FTDF_SUCCESS;
}

// This function is called for disabling a previous receive command. It used mainly for sleepy devices
ftdf_status_t rm_ftdf_radio_sleep (rm_ftdf_instance_t * aInstance)
{
    // Prepare parameters for receive command
    static ftdf_command_mailbox_t cmdMailbox = {0};

    cmdMailbox.cmd = CMD_RADIO_SLEEP;
    cmdMailbox.params.s_radioSleepParams.instance = aInstance;
    cmdMailbox.message_length = sizeof(ftdf_command_mailbox_t);

    rm_ftdf_mailbox_write((uint8_t *) &cmdMailbox, cmdMailbox.message_length);

    return FTDF_SUCCESS;
}

ftdf_status_t rm_ftdf_configure (ftdf_radio_config_t * config)
{
    // Prepare parameters for configure command
    static ftdf_command_mailbox_t cmdMailbox = {0};

    cmdMailbox.cmd = CMD_CONFIGURE;
    cmdMailbox.params.s_configureParams.config.ccaThresholdDbm     = config->ccaThresholdDbm;
    cmdMailbox.params.s_configureParams.config.ccaDuration         = config->ccaDuration;
    cmdMailbox.params.s_configureParams.config.autoAckMode         = config->autoAckMode;
    cmdMailbox.params.s_configureParams.config.framePendingGenMode = config->framePendingGenMode;
    cmdMailbox.params.s_configureParams.config.ccaMode             = config->ccaMode;
    cmdMailbox.params.s_configureParams.config.rxSensitivityDbm    = config->rxSensitivityDbm;
    cmdMailbox.params.s_configureParams.config.rxRadioDuration     = config->rxRadioDuration;
    cmdMailbox.message_length = sizeof(ftdf_command_mailbox_t);

    rm_ftdf_mailbox_write((uint8_t *) &cmdMailbox, cmdMailbox.message_length);

    return FTDF_SUCCESS;
}

/*******************************************************************************************************************//**
 * Send a command to configure Link Metrics information for Enhanced ACKs.
 *
 * @param[in] ftdfInstance      Pointer to the FTDF instance
 * @param[in] link_metrics_flags Internal bitmask of requested Link Metrics
 * @param[in] short_addr        Short address of the node requesting Link Metrics
 * @param[in] ext_addr          Extended address of the node requesting Link Metrics
 *
 * @retval FTDF_SUCCESS The command was issued successfully.
 **********************************************************************************************************************/
ftdf_status_t rm_ftdf_set_link_metrics(rm_ftdf_instance_t * ftdfInstance,
                                        uint8_t              link_metrics_flags,
                                        uint16_t             short_addr,
                                        const uint8_t * ext_addr)
{
    // Prepare parameters for set LinkMetricsConfigParam
    static ftdf_command_mailbox_t cmdMailbox = {0};

    cmdMailbox.cmd = CMD_SET_LINK_METRICS;
    cmdMailbox.params.s_setLinkMetricsConfigParams.instance         = ftdfInstance;
    cmdMailbox.params.s_setLinkMetricsConfigParams.linkMetricsFlags = link_metrics_flags;
    cmdMailbox.params.s_setLinkMetricsConfigParams.shortAddress     = short_addr;
    cmdMailbox.message_length = sizeof(ftdf_command_mailbox_t);

    memcpy(cmdMailbox.params.s_setLinkMetricsConfigParams.extAddr, ext_addr,
           sizeof(cmdMailbox.params.s_setLinkMetricsConfigParams.extAddr));

    rm_ftdf_mailbox_write((uint8_t *) &cmdMailbox, cmdMailbox.message_length);

    return FTDF_SUCCESS;
}

void rm_ftdf_set_mac_key (rm_ftdf_instance_t   * ftdfInstance,
                          uint8_t                aKeyIdMode,
                          uint8_t                aKeyId,
                          const ftdf_mac_key_t * aPrevKey,
                          const ftdf_mac_key_t * aCurrKey,
                          const ftdf_mac_key_t * aNextKey /*, ftdfRadioKeyType aKeyType*/)
{
    // Prepare parameters for set MAC key command
    static ftdf_command_mailbox_t cmdMailbox = {0};

    cmdMailbox.cmd = CMD_SET_MAC_KEY;
    cmdMailbox.params.s_setMacKeyParams.instance  = ftdfInstance;
    cmdMailbox.params.s_setMacKeyParams.keyIdMode = aKeyIdMode;
    cmdMailbox.params.s_setMacKeyParams.keyId     = aKeyId;
    memcpy(&cmdMailbox.params.s_setMacKeyParams.prevKey, aPrevKey->m8, RM_FTDF_MAC_KEY_SIZE);
    memcpy(&cmdMailbox.params.s_setMacKeyParams.currKey, aCurrKey->m8, RM_FTDF_MAC_KEY_SIZE);
    memcpy(&cmdMailbox.params.s_setMacKeyParams.nextKey, aNextKey->m8, RM_FTDF_MAC_KEY_SIZE);
    cmdMailbox.message_length = sizeof(ftdf_command_mailbox_t);

    rm_ftdf_mailbox_write((uint8_t *) &cmdMailbox, cmdMailbox.message_length);
}

ftdf_status_t rm_ftdf_set_channel_target_power (rm_ftdf_instance_t * aInstance,
                                                uint8_t              aChannel,
                                                int16_t              aTargetPowerCdbm)
{
    // Prepare parameters for set channel target power command
    static ftdf_command_mailbox_t cmdMailbox = {0};

    cmdMailbox.cmd = CMD_SET_CHANNEL_TARGET_POWER;
    cmdMailbox.params.s_setChannelTargetPowerParams.instance    = aInstance;
    cmdMailbox.params.s_setChannelTargetPowerParams.channel     = aChannel;
    cmdMailbox.params.s_setChannelTargetPowerParams.targetPower = aTargetPowerCdbm;
    cmdMailbox.message_length = sizeof(ftdf_command_mailbox_t);

    rm_ftdf_mailbox_write((uint8_t *) &cmdMailbox, cmdMailbox.message_length);

    return FTDF_SUCCESS;
}

uint32_t rm_ftdf_radio_get_now (rm_ftdf_instance_t * aInstance)
{
    FSP_PARAMETER_NOT_USED(aInstance);
    uint32_t timerValue         = CM_LL_TIMER_30_M1_REG; // The timer operates at 2 MHz, meaning each clock tick represents 0.5 microseconds.
    uint32_t timeInMicroseconds = timerValue / 2;        // Divide by 2 for conversion from 2 MHz ticks to microseconds.
    return timeInMicroseconds;
}

void rm_ftdf_radio_set_mac_frame_counter (rm_ftdf_instance_t * aInstance, uint32_t aMacFrameCounter)
{
    // Prepare parameters for set MAC frame counter command
    static ftdf_command_mailbox_t cmdMailbox = {0};

    cmdMailbox.cmd = CMD_SET_MAC_FRAME_COUNTER;
    cmdMailbox.params.s_setMacFrameCounterParams.instance        = aInstance;
    cmdMailbox.params.s_setMacFrameCounterParams.macFrameCounter = aMacFrameCounter;
    cmdMailbox.message_length = sizeof(ftdf_command_mailbox_t);

    rm_ftdf_mailbox_write((uint8_t *) &cmdMailbox, cmdMailbox.message_length);
}

void rm_ftdf_get_radio_tx_pwr_limits (rm_ftdf_instance_t * aInstance, int8_t * aMaxTxPwrDbm, int8_t * aMinTxPwrDbm)
{
    FSP_PARAMETER_NOT_USED(aInstance);
    *aMaxTxPwrDbm = rm_ftdf_ctx.max_tx_power;
    *aMinTxPwrDbm = rm_ftdf_ctx.min_tx_power;
}

void rm_ftdf_event_trace_init (void * instance, void * const p_buffer, uint32_t buffer_size, uint8_t debug_level)
{
    static ftdf_command_mailbox_t cmdMailbox = {0};

    cmdMailbox.cmd = CMD_EVENT_TRACE_INIT;
    cmdMailbox.params.s_eventTraceInitParams.instance    = instance;
    cmdMailbox.params.s_eventTraceInitParams.bufferAddr  = p_buffer;
    cmdMailbox.params.s_eventTraceInitParams.bufferSize  = buffer_size;
    cmdMailbox.params.s_eventTraceInitParams.debug_level = debug_level;
    cmdMailbox.message_length = (uint16_t) sizeof(ftdf_command_mailbox_t);

    rm_ftdf_mailbox_write((uint8_t *) &cmdMailbox, cmdMailbox.message_length);
}

void rm_ftdf_buffers_init (void * const p_buffer)
{
    static ftdf_command_mailbox_t cmdMailbox = {0};

    cmdMailbox.cmd = CMD_INIT;
    cmdMailbox.params.s_buffersInitParams.BufferAddr     = p_buffer;
    cmdMailbox.params.s_buffersInitParams.minTxPowerAddr = &rm_ftdf_ctx.min_tx_power;
    cmdMailbox.params.s_buffersInitParams.maxTxPowerAddr = &rm_ftdf_ctx.max_tx_power;
    cmdMailbox.message_length = (uint16_t) sizeof(ftdf_command_mailbox_t);

    rm_ftdf_mailbox_write((uint8_t *) &cmdMailbox, cmdMailbox.message_length);
}

void rm_ftdf_cmd_de_init (void)
{
    static ftdf_command_mailbox_t cmdMailbox = {0};

    cmdMailbox.cmd            = CMD_DE_INIT;
    cmdMailbox.message_length = sizeof(ftdf_command_mailbox_t);

    rm_ftdf_mailbox_write((uint8_t *) &cmdMailbox, cmdMailbox.message_length);
}

void BSP_WEAK_REFERENCE rm_ftdf_energy_scan_done_isr (rm_ftdf_instance_t * p_ftdfInstance, int8_t aEnergyScanMaxRssiDbm)
{
    // Define rm_ftdf_energy_scan_done_isr in user application
    FSP_PARAMETER_NOT_USED(p_ftdfInstance);
    FSP_PARAMETER_NOT_USED(aEnergyScanMaxRssiDbm);
}

void BSP_WEAK_REFERENCE rm_ftdf_tx_done_isr (rm_ftdf_instance_t * p_ftdfInstance,
                                             ftdf_radio_frame_t * p_txFrame,
                                             ftdf_radio_frame_t * p_aAckFrame,
                                             ftdf_status_t        ftdfError)
{
    // Define rm_ftdf_tx_done_isr in user application
    FSP_PARAMETER_NOT_USED(p_ftdfInstance);
    FSP_PARAMETER_NOT_USED(p_txFrame);
    FSP_PARAMETER_NOT_USED(p_aAckFrame);
    FSP_PARAMETER_NOT_USED(ftdfError);
}

void BSP_WEAK_REFERENCE rm_ftdf_receive_done_isr (rm_ftdf_instance_t * p_ftdfInstance,
                                                  ftdf_radio_frame_t * p_rxFrame,
                                                  ftdf_status_t        ftdfError)
{
    // Define rm_ftdf_receive_done_isr in user application
    FSP_PARAMETER_NOT_USED(p_ftdfInstance);
    FSP_PARAMETER_NOT_USED(p_rxFrame);
    FSP_PARAMETER_NOT_USED(ftdfError);
}

/**
 * Interactions with Mailbox
 */

static void rm_ftdf_parse_mbox_evt_message (ftdf_event_mailbox_t * mbox_buffer)
{
    ftdf_event_mailbox_t * mbox_data = mbox_buffer;
    ftdf_radio_frame_t     txFrame   = {0};
    ftdf_radio_frame_t     rxFrame   = {0};
    ftdf_status_t          status;
    rm_ftdf_instance_t   * instance;
    ftdf_radio_frame_t     ackFrame = {0};
    int8_t                 energyScanMaxRssi;

    switch (mbox_data->event)
    {
        case EVENT_TX_DONE:
        {
            status   = mbox_data->params.s_txDoneParams.error;
            instance = mbox_data->params.s_txDoneParams.instance;

            txFrame.mChannel   = mbox_data->params.s_txDoneParams.txFrame.mChannel;
            txFrame.mLength    = mbox_data->params.s_txDoneParams.txFrame.mLength;
            txFrame.mRadioType = mbox_data->params.s_txDoneParams.txFrame.mRadioType;
            txFrame.mPsdu      = rm_ftdf_ctx.original_tx_payload_ptr;

            memcpy(&txFrame.mInfo.mTxInfo, &mbox_data->params.s_txDoneParams.txFrame.mInfo.mTxInfo,
                   sizeof(mbox_data->params.s_txDoneParams.txFrame.mInfo.mTxInfo));

            ackFrame.mChannel   = mbox_data->params.s_txDoneParams.ackFrame.mChannel;
            ackFrame.mLength    = mbox_data->params.s_txDoneParams.ackFrame.mLength;
            ackFrame.mRadioType = mbox_data->params.s_txDoneParams.ackFrame.mRadioType;
            ackFrame.mPsdu      = NULL;
            if (mbox_data->params.s_txDoneParams.ackFrame.mPsdu)
            {
                ackFrame.mPsdu = mbox_data->params.s_txDoneParams.ackFrame.mPsdu;
            }

            memcpy(&ackFrame.mInfo.mRxInfo, &mbox_data->params.s_txDoneParams.ackFrame.mInfo.mRxInfo,
                   sizeof(mbox_data->params.s_txDoneParams.ackFrame.mInfo.mRxInfo));
            rm_ftdf_tx_done_isr(instance, &txFrame, &ackFrame, status);
            break;
        }

        case EVENT_RECEIVE_DONE:
        {
            status             = mbox_data->params.s_receiveDoneParams.error;
            instance           = mbox_data->params.s_receiveDoneParams.instance;
            rxFrame.mChannel   = mbox_data->params.s_receiveDoneParams.rxFrame.mChannel;
            rxFrame.mLength    = mbox_data->params.s_receiveDoneParams.rxFrame.mLength;
            rxFrame.mRadioType = mbox_data->params.s_receiveDoneParams.rxFrame.mRadioType;
            memcpy(&rxFrame.mInfo.mRxInfo, &mbox_data->params.s_receiveDoneParams.rxFrame.mInfo.mRxInfo,
                   sizeof(mbox_data->params.s_receiveDoneParams.rxFrame.mInfo.mRxInfo));

            rxFrame.mPsdu = NULL;
            if (mbox_data->params.s_receiveDoneParams.rxFrame.mPsdu)
            {
                ftdf_rx_buffer_t * local_rx_buffer =
                    (ftdf_rx_buffer_t *) mbox_data->params.s_receiveDoneParams.rxFrame.mPsdu;
                local_rx_buffer->free = true;
                rxFrame.mPsdu         = mbox_data->params.s_receiveDoneParams.rxFrame.mPsdu;
            }

            rm_ftdf_receive_done_isr(instance, &rxFrame, status);
            break;
        }

        case EVENT_ENERGY_SCAN_DONE:
        {
            instance          = mbox_data->params.s_energyScanDoneParams.instance;
            energyScanMaxRssi = mbox_data->params.s_energyScanDoneParams.energyScanMaxRssi;
            rm_ftdf_energy_scan_done_isr(instance, energyScanMaxRssi);
            break;
        }
    }
}

void rm_ftdf_mailbox_rx_complete (const uint8_t * buf, uint16_t len)
{
    FSP_PARAMETER_NOT_USED(buf);
    FSP_PARAMETER_NOT_USED(len);

    rm_ftdf_parse_mbox_evt_message(rm_ftdf_ctx.g_event_data);

    /* Re-arm read for next event. */
    hci_mbox_host_read(MBOX_PROTO_FTDF, (uint8_t *) rm_ftdf_ctx.g_event_data, rm_ftdf_mailbox_rx_complete);
}
