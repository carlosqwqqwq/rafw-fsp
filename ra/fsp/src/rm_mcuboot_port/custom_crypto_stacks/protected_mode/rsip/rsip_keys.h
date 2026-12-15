/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#ifndef RSIP_KEYS_H
#define RSIP_KEYS_H
#include "mcuboot_config/mcuboot_config.h"
#include <bootutil/sign_key.h>

extern const struct bootutil_key bootutil_keys_wrapped[];

#if defined(MCUBOOT_SIGN_EC256)

/* NUM_ECC_BYTES is the size of the P256 private key.
 * 2 x NUM_ECC_BYTES is the size of the public key and the signature. */
 #define NUM_ECC_BYTES                      (32U)

/* The size of the array designated to program the wrapped keys from RFP should
 * aligned to the flash write size. Wrapped keys are stored in secure user key area. */
 #define MCUBOOT_RSIP_ECC_KEY_SIZE_BYTES    (RSIP_BYTE_SIZE_WRAPPED_KEY_ECC_SECP256R1_PUBLIC)

#elif defined(MCUBOOT_SIGN_EC384)
/* NUM_ECC_BYTES is the size of the P384 private key.
 * 2 x NUM_ECC_BYTES is the size of the public key and the signature. */
 #define NUM_ECC_BYTES                      (48U)

/* The size of the array designated to program the wrapped keys from RFP should
 * aligned to the flash write size. Wrapped keys are stored in secure user key area. */
 #define MCUBOOT_RSIP_ECC_KEY_SIZE_BYTES    (RSIP_BYTE_SIZE_WRAPPED_KEY_ECC_SECP384R1_PUBLIC)

#elif defined(MCUBOOT_SIGN_RSA)
 #error "RSIP-E31B does not support RSA."
#endif

#endif                                 /* RSIP_KEYS_H */