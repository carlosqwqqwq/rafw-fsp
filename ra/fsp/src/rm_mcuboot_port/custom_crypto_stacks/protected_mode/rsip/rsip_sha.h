/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#ifndef __BOOTUTIL_CRYPTO_RSIP_SHA_H_
 #define __BOOTUTIL_CRYPTO_RSIP_SHA_H_

 #include "r_rsip.h"
 #include "mcuboot_config/mcuboot_config.h"

 #ifdef __cplusplus
extern "C" {
 #endif

 #if defined(MCUBOOT_SIGN_EC256)
  #define MCUBOOT_SHA_TYPE  (RSIP_HASH_TYPE_SHA256)
 #elif defined(MCUBOOT_SIGN_EC384)
  #define MCUBOOT_SHA_TYPE  (RSIP_HASH_TYPE_SHA384)
 #elif defined(MCUBOOT_SIGN_NONE)
  #define MCUBOOT_SHA_TYPE  (RSIP_HASH_TYPE_SHA256)
 #else
  #error "Unsupported MCUBOOT_SIGN configuration"
 #endif

typedef rsip_sha_handle_t bootutil_sha_context;

extern rsip_instance_ctrl_t * const gp_mcuboot_rsip_ctrl;

static inline void bootutil_sha_init (bootutil_sha_context * ctx)
{
    (void) ctx;

    R_RSIP_SHA_Init(gp_mcuboot_rsip_ctrl, MCUBOOT_SHA_TYPE);
}

static inline void bootutil_sha_drop (bootutil_sha_context * ctx)
{
    (void) ctx;

    /* Maybe suspend? */
}

static inline int bootutil_sha_update (bootutil_sha_context * ctx, const void * data, uint32_t data_len)
{
    (void) ctx;

    fsp_err_t fsp_err = FSP_SUCCESS;
    fsp_err = R_RSIP_SHA_Update(gp_mcuboot_rsip_ctrl, (uint8_t *) data, data_len);
    if (fsp_err != FSP_SUCCESS)
    {
        return -1;
    }

    return 0;
}

static inline int bootutil_sha_finish (bootutil_sha_context * ctx, uint8_t * output)
{
    (void) ctx;

    fsp_err_t fsp_err = FSP_SUCCESS;
    fsp_err = R_RSIP_SHA_Finish(gp_mcuboot_rsip_ctrl, output);
    if (fsp_err != FSP_SUCCESS)
    {
        return -1;
    }

    return 0;
}

 #ifdef __cplusplus
}
 #endif

#endif                                 /* __BOOTUTIL_CRYPTO_RSIP_SHA_H_ */