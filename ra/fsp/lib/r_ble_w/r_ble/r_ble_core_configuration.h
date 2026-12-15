/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#include <stdint.h>

#ifndef R_BLE_CORE_CONFIGURATION_H
#define R_BLE_CORE_CONFIGURATION_H

#define BLE_CFG_GATT_SVC_SERVICE_BIT                           0x01   /*!< \brief Bit Macro for GATT Service */
#define BLE_CFG_GATT_SVC_SERVICE_CHANGED_CHAR_BIT              0x02   /*!< \brief Bit Macro for Service changed Characteristic */
#define BLE_CFG_GATT_SVC_CLIENT_SUPPORTED_FEATURE_CHAR_BIT     0x04   /*!< \brief Bit Macro for Client Supported Features Characteristic */
#define BLE_CFG_GATT_SVC_DATABASE_HASH_CHAR_BIT                0x08   /*!< \brief Bit Macro for Database Hash Characteristic */
#define BLE_CFG_GATT_SVC_SERVER_SUPPORTED_FEATURES_CHAR_BIT    0x10   /*!< \brief Bit Macro for Server Supported Features Characteristic */

#define BLE_CFG_GAP_SVC_SERVICE_BIT                         0x01   /*!< \brief Bit Macro for GAP Service */
#define BLE_CFG_GAP_SVC_DEVICE_NAME_CHAR_BIT                0x02   /*!< \brief Bit Macro for Device Name Characteristic */
#define BLE_CFG_GAP_SVC_APPEARENCE_CHAR_BIT                 0x04   /*!< \brief Bit Macro for Appearence Characteristic */
#define BLE_CFG_GAP_SVC_PERIPH_PREF_CONN_PARAMS_CHAR_BIT    0x08   /*!< \brief Bit Macro for Perhipheral Preferred Connection Parameters Characteristic */
#define BLE_CFG_GAP_SVC_CENT_ADD_RES_CHAR_BIT               0x10   /*!< \brief Bit Macro for Central Address Resolution Characteristic */
#define BLE_CFG_GAP_SVC_RPAO_CHAR_BIT                       0x20   /*!< \brief Bit Macro for Resolvable Private Address Only Characteristic */
#define BLE_CFG_GAP_SVC_EDKM_CHAR_BIT                       0x40   /*!< \brief Bit Macro for Encrypted Data Key Material Charcteristic */
#define BLE_CFG_GAP_SVC_LE_GATT_SEC_LEVELS_CHAR_BIT         0x80   /*!< \brief Bit Macro for LE GATT Security Levels Characteristic */

#define SVC_BIT_MASK_CHECK(enabled, bit) ((enabled) ? bit : 0)

#define BLE_CNTL_DATA_CONN          (65)
#define BLE_CNTL_DATA_ADV           (9)
#define BLE_CNTL_DATA_SYNC          (9)
#define BLE_CNTL_DATA_ISO           (13)
#define BLE_CTRL_DATA_BOND          (93)

#define BLE_CTRL_MEMORY_SIZE(conn_max, adv_set_max, sync_set_max, iso_max, bond_max) \
    (BLE_CNTL_DATA_CONN * (conn_max) + BLE_CNTL_DATA_ADV * (adv_set_max) + BLE_CNTL_DATA_SYNC * (sync_set_max) + BLE_CNTL_DATA_ISO * (iso_max) + BLE_CTRL_DATA_BOND * (bond_max))

