/*
 * SPDX-License-Identifier: Apache-2.0
 *
 * Copyright (c) 2016-2019 JUUL Labs
 * Copyright (c) 2017 Linaro LTD
 *
 * Original license:
 *
 * Licensed to the Apache Software Foundation (ASF) under one
 * or more contributor license agreements.  See the NOTICE file
 * distributed with this work for additional information
 * regarding copyright ownership.  The ASF licenses this file
 * to you under the Apache License, Version 2.0 (the
 * "License"); you may not use this file except in compliance
 * with the License.  You may obtain a copy of the License at
 *
 *  http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing,
 * software distributed under the License is distributed on an
 * "AS IS" BASIS, WITHOUT WARRANTIES OR CONDITIONS OF ANY
 * KIND, either express or implied.  See the License for the
 * specific language governing permissions and limitations
 * under the License.
 */

#include <string.h>

#include "mcuboot_config/mcuboot_config.h"
#include "rsip_keys.h"

#if defined(MCUBOOT_SIGN_EC256)

 #if defined MCUBOOT_USE_USER_DEFINED_CRYPTO_STACK
  #include "bootutil/sign_key.h"
  #include "mbedtls/asn1.h"
  #include "bootutil_priv.h"
  #include "rsip_ecdsa.h"

static int bootutil_ecdsa_verify (bootutil_ecdsa_context * ctx,
                                  uint8_t                * pk,
                                  size_t                   pk_len,
                                  uint8_t                * hash,
                                  size_t                   hash_len,
                                  uint8_t                * sig,
                                  size_t                   sig_len)
{
    (void) pk;
    (void) pk_len;
    (void) hash_len;
    (void) sig_len;

    /* SW-HARDEN: Initialize to failure return code. All return codes must be complex values. */
    /* SW-HARDEN: Use volatile to ensure no read is optimized out. */
    fsp_err_t fsp_err = FSP_SUCCESS;

    fsp_err = R_RSIP_ECDSA_Verify(gp_mcuboot_rsip_ctrl, &ctx->pk_wrapped, hash, sig);

    /* SW-HARDEN: Validate against the success condition, so that the failure condition is the broad "else" execution path. */
    /* SW-HARDEN: Perform more than one checks, both with the expected value and its complement. */
    if (fsp_err != FSP_SUCCESS)
    {
        return -1;
    }

    return 0;
}

/**
 * cp points to ASN1 string containing an integer.
 * Verify the tag, and that the length is 32 bytes.
 */
static int bootutil_read_bigint (uint8_t i[NUM_ECC_BYTES], uint8_t ** cp, uint8_t * end)
{
    size_t len;

    if (mbedtls_asn1_get_tag(cp, end, &len, MBEDTLS_ASN1_INTEGER))
    {
        return -3;
    }

    if (len >= NUM_ECC_BYTES)
    {
        memcpy(i, *cp + len - NUM_ECC_BYTES, NUM_ECC_BYTES);
    }
    else
    {
        memset(i, 0, NUM_ECC_BYTES - len);
        memcpy(i + NUM_ECC_BYTES - len, *cp, len);
    }

    *cp += len;

    return 0;
}

/**
 * Read in signature. Signature has r and s encoded as integers.
 */
static int bootutil_decode_sig (uint8_t signature[NUM_ECC_BYTES * 2], uint8_t * cp, uint8_t * end)
{
    int    rc;
    size_t len;

    rc = mbedtls_asn1_get_tag(&cp, end, &len, MBEDTLS_ASN1_CONSTRUCTED | MBEDTLS_ASN1_SEQUENCE);
    if (rc)
    {
        return -1;
    }

    if (cp + len > end)
    {
        return -2;
    }

    rc = bootutil_read_bigint(signature, &cp, end);
    if (rc)
    {
        return -3;
    }

    rc = bootutil_read_bigint(signature + NUM_ECC_BYTES, &cp, end);
    if (rc)
    {
        return -4;
    }

    return 0;
}

/**
 * This is a copy of bootutil_verify_sig() from bootutil/src/image_ecdsa.c, since it is not defined
 * when a user defined crypto stack is selected as the crypto backend. The public key is injected in
 * the device using the provisioning software and is stored in a wrapped format.
 */
fih_ret bootutil_verify_sig (uint8_t * hash, uint32_t hlen, uint8_t * sig, size_t slen, uint8_t key_id)
{
    int rc;
    bootutil_ecdsa_context ctx;
    uint8_t                signature[2 * NUM_ECC_BYTES];
    FIH_DECLARE(fih_rc, FIH_FAILURE);

    /* Use builtin key for image verification, no key parsing is required. */
    ctx.key_id = key_id;
    bootutil_ecdsa_init(&ctx);

    rc = bootutil_decode_sig(signature, sig, sig + slen);
    if (rc)
    {
        return -1;
    }

    /* The public key pointer and key size can be omitted. */
    rc     = bootutil_ecdsa_verify(&ctx, NULL, 0, hash, hlen, signature, 2 * NUM_ECC_BYTES);
    fih_rc = fih_ret_encode_zero_equality(rc);
    if (FIH_NOT_EQ(fih_rc, FIH_SUCCESS))
    {
        FIH_SET(fih_rc, FIH_FAILURE);
    }

    bootutil_ecdsa_drop(&ctx);

    FIH_RET(fih_rc);
}

 #endif                                /* MCUBOOT_USE_USER_DEFINED_CRYPTO_STACK */
#endif                                 /* MCUBOOT_SIGN_EC256 */