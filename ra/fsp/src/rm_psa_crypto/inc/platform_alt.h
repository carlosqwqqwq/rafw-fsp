/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/
#ifndef MBEDTLS_PLATFORM_ALT_H
 #define MBEDTLS_PLATFORM_ALT_H
 #if defined(MBEDTLS_PLATFORM_SETUP_TEARDOWN_ALT)

  #if BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED
   #include "r_sce_if.h"
  #endif

  #define BYTES_TO_WORDS(x)    (((x + 3) >> 2))

/**
 * \brief   The platform context structure.
 *
 * \note    This structure may be used to assist platform-specific
 *          setup or teardown operations.
 */
  #if BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED
typedef struct mbedtls_platform_context
{
    sce_instance_ctrl_t * p_ctrl;      ///< Pointer to RSIP Compatibility Mode control instance.
    const sce_cfg_t     * p_cfg;       ///< Pointer to RSIP Compatibility Mode configuration.
} mbedtls_platform_context;
  #else
typedef struct mbedtls_platform_context
{
    char dummy;                        /**< A placeholder member, as empty structs are not portable. */
} mbedtls_platform_context;
  #endif

  #ifdef __cplusplus
extern "C" {
  #endif

  #ifdef __cplusplus
}
  #endif
 #endif                                /* MBEDTLS_PLATFORM_SETUP_TEARDOWN_ALT */
#endif                                 /* platform_alt.h */
