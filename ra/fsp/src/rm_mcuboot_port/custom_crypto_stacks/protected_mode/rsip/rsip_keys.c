/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/
#include <mcuboot_config/mcuboot_config.h>
#include "rsip_keys.h"
#include "rm_mcuboot_port_cfg.h"
#if defined MCUBOOT_USE_USER_DEFINED_CRYPTO_STACK
 #if defined(MCUBOOT_SIGN_EC256) || defined(MCUBOOT_SIGN_EC384)
/* Key size in bytes, determined by ECC algorithm at compile-time.
 * Used by MCUboot for signature verification via bootutil_keys_wrapped. */
const unsigned int g_pub_key_len_bytes = MCUBOOT_RSIP_ECC_KEY_SIZE_BYTES;

/* Reference to secure user key area injected by RFP.
 *
 * Security Architecture:
 * - Address: Configurable via stack property (RM_MCUBOOT_PORT_CFG_RSIP_KEY_ADDRESS)
 * - Location: Secure user key area in NVM
 * - Protection: Keys are wrapped with device Hardware Unique Key (HUK)
 * - Lifecycle: Immutable after DLM state transitions to LCK_BOOT
 * - RFP Injection: Customer provisions key via Renesas Factory Programming tools
 *
 * The address is used directly in the struct initializer. RSIP engine will
 * automatically unwrap the key using the device HUK when needed. */
const struct bootutil_key bootutil_keys_wrapped[] =
{
    {
        .key = (const uint8_t * const)RM_MCUBOOT_PORT_CFG_RSIP_KEY_ADDRESS,
        .len = &g_pub_key_len_bytes,
    },
};
const int bootutil_key_cnt = sizeof(bootutil_keys_wrapped) / sizeof(bootutil_keys_wrapped[0]);
 #endif
#endif