#define BLE_CFG_RF_FEAT_LE_ENCRYPTION_BIT               ((uint64_t)(1) <<  0)   /*!< \brief Bit Macro for LE Encryption RF Feature */
#define BLE_CFG_RF_FEAT_LL_PRIVACY_BIT                  ((uint64_t)(1) <<  6)   /*!< \brief Bit Macro for LL Privacy RF Feature */
#define BLE_CFG_RF_FEAT_MULTIPLE_PHYS_BIT               ((uint64_t)(1) <<  8)   /*!< \brief Bit Macro for Multiple PHYs RF Feature */
#define BLE_CFG_RF_FEAT_LE_CODED_PHY_BIT                ((uint64_t)(1) <<  11)   /*!< \brief Bit Macro for LE Coded PHY RF Feature */
#define BLE_CFG_RF_FEAT_LE_EXT_ADV_BIT                  ((uint64_t)(1) <<  12)   /*!< \brief Bit Macro for LE Extended Advertising RF Feature */
#define BLE_CFG_RF_FEAT_PAST_SENDER_BIT                 ((uint64_t)(1) <<  24)   /*!< \brief Bit Macro for LE Power Class RF Feature */
#define BLE_CFG_RF_FEAT_PAST_RECIPENT_BIT               ((uint64_t)(1) <<  25)   /*!< \brief Bit Macro for LE Power Class RF Feature */
#define BLE_CFG_RF_FEAT_CIS_CENTRAL_BIT                 ((uint64_t)(1) <<  28)   /*!< \brief Bit Macro for LE CIS Central RF Feature */
#define BLE_CFG_RF_FEAT_CIS_PERIPHERAL_BIT              ((uint64_t)(1) <<  29)   /*!< \brief Bit Macro for LE CIS Peripheral RF Feature */
#define BLE_CFG_RF_FEAT_ISO_BROADCASTER_BIT             ((uint64_t)(1) <<  30)   /*!< \brief Bit Macro for LE ISO Broadcaster RF Feature */
#define BLE_CFG_RF_FEAT_ISO_SYNCHRONIZED_RECEIVER_BIT   ((uint64_t)(1) <<  31)   /*!< \brief Bit Macro for LE ISO Synchronized Receiver RF Feature */
#define BLE_CFG_RF_FEAT_LE_POWER_CONTROL_REQUEST_BIT    ((uint64_t)(1) <<  33)   /*!< \brief Bit Macro for LE Power Control Request RF Feature */
#define BLE_CFG_RF_FEAT_LE_POWER_CONTROL_INDICATION_BIT ((uint64_t)(1) <<  34)   /*!< \brief Bit Macro for LE Power Control Indication RF Feature */
#define BLE_CFG_RF_FEAT_LE_CHANNEL_SOUNDING_BIT         ((uint64_t)(1) <<  46)   /*!< \brief Bit Macro for LE Channel Sounding RF Feature */

#define BLE_CFG_RF_FEAT_ALL (BLE_CFG_RF_FEAT_LE_ENCRYPTION_BIT | BLE_CFG_RF_FEAT_LL_PRIVACY_BIT | BLE_CFG_RF_FEAT_MULTIPLE_PHYS_BIT | BLE_CFG_RF_FEAT_LE_CODED_PHY_BIT | BLE_CFG_RF_FEAT_LE_EXT_ADV_BIT | BLE_CFG_RF_FEAT_PAST_SENDER_BIT | BLE_CFG_RF_FEAT_PAST_RECIPENT_BIT | BLE_CFG_RF_FEAT_CIS_CENTRAL_BIT | BLE_CFG_RF_FEAT_CIS_PERIPHERAL_BIT | BLE_CFG_RF_FEAT_ISO_BROADCASTER_BIT | BLE_CFG_RF_FEAT_ISO_SYNCHRONIZED_RECEIVER_BIT | BLE_CFG_RF_FEAT_LE_POWER_CONTROL_REQUEST_BIT | BLE_CFG_RF_FEAT_LE_POWER_CONTROL_INDICATION_BIT | BLE_CFG_RF_FEAT_LE_CHANNEL_SOUNDING_BIT)

/* ==========================================================================*
 Public Data Types
 * =========================================================================*/
