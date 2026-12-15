/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#ifndef __BOOTUTIL_CRYPTO_RSIP_ECDSA_H_
 #define __BOOTUTIL_CRYPTO_RSIP_ECDSA_H_
 /* sysflash.h must be included before bsp_api.h when available, as it provides
  * flash layout definitions that are required to
  * correctly resolve R_RSIP_Open arguments during quick setup. */
 #if __has_include("sysflash/sysflash.h")
  #include "sysflash/sysflash.h"
 #endif
 #include "bsp_api.h"

#if !defined(MCUMGR_PROJECT)
#if ((BSP_CFG_BOOT_IMAGE == 0) || (defined(MCUBOOT_PROJECT) && (MCUBOOT_PROJECT == 1)))

  #include "rsip_sha.h"
  #include "rsip_keys.h"
  #include "r_rsip.h"

typedef struct
{
    uint8_t            key_id;
    rsip_wrapped_key_t pk_wrapped;
} bootutil_ecdsa_context;

  #ifdef __cplusplus
extern "C" {
  #endif

static inline void bootutil_ecdsa_init (bootutil_ecdsa_context * ctx)
{
  (void) ctx;
  #if defined(MCUBOOT_SIGN_EC256)
    ctx->pk_wrapped.type    = RSIP_KEY_TYPE_ECC_SECP256R1_PUBLIC;
    ctx->pk_wrapped.p_value = (void *) bootutil_keys_wrapped[ctx->key_id].key;
  #endif                               /* MCUBOOT_SIGN_EC256 */
  #if defined(MCUBOOT_SIGN_EC384)
    ctx->pk_wrapped.type    = RSIP_KEY_TYPE_ECC_SECP384R1_PUBLIC;
    ctx->pk_wrapped.p_value = (void *) bootutil_keys_wrapped[ctx->key_id].key;
  #endif                               /* MCUBOOT_SIGN_EC384 */
}

static inline void bootutil_ecdsa_drop (bootutil_ecdsa_context * ctx)
{
    (void) ctx;
}

  #ifdef __cplusplus
}

  #endif
#endif /* BSP_CFG_BOOT_IMAGE == 0 || MCUBOOT_PROJECT == 1 */
#endif /* !defined(MCUMGR_PROJECT) */
 #endif                                 /* __BOOTUTIL_CRYPTO_RSIP_ECDSA_H_ */