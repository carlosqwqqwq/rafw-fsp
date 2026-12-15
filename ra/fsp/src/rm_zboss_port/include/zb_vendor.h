/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/* PURPOSE: Vendor configuration for Renesas RA6B1
 */

/*
 * @note This file configures behavior and some size constants when
 * compiling ZBOSS libraries. If some definition changed here, ZBOSS
 * libraries must be recompiled. Changing this file contents without
 * recompiling ZBOSS libraries causes memory structures inconsistence.
 *
 * DO NOT CHANGE THAT FILE INCLUDED INTO BINARY SDK BUILD!
 */
#ifndef ZB_VENDOR_CFG_RENESAS_H
#define ZB_VENDOR_CFG_RENESAS_H

/* ZBOSS configuration */
#include <zboss/config.h>

#define ZB_PLATFORM_RENESAS

#define ZB_BDB_MODE
#define ZB_DISTRIBUTED_SECURITY_ON

#define ZB_NO_SYSTEST_SUPPORT
#define ZB_ALL_DEVICE_SUPPORT

#define MAC_AUTO_DELAY_IN_MAC_GP_SEND

#define ZB_LOW_SECURITY_MODE
#define ZB_APS_USER_PAYLOAD
#define ZB_USE_OSIF_OTA_ROUTINES
#define ZB_PRODUCTION_CONFIG
#define ZB_SECURITY_INSTALLCODES

/* Compile-time memory configuration: hard-coded parameters.
 *
 * DO NOT CHANGE IT WHEN COMPILING APPLICATIONS USING PRE-COMPILED ZBOSS LIBRARIES!
 */
#define ZB_PANID_TABLE_SIZE                (28)
#define ZB_DEV_MANUFACTORER_TABLE_SIZE     (32)
#define ZB_BUF_Q_SIZE                      (8)
#define ZDO_TRAN_TABLE_SIZE                (16)
#define ZB_APS_ENDPOINTS_IN_GROUP_TABLE    (8)
#define ZB_NWK_BTR_TABLE_SIZE              (16)
#define ZB_NWK_BRR_TABLE_SIZE              (16)
#define ZB_MAX_EP_NUMBER                   (6)
#ifndef ZB_ED_ROLE
 #define ZB_APS_SRC_BINDING_TABLE_SIZE     (16)
 #define ZB_APS_DST_BINDING_TABLE_SIZE     (32)
#else
 #define ZB_APS_SRC_BINDING_TABLE_SIZE     (8)
 #define ZB_APS_DST_BINDING_TABLE_SIZE     (16)
#endif                                 /* ZB_ED_ROLE */
#ifndef ZB_ED_ROLE
 #define ZB_APS_GROUP_TABLE_SIZE           (16)
#else
 #define ZB_APS_GROUP_TABLE_SIZE           (8)
#endif
#define ZB_ZGP_SINK_TBL_SIZE               (24)
#define ZB_ZGP_PROXY_TBL_SIZE              (5)

#define APS_FRAGMENTATION

#define ZB_NWK_BLACKLIST
#ifndef ZB_NWK_BLACKLIST_SIZE
 #define ZB_NWK_BLACKLIST_SIZE    (16)
#endif

#define ZB_BDB_ENABLE_FINDING_BINDING

#define DEBUG_EXPOSE_KEYS

#define USE_ASSERT

/* ----------------- WWAH ---------------------- */

#define ZB_ZCL_SUPPORT_CLUSTER_WWAH
#define ZB_ZCL_ENABLE_WWAH_CLIENT
#define ZB_ZCL_ENABLE_WWAH_SERVER
#if (defined ZB_ZCL_SUPPORT_CLUSTER_WWAH && defined ZB_ZCL_ENABLE_WWAH_SERVER)
 #define ZB_NWK_RETRY_COUNT
 #define ZB_BEACON_SURVEY
 #define ZB_PARENT_CLASSIFICATION
#endif                                 /* defined ZB_ZCL_SUPPORT_CLUSTER_WWAH && defined ZB_ZCL_ENABLE_WWAH_SERVER */

#define ZB_USE_BUTTONS

#define ZB_N_BUTTONS    (2)
#define ZB_N_LEDS       (1)

#define NCP_MODE

/*TODO: To provide fw version from the build system*/
#define NCP_FW_VERSION          (0x1234)
#define NCP_PROTOCOL_VERSION    (0)
#define NCP_STACK_VERSION       (ZBOSS_MAJOR << 24u)

#define ZB_HAVE_SERIAL
#define ZB_HAVE_MULTI_SERIAL
#define ZB_NCP_TRANSPORT_TYPE_SERIAL
#define ZB_NVRAM_ENABLE_DIRECT_API
#define ZB_NCP_USE_OSIF_RX_BUFFER
#define ZB_NCP_TRANSPORT_BUFFER_CAPACITY    (255UL)

#endif                                 /* ZB_VENDOR_CFG_RENESAS_H */