typedef struct dmc_config
{
    /* Advertiser. */
    uint8_t         maxAdvSets;             /*!< Maximum number of advertising sets. */
    uint8_t         maxAdvReports;          /*!< Maximum number of pending legacy or extended advertising reports. */
    uint16_t        maxExtAdvDataLen;       /*!< Maximum extended advertising data size. */
    uint8_t         defExtAdvDataFrag;      /*!< Default extended advertising data fragmentation size. */
    uint16_t        auxDelayUsec;           /*!< Auxiliary Offset delay above T_MAFS in microseconds. */
    uint16_t        auxPtrOffsetUsec;       /*!< Delay of auxiliary packet in microseconds from the time specified by auxPtr. */
    uint16_t        maxHostAdvData;         /*!< Maximum advertising channel host data length. */

    /* Scanner. */
    uint8_t         maxScanReqRcvdEvt;      /*!< Maximum scan request received events. */
    uint16_t        maxExtScanDataLen;      /*!< Maximum extended scan data size. */
    uint8_t         maxPerScan;             /*!< Maximum number of concurrently active Periodic Scans. */

    /* Connection. */
    uint8_t         maxConn;                /*!< Maximum number of concurrently active LE ACL connections.
                                              May be configured from 0 up to the maximum number of connections
                                              supported by the controller. Not the same as the LE ACL
                                              Connection_Handle range; does not include allowance for N_APB_U_HANDLES. */
    uint8_t         numTxBufs;              /*!< Default number of ACL transmit buffers for LE. */
    uint8_t         numRxBufs;              /*!< Default number of ACL receive buffers for LE. */
    uint16_t        maxAclLen;              /*!< Maximum ACL buffer size (data portion only) for LE. */

    /* Jitter. */
    uint8_t         ceJitterUsec;           /*!< Allowable CE jitter on a slave (account for master's sleep clock resolution). */

    /* ISO. */
    uint8_t         numIsoSduTxBuf;         /*!< Default number of ISO SDU transmit buffers. */
    uint8_t         numIsoTxDescBuf;        /*!< Default number of ISO transmit descriptor buffers (fixed value in Controller). */
    uint8_t         numIsoSduRxBuf;         /*!< Default number of ISO SDU receive buffers. */
    uint16_t        maxIsoSduLen;           /*!< Maximum ISO SDU size between host and controller. */
    uint16_t        maxIsoPduLen;           /*!< Maximum ISO Data PDU buffer size. */

    /* CIS. */
    uint8_t         maxCig;                 /*!< Maximum number of CIG. May be configured from 0 up to the maximum CIGs
                                              supported by the controller. */
    uint8_t         maxCis;                 /*!< Maximum number of concurrently active CIS, aggregate over all CIGs.
                                              May be configured from 0 up to the maximum CICs supported by the controller.
                                              Not the same as the LE CIS Connection_Handle range; does not include
                                              allowance for N_APB_U_HANDLES. */
    uint16_t        cisSubEvtSpaceDelay;    /*!< Subevent spacing above T_MSS in microseconds. */

    /* BIS. */
    uint8_t         maxBig;                 /*!< Maximum number of BIG. */
    uint8_t         maxBis;                 /*!< Absolute maximum number of broadcast isochronous streams, it is shared by BIGs. */
    uint8_t         maxTxBis;               /*!< Maximum number of concurrently active Tx BIS, aggregate over all BIGs.
                                              (maxTxBis + maxRxBis) may be configured from 0 up to the maximum number
                                              of BIS supported by the controller.
                                              Not the same as the LE Tx BIS Connection_Handle range; does not include
                                              allowance for N_APB_U_HANDLES. */
    uint8_t         maxRxBis;               /*!< Maximum number of concurrently active Rx BIS, aggregate over all BIGs.
                                              (maxTxBis + maxRxBis) may be configured from 0 up to the maximum number
                                              of BIS supported by the controller.
                                              Not the same as the LE Rx BIS Connection_Handle range; does not include
                                              allowance for N_APB_U_HANDLES. */
    /* Tx Power. */
    struct
    {
        /*!< Default Tx output power level for connections and for advertising in case host
            has not set any preference or uses legacy advertising commands. */
        uint8_t         sign;
        uint8_t         deci;
        uint8_t         frac;
    } defTxPwrLvl;

    struct
    {
        /*!< Maximum Tx output power level for all operations across all PHYs. */
        uint8_t         sign;
        uint8_t         deci;
        uint8_t         frac;
    } maxTxPwrLvl;

    /* Whitelist. */
    uint8_t         wlSizeCfg;              /*!< Whitelist size configuration. */

    /* Resolving list. */
    uint8_t         rlSizeCfg;              /*!< Resolving list size configuration. */

    /* Periodic list. */
    uint8_t         plSizeCfg;              /*!< Periodic list size configuration. */

    /* BD Address. */
    uint64_t        bdAddr;                 /*!< BD Address. */

    /* Mask which describes the enabled LL features that can be disabled by the application. */
    struct
    {
        /*!< Enabled LL features. */
        uint64_t        page0_mask;
    } ll_feat;

    /* Sleep clock drift. */
    uint16_t        slpClkDrift;            /*!< Sleep clock drift value in ppm (sleep clock accuracy). */

    uint8_t         numTxBufsBredr;         /*!< Default number of ACL transmit buffers for BR/EDR. */
    uint8_t         numRxBufsBredr;         /*!< Default number of ACL receive buffers for BR/EDR. */
    uint16_t        maxAclLenBredr;         /*!< Maximum ACL buffer size (data portion only) for BR/EDR. */
    uint8_t         numSynTxBuf;            /*!< Default number of synchronous transmit buffers. */
    uint8_t         numSynRxBuf;            /*!< Default number of synchronous receive buffers. */
    uint8_t         maxSynLen;              /*!< Maximum synchronous buffer size (data portion only). */
    uint8_t         numberOfIac;            /*!< Number of the supported IACs. */
    uint32_t        classOfDevice;          /*!< Class of Device. */
    uint8_t         maxClassicConn;         /*!< Maximum number of BR/EDR connections. */

    struct
    {
        /*!< BR/EDR Tx path compensation value. */
        uint8_t         sign;
        uint8_t         deci;
        uint8_t         frac;
    } txPathCompBrEdr;

    uint64_t        feature_mask_page_0;
} st_ble_controller_config_t;

