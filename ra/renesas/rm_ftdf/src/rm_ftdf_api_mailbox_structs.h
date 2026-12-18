/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#ifndef RM_FTDF_API_MAILBOX_STRUCTS_H
#define RM_FTDF_API_MAILBOX_STRUCTS_H

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

#include "rm_ftdf_api_functions.h"
#include "bsp_api.h"

/**********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/

/*Define command types*/
typedef enum e_ftdf_command_type
{
    CMD_SET_PAN_ID,
    CMD_SET_SHORT_ADDRESS,
    CMD_SET_LONG_ADDRESS,
    CMD_GET_IEEE_EUI64,
    CMD_SET_PROMISCUOUS_MODE,
    CMD_ENABLE_CSL,
    CMD_UPDATE_CSL_SAMPLE_TIME,
    CMD_ADD_SOURCE_MATCH_SHORT_ENTRY,
    CMD_ADD_SOURCE_MATCH_EXTERNAL_ENTRY,
    CMD_CLEAR_SOURCE_MATCH_SHORT_ENTRY,
    CMD_CLEAR_SOURCE_MATCH_EXTERNAL_ENTRY,
    CMD_ENERGY_SCAN,
    CMD_TRANSMIT,
    CMD_RECEIVE_AT,
    CMD_RECEIVE,
    CMD_RADIO_SLEEP,
    CMD_CONFIGURE,
    CMD_SET_LINK_METRICS,
    CMD_SET_MAC_KEY,
    CMD_SET_CHANNEL_TARGET_POWER,
    CMD_SET_MAC_FRAME_COUNTER,
    CMD_EVENT_TRACE_INIT,
    CMD_INIT,
    CMD_DE_INIT,

    /*Add other command types as needed*/
} ftdf_command_type_t;

typedef enum e_ftdf_event_type
{
    EVENT_ENERGY_SCAN_DONE,
    EVENT_TX_DONE,
    EVENT_RECEIVE_DONE

    /*Add other event types as needed*/
} ftdf_event_type_t;

typedef struct st_ftdf_command_mailbox
{
    uint16_t            message_length;
    ftdf_command_type_t cmd;
    union
    {
        struct
        {
            void   * instance;
            uint16_t panId;
        } s_setPanIdParams;
        struct
        {
            void   * instance;
            uint16_t shortAddr;
        } s_setShortAddrParams;
        struct
        {
            void  * instance;
            uint8_t longAddr[LONG_ADDR_LEN];
        } s_setLongAddrParams;
        struct
        {
            void  * instance;
            uint8_t ieeeEui64[IEEE_EUI64_LEN];
        } s_getIeeeEui64Params;
        struct
        {
            void * instance;
            bool   enable;
        } s_promiscuousModeParams;
        struct
        {
            void   * instance;
            uint32_t cslPeriod;
            uint16_t shortAddr;
            uint8_t  extAddr[EXT_ADDR_LEN];
        } s_enableCslParams;
        struct
        {
            void   * instance;
            uint32_t cslSampleTime;
        } s_updateCslSampleTimeParams;
        struct
        {
            void   * instance;
            uint16_t shortAddress;
            bool     dataPending;
        } s_addSrcMatchShortEntryParams;
        struct
        {
            void  * instance;
            uint8_t extAddress[EXT_ADDR_LEN];
        } s_addSrcMatchExtEntryParams;
        struct
        {
            void   * instance;
            uint16_t shortAddress;
        } s_clearSrcMatchShortEntryParams;
        struct
        {
            void  * instance;
            uint8_t extAddress[EXT_ADDR_LEN];
        } s_clearSrcMatchExtEntryParams;
        struct
        {
            void   * instance;
            uint8_t  scanChannel;
            uint16_t scanDuration;
        } s_energyScanParams;
        struct
        {
            void             * instance;
            ftdf_radio_frame_t txFrame;
        } s_transmitParams;
        struct
        {
            void   * instance;
            uint8_t  channel;
            uint32_t start;
            uint32_t duration;
        } s_receiveAtParams;
        struct
        {
            void  * instance;
            uint8_t channel;
        } s_receiveParams;
        struct
        {
            void * instance;
        } s_radioSleepParams;
        struct
        {
            ftdf_radio_config_t config;
        } s_configureParams;
        struct
        {
            void         * instance;
            uint8_t        keyIdMode;
            uint8_t        keyId;
            ftdf_mac_key_t prevKey;
            ftdf_mac_key_t currKey;
            ftdf_mac_key_t nextKey;

            // ftdfRadioKeyType keyType;
        } s_setMacKeyParams;
        struct
        {
            void   * instance;
            uint8_t  channel;
            int16_t targetPower;
        } s_setChannelTargetPowerParams;
        struct
        {
            void   * instance;
            uint32_t macFrameCounter;
        } s_setMacFrameCounterParams;

        struct
        {
            void    * instance;
            uint8_t   linkMetricsFlags;
            uint16_t  shortAddress;
            uint8_t   extAddr[EXT_ADDR_LEN];
        } s_setLinkMetricsConfigParams;

        struct
        {
            void   * instance;
            void   * bufferAddr;       // start of buffer
            uint32_t bufferSize;       // capacity in bytes
            uint8_t  debug_level;
        } s_eventTraceInitParams;

        struct
        {
            void   * BufferAddr;       // start of buffer
            int8_t * minTxPowerAddr;
            int8_t * maxTxPowerAddr;
        } s_buffersInitParams;

    } params;
} ftdf_command_mailbox_t;

typedef struct st_ftdf_event_mailbox
{
    uint16_t message_length;           // TODO: These two need to become uint8_t reserved_headroom[4] to emulate the same behavior as in WsfMsgAlloc
    // uint8_t            reserved_headroom[1]; // It is used by the mailbox to add extra packet information without realloc/memcpy
    ftdf_event_type_t event;
    union
    {
        struct
        {
            void * instance;
            int8_t energyScanMaxRssi;
        } s_energyScanDoneParams;
        struct
        {
            void             * instance;
            ftdf_radio_frame_t txFrame;
            bool               isAckFrame;
            ftdf_radio_frame_t ackFrame;
            ftdf_status_t      error;
        } s_txDoneParams;
        struct
        {
            void             * instance;
            ftdf_radio_frame_t rxFrame;
            ftdf_status_t      error;
        } s_receiveDoneParams;
    } params;
} ftdf_event_mailbox_t;

typedef struct st_ftdf_rx_buffer
{
    uint8_t data[MAX_PDU_LEN];
    bool    free;                      // If this buffer is free or contains a frame.
} ftdf_rx_buffer_t;

#endif                                 /* RM_FTDF_API_MAILBOX_STRUCTS_H */
