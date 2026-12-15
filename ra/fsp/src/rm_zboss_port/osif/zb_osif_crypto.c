/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/*  PURPOSE: ZBOSS osif crypto functions.
 */

#define ZB_TRACE_FILE_ID    21495

#include "zb_common.h"
#include "mbedtls/aes.h"
#include "mbedtls/cmac.h"
#include "mbedtls/md.h"
#include "mbedtls/error.h"
#ifdef ZB_RANDOM_HARDWARE
 #include "mbedtls/ctr_drbg.h"
 #include "mbedtls/entropy.h"
#endif

static mbedtls_aes_context g_aes_ctx;

#ifdef ZB_RANDOM_HARDWARE
static mbedtls_ctr_drbg_context g_random_ctx;
static mbedtls_entropy_context  g_entropy_ctx;
#endif

void zb_osif_crypto_init (void)
{
#ifdef ZB_RANDOM_HARDWARE
    static const unsigned char personalization[] = "ZBOSS port";
#endif
    mbedtls_aes_init(&g_aes_ctx);

#ifdef ZB_RANDOM_HARDWARE
    mbedtls_entropy_init(&g_entropy_ctx);
    mbedtls_ctr_drbg_init(&g_random_ctx);

    if (0 != mbedtls_ctr_drbg_seed(&g_random_ctx, mbedtls_entropy_func, &g_entropy_ctx, personalization, sizeof(personalization) - 1))
    {
        ZB_ABORT();
    }
#endif
}

void zb_osif_crypto_deinit (void)
{
#ifdef ZB_RANDOM_HARDWARE
    mbedtls_ctr_drbg_free(&g_random_ctx);
    mbedtls_entropy_free(&g_entropy_ctx);
#endif

    mbedtls_aes_free(&g_aes_ctx);
}

#ifdef ZB_HW_ZB_AES128
void hw_aes128 (const zb_uint8_t * key, const zb_uint8_t * msg, zb_uint8_t * cipher_text)
{
    if (mbedtls_aes_setkey_enc(&g_aes_ctx, key, 128) == 0)
    {
        if (mbedtls_aes_crypt_ecb(&g_aes_ctx, MBEDTLS_AES_ENCRYPT, msg, cipher_text))
        {
            mbedtls_platform_zeroize(cipher_text, MBEDTLS_AES_BLOCK_SIZE);
        }
    }
}

#endif

#ifdef ZB_HW_ZB_AES128_DEC
void hw_aes128_dec (const zb_uint8_t * key, const zb_uint8_t * msg, zb_uint8_t * cipher_text)
{
    if (mbedtls_aes_setkey_dec(&g_aes_ctx, key, 128) == 0)
    {
        if (mbedtls_aes_crypt_ecb(&g_aes_ctx, MBEDTLS_AES_DECRYPT, msg, cipher_text))
        {
            mbedtls_platform_zeroize(cipher_text, MBEDTLS_AES_BLOCK_SIZE);
        }
    }
}

#endif                                 /* ZB_HW_ZB_AES128_DEC */

#ifdef ZB_HW_ECDH_P256_PUBLIC_KEY
zb_ret_t zb_hw_ecdh_p256_public_key (const zb_uint8_t prv_key[32], zb_uint8_t pub_key[64])
{

    // TODO: Implement
    return RET_OK;
}

#endif                                 /* ZB_HW_ECDH_P256_PUBLIC_KEY */

#ifdef ZB_HW_ECDH_P256_SHARED_SECRET
zb_ret_t zb_hw_ecdh_p256_shared_secret (zb_uint8_t s[32], const zb_uint8_t * prv_key, const zb_uint8_t * pub_key)
{

    // TODO: Implement
    return RET_OK;
}

#endif                                 /* ZB_HW_ECDH_P256_SHARED_SECRET */

#ifdef ZB_HW_HMAC_SHA_256
zb_ret_t zb_hw_hmac_sha_256 (const zb_uint8_t * key,
                             const zb_size_t    key_len,
                             const zb_uint8_t * input,
                             const zb_size_t    input_len,
                             zb_uint8_t       * output)
{
    const mbedtls_md_info_t * info = mbedtls_md_info_from_type(MBEDTLS_MD_SHA256);
    if (mbedtls_md_hmac(info, key, key_len, input, input_len, output) != 0)
    {
        /* Clean-up minimal possible output buffer length */
        mbedtls_platform_zeroize(output, ZB_ECC_HASH_LEN_SHA_256);

        return RET_ERROR;
    }

    return RET_OK;
}

#endif                                 /* ZB_HW_HMAC_SHA_256 */

#ifdef ZB_HW_CCM_ENCRYPT_N_AUTH_RAW
zb_ret_t zb_hw_ccm_encrypt_n_auth_raw (zb_uint8_t       * key,
                                       const zb_uint8_t * nonce,
                                       const zb_uint8_t * string_a,
                                       zb_uint32_t        string_a_len,
                                       const zb_uint8_t * string_m,
                                       zb_uint32_t        string_m_len,
                                       zb_uint8_t       * dest_buf,
                                       zb_uint16_t        dest_len)
{

    // TODO: Implement
    return RET_OK;
}

#endif                                 /* ZB_HW_CCM_ENCRYPT_N_AUTH_RAW */

#ifdef ZB_HW_CCM_DECRYPT_N_AUTH_RAW
zb_ret_t zb_hw_ccm_decrypt_n_auth_raw (zb_uint8_t       * key,
                                       const zb_uint8_t * nonce,
                                       const zb_uint8_t * string_a,
                                       zb_uint32_t        string_a_len,
                                       const zb_uint8_t * string_c_u,
                                       zb_uint16_t        string_c_u_len,
                                       zb_uint8_t       * string_dest,
                                       zb_uint16_t      * string_dest_len)
{

    // TODO: Implement
    return RET_OK;
}

#endif                                 /* ZB_HW_CCM_DECRYPT_N_AUTH_RAW */

#ifdef ZB_HW_CRYPTO_SCALARMULT
zb_int_t zb_hw_crypto_scalarmult (zb_uint8_t * result_point, const zb_uint8_t * scalar, const zb_uint8_t * point)
{

    // TODO: Implement
    return RET_OK;
}

#endif                                 /* ZB_HW_CRYPTO_SCALARMULT */

#ifdef ZB_RANDOM_HARDWARE
zb_uint32_t zb_osif_random_hw (void)
{
    zb_uint32_t random = 0;

    if (0 != mbedtls_ctr_drbg_random(&g_random_ctx, (unsigned char *) &random, sizeof(random)))
    {
        ZB_ABORT();
    }

    return random;
}

#endif                                 /* ZB_RANDOM_HARDWARE */