typedef struct host_config
{
    /* ATT configuration */
    uint16_t att_mtu;
    uint8_t att_num_prep_writes;
    uint8_t att_num_ecb_bearers;
    uint8_t att_num_ecb_credits;
    uint16_t att_ecb_mtu;
    uint16_t att_ecb_mps;

    /* SMP configuration */
    uint32_t smp_attempt_timeout;
    uint8_t smp_min_key_len;
    uint8_t smp_max_key_len;
    uint32_t smp_max_attempt_timeout;

    /* SVC core configuration */
    uint8_t svc_gap_service_mask;
    uint8_t svc_gatt_service_mask;
    uint8_t svc_device_name[32];
    uint8_t svc_device_name_writable;
    uint8_t svc_device_name_write_authentication;
    uint8_t svc_device_name_write_authorization;
    uint8_t svc_appearance_writable;
    uint8_t svc_appearance_write_authentication;
    uint8_t svc_appearance_write_authorization;
    uint8_t svc_ppcp_read_authentication;
    uint8_t svc_ppcp_read_authorization;

    /* Stack configuration */
    uint8_t stack_conn_le_max;
    uint8_t stack_conn_iso_max;
    uint8_t stack_adv_sets_max;
    uint8_t stack_sync_max;

    /* L2CAP configuration */
    uint16_t l2c_rtx_timeout;
    uint16_t l2c_ertx_timeout;

    /* Bonding configuration */
    uint8_t number_of_bonding_max;

    uint8_t * p_heap_memory;
    uint16_t heap_memory_size;

    uint8_t * p_r_ble_stack_memory;
    uint16_t r_ble_stack_memory_size;

} st_ble_host_cfg_t;

/*!< \brief Callback function to notify fatal errors. Implement this function to be notified of errors.
 *
 * err_no == 0x00001 measn memory allocation failure, and event_data is a pointer to an array of uint32_t which contains the length of each failed memory allocation, and event_data_len is the number of failed memory allocations.
 * Example implementation:
 * \code
 * void r_ble_fatal_err_cb(uint32_t err_no, void * event_data, uint32_t event_data_len)
 * {
 *
 *     printf("Fatal error occurred! err_no: %d, event_data_len: %d", err_no, event_data_len);
 *
 *     if (0x0001 == err_no) 0x0001 means Memory allocation failure
 *     {
 *         uint32_t * p_event_data = (uint32_t * )event_data;
 *         for (uint32_t i=0; i<event_data_len; i++)
 *         {
 *             printf(" 0x%08X", p_event_data[i]);
 *         }
 *         printf("\n");
 *     }
 * }
 * \endcode
 */

void r_ble_fatal_err_cb(uint32_t err_no, void * event_data, uint32_t event_data_len);

#endif /* R_BLE_CORE_CONFIGURATION_H */
