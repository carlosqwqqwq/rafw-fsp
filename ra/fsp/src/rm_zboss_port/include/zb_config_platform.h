/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/* PURPOSE: Configuration file: configuration- and platform-specific definitions,
 * constants etc.
 */

#ifndef ZB_CONFIG_PLATFORM_H
#define ZB_CONFIG_PLATFORM_H

/**
 * ZB_CONFIG_xxxxxx must be defined in build options.
 */

/***************************ARM Cortex platforms*****************************/

#ifndef ZB_DEVICE_RESET_BUTTON
 #define ZB_DEVICE_RESET_BUTTON    (0)
#endif

#define ZB_MAC_HARDWARE_PB_MATCHING
#define ZB_LITTLE_ENDIAN
#define ZB_NEED_ALIGN
#define ZB_NO_SYSTEST_SUPPORT
#define ZB_USE_NVRAM
#define ZB_SOFT_SECURITY
#define ZB_HW_ZB_AES128
#define ZB_HW_ZB_AES128_DEC

// #define ZB_HW_ECDH_P256_PUBLIC_KEY
// #define ZB_HW_ECDH_P256_SHARED_SECRET
#ifdef ZB_DIRECT_ENABLED
 #define ZB_HW_HMAC_SHA_256
#endif

// #define ZB_HW_CCM_ENCRYPT_N_AUTH_RAW
// #define ZB_HW_CCM_DECRYPT_N_AUTH_RAW
// #define ZB_HW_CRYPTO_SCALARMULT
#define ZB_RANDOM_HARDWARE

#ifndef ZB_IOBUF_POOL_SIZE
 #define ZB_IOBUF_POOL_SIZE     (80)
#endif                                 /* ZB_IOBUF_POOL_SIZE */

#ifndef ZB_SCHEDULER_Q_SIZE
 #define ZB_SCHEDULER_Q_SIZE    (30)
#endif                                 /* ZB_SCHEDULER_Q_SIZE */

#define ZB_ENABLE_HA
#define ZB_BDB_MODE

/* trace */
#ifdef ZB_TRACE_LEVEL
 #define ZB_TRACE_OVER_USART
 #define ZB_TRACE_TO_PORT
 #define ZB_BINARY_TRACE
 #define ZB_TRACE_FROM_CS
 #ifndef ZB_TRACE_OVER_JTAG
  #define ZB_HAVE_SERIAL
  #define ZB_TRACE_SERIAL_BAUDRATE    (115200U)
 #endif                                /* not over jtag */
#endif                                 /* if trace */

/* our MAC */
#define ZB_MANUAL_ACK
#define ZB_MAC_MANUAL_DUPS
#define ZB_MANUAL_ACK_TIMEOUT
#define ZB_AUTO_ACK_TX
#define ZB_MAC_AUTO_ACK_RECV
#define ZB_MAC_SINGLE_PACKET_IN_FIFO
#define ZB_MAC_PENDING_BIT_SOURCE_MATCHING
#define ZB_MAC_RX_QUEUE_CAP    (5)

#ifndef ZB_NVRAM_BUF_SIZE
 #define ZB_NVRAM_BUF_SIZE     (256)
#endif
#ifndef ZB_NVRAM_ENABLE_VER_MIGRATION
 #define ZB_NO_NVRAM_VER_MIGRATION
#endif                                 /* ZB_NVRAM_ENABLE_VER_MIGRATION */

#ifndef ZB_CONFIGURABLE_MEM
 #define ZB_CHILD_HASH_TABLE_SIZE    (((ZB_IEEE_ADDR_TABLE_SIZE + ZB_IEEE_ADDR_TABLE_SIZE / 3) + 31) / 32 * 32)
#endif                                 /* ZB_CONFIGURABLE_MEM */

/* gpTxOffset should be calibrated for each HW/SW variant.
 * The reason is that ZB_GPD_TX_OFFSET_US is used from ZGP stub during Green Power frame transmitting,
 * and the actual TX time is not known at this level due to delays of MAC layer or transceiver.
 */
#define ZB_GPD_TX_OFFSET_US \
    (ZB_MILLISECONDS_TO_USEC(ZB_GPD_RX_OFFSET_MS))

#endif                                 /* ZB_CONFIG_PLATFORM_H */
