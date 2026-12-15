/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#ifndef R_RSIP_WRAPPER_H
#define R_RSIP_WRAPPER_H

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/
#include "r_rsip_primitive.h"

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/

/* Primitive function names */
#define RSIP_PRV_FUNC_NAME_RANDOM_NUMBER_GENERATE                           r_rsip_p20

#if (BSP_FEATURE_RSIP_RSIP_E31A_SUPPORTED == 1)
#define RSIP_PRV_FUNC_NAME_KEY_GENERATE_AES_128                             r_rsip_wrapper_p55_aes128
#elif (BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
#define RSIP_PRV_FUNC_NAME_KEY_GENERATE_AES_128                             r_rsip_p07
#endif
#define RSIP_PRV_FUNC_NAME_ENC_KEY_WRAP_AES_128                             r_rsip_wrapper_p6f_aes128

#define RSIP_PRV_FUNC_NAME_AES_CIPHER_INIT_ECB_ENC_128                      r_rsip_wrapper_p47i_ecb_enc
#define RSIP_PRV_FUNC_NAME_AES_CIPHER_INIT_ECB_DEC_128                      r_rsip_wrapper_p47i_ecb_dec
#define RSIP_PRV_FUNC_NAME_AES_CIPHER_INIT_CBC_ENC_128                      r_rsip_wrapper_p47i_cbc_enc
#define RSIP_PRV_FUNC_NAME_AES_CIPHER_INIT_CBC_DEC_128                      r_rsip_wrapper_p47i_cbc_dec
#define RSIP_PRV_FUNC_NAME_AES_CIPHER_INIT_CBC_ENC_128_WRAPPED_IV           r_rsip_wrapper_p47i_cbc_enc_wrapped_iv
#define RSIP_PRV_FUNC_NAME_AES_CIPHER_INIT_CBC_DEC_128_WRAPPED_IV           r_rsip_wrapper_p47i_cbc_dec_wrapped_iv
#define RSIP_PRV_FUNC_NAME_AES_CIPHER_INIT_CTR_128                          r_rsip_wrapper_p47i_ctr
#define RSIP_PRV_FUNC_NAME_AES_CIPHER_UPDATE_128                            r_rsip_p47u
#define RSIP_PRV_FUNC_NAME_AES_CIPHER_FINAL_128                             r_rsip_p47f

#define RSIP_PRV_FUNC_NAME_AES_GCM_ENC_INIT_128                             r_rsip_wrapper_p29i_plain_iv
#define RSIP_PRV_FUNC_NAME_AES_GCM_ENC_INIT_128_WRAPPED_IV                  r_rsip_wrapper_p29i_wrapped_iv
#define RSIP_PRV_FUNC_NAME_AES_GCM_ENC_UPDATE_AAD_128                       r_rsip_p29a
#define RSIP_PRV_FUNC_NAME_AES_GCM_ENC_UPDATE_TRANSITION_128                r_rsip_p29t
#define RSIP_PRV_FUNC_NAME_AES_GCM_ENC_UPDATE_128                           r_rsip_p29u
#define RSIP_PRV_FUNC_NAME_AES_GCM_ENC_FINAL_128                            r_rsip_p29f
#define RSIP_PRV_FUNC_NAME_AES_GCM_DEC_INIT_128                             r_rsip_wrapper_p32i_plain_iv
#define RSIP_PRV_FUNC_NAME_AES_GCM_DEC_INIT_128_WRAPPED_IV                  r_rsip_wrapper_p32i_wrapped_iv
#define RSIP_PRV_FUNC_NAME_AES_GCM_DEC_UPDATE_AAD_128                       r_rsip_p32a
#define RSIP_PRV_FUNC_NAME_AES_GCM_DEC_UPDATE_TRANSITION_128                r_rsip_p32t
#define RSIP_PRV_FUNC_NAME_AES_GCM_DEC_UPDATE_128                           r_rsip_p32u
#define RSIP_PRV_FUNC_NAME_AES_GCM_DEC_FINAL_128                            r_rsip_p32f

#define RSIP_PRV_FUNC_NAME_GHASH_COMPUTE                                    r_rsip_p21

#define RSIP_PRV_FUNC_NAME_AES_CCM_ENC_INIT_128                             r_rsip_wrapper_p95i_aes128ccm_encrypt
#define RSIP_PRV_FUNC_NAME_AES_CCM_ENC_UPDATE_128                           r_rsip_p95u
#define RSIP_PRV_FUNC_NAME_AES_CCM_ENC_FINAL_128                            r_rsip_p95f
#if (BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
#define RSIP_PRV_FUNC_NAME_AES_CCM_DEC_INIT_128                             r_rsip_wrapper_p99i_aes128ccm_decrypt
#define RSIP_PRV_FUNC_NAME_AES_CCM_DEC_UPDATE_128                           r_rsip_p99u
#define RSIP_PRV_FUNC_NAME_AES_CCM_DEC_FINAL_128                            r_rsip_p99f
#else
#define RSIP_PRV_FUNC_NAME_AES_CCM_DEC_INIT_128                             r_rsip_wrapper_p98i_aes128ccm_decrypt
#define RSIP_PRV_FUNC_NAME_AES_CCM_DEC_UPDATE_128                           r_rsip_p98u
#define RSIP_PRV_FUNC_NAME_AES_CCM_DEC_FINAL_128                            r_rsip_p98f
#endif //(BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)

#define RSIP_PRV_FUNC_NAME_AES_CMAC_INIT_128                                r_rsip_p41i
#define RSIP_PRV_FUNC_NAME_AES_CMAC_UPDATE_128                              r_rsip_p41u
#define RSIP_PRV_FUNC_NAME_AES_CMAC_GENERATE_FINAL_128                      r_rsip_wrapper_p41f_aes128mac_generate
#define RSIP_PRV_FUNC_NAME_AES_CMAC_VERIFY_FINAL_128                        r_rsip_wrapper_p41f_aes128mac_verify

#if (BSP_FEATURE_RSIP_RSIP_E31A_SUPPORTED == 1)
#define RSIP_PRV_FUNC_NAME_KEY_GENERATE_AES_256                             r_rsip_wrapper_p55_aes256
#elif (BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
#define RSIP_PRV_FUNC_NAME_KEY_GENERATE_AES_256                             r_rsip_p08
#endif
#define RSIP_PRV_FUNC_NAME_ENC_KEY_WRAP_AES_256                             r_rsip_wrapper_p6f_aes256

#define RSIP_PRV_FUNC_NAME_AES_CIPHER_INIT_ECB_ENC_256                      r_rsip_wrapper_p50i_ecb_enc
#define RSIP_PRV_FUNC_NAME_AES_CIPHER_INIT_ECB_DEC_256                      r_rsip_wrapper_p50i_ecb_dec
#define RSIP_PRV_FUNC_NAME_AES_CIPHER_INIT_CBC_ENC_256                      r_rsip_wrapper_p50i_cbc_enc
#define RSIP_PRV_FUNC_NAME_AES_CIPHER_INIT_CBC_DEC_256                      r_rsip_wrapper_p50i_cbc_dec
#define RSIP_PRV_FUNC_NAME_AES_CIPHER_INIT_CBC_ENC_256_WRAPPED_IV           r_rsip_wrapper_p50i_cbc_enc_wrapped_iv
#define RSIP_PRV_FUNC_NAME_AES_CIPHER_INIT_CBC_DEC_256_WRAPPED_IV           r_rsip_wrapper_p50i_cbc_dec_wrapped_iv
#define RSIP_PRV_FUNC_NAME_AES_CIPHER_INIT_CTR_256                          r_rsip_wrapper_p50i_ctr
#define RSIP_PRV_FUNC_NAME_AES_CIPHER_UPDATE_256                            r_rsip_p50u
#define RSIP_PRV_FUNC_NAME_AES_CIPHER_FINAL_256                             r_rsip_p50f

#define RSIP_PRV_FUNC_NAME_AES_GCM_ENC_INIT_256                             r_rsip_wrapper_p34i_plain_iv
#define RSIP_PRV_FUNC_NAME_AES_GCM_ENC_INIT_256_WRAPPED_IV                  r_rsip_wrapper_p34i_wrapped_iv
#define RSIP_PRV_FUNC_NAME_AES_GCM_ENC_UPDATE_AAD_256                       r_rsip_p34a
#define RSIP_PRV_FUNC_NAME_AES_GCM_ENC_UPDATE_TRANSITION_256                r_rsip_p34t
#define RSIP_PRV_FUNC_NAME_AES_GCM_ENC_UPDATE_256                           r_rsip_p34u
#define RSIP_PRV_FUNC_NAME_AES_GCM_ENC_FINAL_256                            r_rsip_p34f
#define RSIP_PRV_FUNC_NAME_AES_GCM_DEC_INIT_256                             r_rsip_wrapper_p36i_plain_iv
#define RSIP_PRV_FUNC_NAME_AES_GCM_DEC_INIT_256_WRAPPED_IV                  r_rsip_wrapper_p36i_wrapped_iv
#define RSIP_PRV_FUNC_NAME_AES_GCM_DEC_UPDATE_AAD_256                       r_rsip_p36a
#define RSIP_PRV_FUNC_NAME_AES_GCM_DEC_UPDATE_TRANSITION_256                r_rsip_p36t
#define RSIP_PRV_FUNC_NAME_AES_GCM_DEC_UPDATE_256                           r_rsip_p36u
#define RSIP_PRV_FUNC_NAME_AES_GCM_DEC_FINAL_256                            r_rsip_p36f

#define RSIP_PRV_FUNC_NAME_AES_CCM_ENC_INIT_256                             r_rsip_wrapper_pa1i_aes256ccm_encrypt
#define RSIP_PRV_FUNC_NAME_AES_CCM_ENC_UPDATE_256                           r_rsip_pa1u
#define RSIP_PRV_FUNC_NAME_AES_CCM_ENC_FINAL_256                            r_rsip_pa1f
#define RSIP_PRV_FUNC_NAME_AES_CCM_DEC_INIT_256                             r_rsip_wrapper_pa4i_aes256ccm_decrypt
#define RSIP_PRV_FUNC_NAME_AES_CCM_DEC_UPDATE_256                           r_rsip_pa4u
#define RSIP_PRV_FUNC_NAME_AES_CCM_DEC_FINAL_256                            r_rsip_pa4f

#define RSIP_PRV_FUNC_NAME_AES_CMAC_INIT_256                                r_rsip_p44i
#define RSIP_PRV_FUNC_NAME_AES_CMAC_UPDATE_256                              r_rsip_p44u
#define RSIP_PRV_FUNC_NAME_AES_CMAC_GENERATE_FINAL_256                      r_rsip_wrapper_p44f_aes256mac_generate
#define RSIP_PRV_FUNC_NAME_AES_CMAC_VERIFY_FINAL_256                        r_rsip_wrapper_p44f_aes256mac_verify
#if (BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
#define RSIP_PRV_FUNC_NAME_KEY_GENERATE_XTS_AES_128                         r_rsip_p16
#define RSIP_PRV_FUNC_NAME_ENC_KEY_WRAP_XTS_AES_128                         r_rsip_wrapper_p6f_aes128xts

#define RSIP_PRV_FUNC_NAME_XTS_AES_ENC_INIT_128                             r_rsip_pb3i
#define RSIP_PRV_FUNC_NAME_XTS_AES_ENC_UPDATE_128                           r_rsip_pb3u
#define RSIP_PRV_FUNC_NAME_XTS_AES_ENC_FINAL_128                            r_rsip_pb3f
#define RSIP_PRV_FUNC_NAME_XTS_AES_DEC_INIT_128                             r_rsip_pb6i
#define RSIP_PRV_FUNC_NAME_XTS_AES_DEC_UPDATE_128                           r_rsip_pb6u
#define RSIP_PRV_FUNC_NAME_XTS_AES_DEC_FINAL_128                            r_rsip_pb6f

#define RSIP_PRV_FUNC_NAME_KEY_GENERATE_XTS_AES_256                         r_rsip_p17
#define RSIP_PRV_FUNC_NAME_ENC_KEY_WRAP_XTS_AES_256                         r_rsip_wrapper_p6f_aes256xts

#define RSIP_PRV_FUNC_NAME_XTS_AES_ENC_INIT_256                             r_rsip_pb9i
#define RSIP_PRV_FUNC_NAME_XTS_AES_ENC_UPDATE_256                           r_rsip_pb9u
#define RSIP_PRV_FUNC_NAME_XTS_AES_ENC_FINAL_256                            r_rsip_pb9f
#define RSIP_PRV_FUNC_NAME_XTS_AES_DEC_INIT_256                             r_rsip_pc2i
#define RSIP_PRV_FUNC_NAME_XTS_AES_DEC_UPDATE_256                           r_rsip_pc2u
#define RSIP_PRV_FUNC_NAME_XTS_AES_DEC_FINAL_256                            r_rsip_pc2f
#endif //(BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)

#define RSIP_PRV_FUNC_NAME_KEY_PAIR_GENERATE_ECC_SECP256R1                  r_rsip_wrapper_pf4_secp256r1
#if (BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
#define RSIP_PRV_FUNC_NAME_KEY_PAIR_GENERATE_ECC_SECP256R1_WAIT_0           r_rsip_wrapper_pf4_secp256r1_wait_0
#define RSIP_PRV_FUNC_NAME_KEY_PAIR_GENERATE_ECC_SECP256R1_WAIT_1           r_rsip_wrapper_pf4_secp256r1_wait_1
#define RSIP_PRV_FUNC_NAME_KEY_PAIR_GENERATE_ECC_SECP256R1_END              r_rsip_wrapper_pf4_secp256r1_end
#endif //(BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
#define RSIP_PRV_FUNC_NAME_ENC_KEY_WRAP_ECC_SECP256R1_PUBLIC                r_rsip_wrapper_p6f_secp256r1_pub
#define RSIP_PRV_FUNC_NAME_ENC_KEY_WRAP_ECC_SECP256R1_PRIVATE               r_rsip_wrapper_p6f_secp256r1_priv

#define RSIP_PRV_FUNC_NAME_ECDSA_SIGN_SECP256R1                             r_rsip_wrapper_pf0_secp256r1
#if (BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
#define RSIP_PRV_FUNC_NAME_ECDSA_SIGN_SECP256R1_WAIT_0                      r_rsip_wrapper_pf0_secp256r1_wait_0
#define RSIP_PRV_FUNC_NAME_ECDSA_SIGN_SECP256R1_WAIT_1                      r_rsip_wrapper_pf0_secp256r1_wait_1
#define RSIP_PRV_FUNC_NAME_ECDSA_SIGN_SECP256R1_END                         r_rsip_wrapper_pf0_secp256r1_end
#endif //(BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
#define RSIP_PRV_FUNC_NAME_ECDSA_VERIFY_SECP256R1                           r_rsip_wrapper_pf1_secp256r1

#define RSIP_PRV_FUNC_NAME_ECDH_WRAPPED_SECP256R1                           r_rsip_wrapper_pe2_wrapped_secp256r1
#if (BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
#define RSIP_PRV_FUNC_NAME_ECDH_WRAPPED_SECP256R1_WAIT_0                    r_rsip_wrapper_pe2_wrapped_secp256r1_wait_0
#define RSIP_PRV_FUNC_NAME_ECDH_WRAPPED_SECP256R1_WAIT_1                    r_rsip_wrapper_pe2_wrapped_secp256r1_wait_1
#define RSIP_PRV_FUNC_NAME_ECDH_WRAPPED_SECP256R1_END                       r_rsip_wrapper_pe2_wrapped_secp256r1_end
#endif //(BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
#define RSIP_PRV_FUNC_NAME_ECDH_PLAIN_SECP256R1                             r_rsip_wrapper_pe2_plain_secp256r1
#if (BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
#define RSIP_PRV_FUNC_NAME_ECDH_PLAIN_SECP256R1_WAIT_0                      r_rsip_wrapper_pe2_plain_secp256r1_wait_0
#define RSIP_PRV_FUNC_NAME_ECDH_PLAIN_SECP256R1_WAIT_1                      r_rsip_wrapper_pe2_plain_secp256r1_wait_1
#define RSIP_PRV_FUNC_NAME_ECDH_PLAIN_SECP256R1_END                         r_rsip_wrapper_pe2_plain_secp256r1_end
#endif //(BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)

#define RSIP_PRV_FUNC_NAME_PKI_ECDSA_VERIFY_INIT_SECP256R1                  r_rsip_wrapper_peei_secp256r1
#define RSIP_PRV_FUNC_NAME_PKI_ECDSA_VERIFY_FINAL_SECP256R1                 r_rsip_peef
#define RSIP_PRV_FUNC_NAME_PKI_CERT_KEY_IMPORT_ECC_SECP256R1                r_rsip_wrapper_pe1_secp256r1

#define RSIP_PRV_FUNC_NAME_KEY_PAIR_GENERATE_ECC_SECP384R1                  r_rsip_wrapper_pf9_secp384r1
#if (BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
#define RSIP_PRV_FUNC_NAME_KEY_PAIR_GENERATE_ECC_SECP384R1_WAIT_0           r_rsip_wrapper_pf9_secp384r1_wait_0
#define RSIP_PRV_FUNC_NAME_KEY_PAIR_GENERATE_ECC_SECP384R1_WAIT_1           r_rsip_wrapper_pf9_secp384r1_wait_1
#define RSIP_PRV_FUNC_NAME_KEY_PAIR_GENERATE_ECC_SECP384R1_END              r_rsip_wrapper_pf9_secp384r1_end
#endif //(BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
#define RSIP_PRV_FUNC_NAME_ENC_KEY_WRAP_ECC_SECP384R1_PUBLIC                r_rsip_wrapper_p6f_secp384r1_pub
#define RSIP_PRV_FUNC_NAME_ENC_KEY_WRAP_ECC_SECP384R1_PRIVATE               r_rsip_wrapper_p6f_secp384r1_priv

#define RSIP_PRV_FUNC_NAME_ECDSA_SIGN_SECP384R1                             r_rsip_wrapper_pf5_secp384r1
#if (BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
#define RSIP_PRV_FUNC_NAME_ECDSA_SIGN_SECP384R1_WAIT_0                      r_rsip_wrapper_pf5_secp384r1_wait_0
#define RSIP_PRV_FUNC_NAME_ECDSA_SIGN_SECP384R1_WAIT_1                      r_rsip_wrapper_pf5_secp384r1_wait_1
#define RSIP_PRV_FUNC_NAME_ECDSA_SIGN_SECP384R1_END                         r_rsip_wrapper_pf5_secp384r1_end
#endif //(BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
#if (BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
#define RSIP_PRV_FUNC_NAME_ECDSA_VERIFY_SECP384R1                           r_rsip_wrapper_pf7_secp384r1
#else //(BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
#define RSIP_PRV_FUNC_NAME_ECDSA_VERIFY_SECP384R1                           r_rsip_wrapper_pf6_secp384r1
#endif //(BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)

#define RSIP_PRV_FUNC_NAME_ECDH_WRAPPED_SECP384R1                           r_rsip_wrapper_p4e_wrapped_secp384r1
#if (BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
#define RSIP_PRV_FUNC_NAME_ECDH_WRAPPED_SECP384R1_WAIT_0                    r_rsip_wrapper_p4e_wrapped_secp384r1_wait_0
#define RSIP_PRV_FUNC_NAME_ECDH_WRAPPED_SECP384R1_WAIT_1                    r_rsip_wrapper_p4e_wrapped_secp384r1_wait_1
#define RSIP_PRV_FUNC_NAME_ECDH_WRAPPED_SECP384R1_END                       r_rsip_wrapper_p4e_wrapped_secp384r1_end
#endif //(BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
#define RSIP_PRV_FUNC_NAME_ECDH_PLAIN_SECP384R1                             r_rsip_wrapper_p4e_plain_secp384r1
#if (BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
#define RSIP_PRV_FUNC_NAME_ECDH_PLAIN_SECP384R1_WAIT_0                      r_rsip_wrapper_p4e_plain_secp384r1_wait_0
#define RSIP_PRV_FUNC_NAME_ECDH_PLAIN_SECP384R1_WAIT_1                      r_rsip_wrapper_p4e_plain_secp384r1_wait_1
#define RSIP_PRV_FUNC_NAME_ECDH_PLAIN_SECP384R1_END                         r_rsip_wrapper_p4e_plain_secp384r1_end
#endif //(BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)

#define RSIP_PRV_FUNC_NAME_PKI_ECDSA_VERIFY_INIT_SECP384R1                  r_rsip_wrapper_p51i_secp384r1
#define RSIP_PRV_FUNC_NAME_PKI_ECDSA_VERIFY_FINAL_SECP384R1                 r_rsip_p51f
#define RSIP_PRV_FUNC_NAME_PKI_CERT_KEY_IMPORT_ECC_SECP384R1                r_rsip_wrapper_pe1_secp384r1

#define RSIP_PRV_FUNC_NAME_KEY_PAIR_GENERATE_ECC_SECP256K1                  r_rsip_wrapper_pf4_secp256k1
#if (BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
#define RSIP_PRV_FUNC_NAME_KEY_PAIR_GENERATE_ECC_SECP256K1_WAIT_0           r_rsip_wrapper_pf4_secp256k1_wait_0
#define RSIP_PRV_FUNC_NAME_KEY_PAIR_GENERATE_ECC_SECP256K1_WAIT_1           r_rsip_wrapper_pf4_secp256k1_wait_1
#define RSIP_PRV_FUNC_NAME_KEY_PAIR_GENERATE_ECC_SECP256K1_END              r_rsip_wrapper_pf4_secp256k1_end
#endif //(BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
#define RSIP_PRV_FUNC_NAME_ENC_KEY_WRAP_ECC_SECP256K1_PUBLIC                r_rsip_wrapper_p6f_secp256k1_pub
#define RSIP_PRV_FUNC_NAME_ENC_KEY_WRAP_ECC_SECP256K1_PRIVATE               r_rsip_wrapper_p6f_secp256k1_priv
#define RSIP_PRV_FUNC_NAME_ECDSA_SIGN_SECP256K1                             r_rsip_wrapper_pf0_secp256k1
#if (BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
#define RSIP_PRV_FUNC_NAME_ECDSA_SIGN_SECP256K1_WAIT_0                      r_rsip_wrapper_pf0_secp256k1_wait_0
#define RSIP_PRV_FUNC_NAME_ECDSA_SIGN_SECP256K1_WAIT_1                      r_rsip_wrapper_pf0_secp256k1_wait_1
#define RSIP_PRV_FUNC_NAME_ECDSA_SIGN_SECP256K1_END                         r_rsip_wrapper_pf0_secp256k1_end
#endif //(BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
#define RSIP_PRV_FUNC_NAME_ECDSA_VERIFY_SECP256K1                           r_rsip_wrapper_pf1_secp256k1

#define RSIP_PRV_FUNC_NAME_KEY_PAIR_GENERATE_ECC_BRAINPOOLP256R1            r_rsip_wrapper_pf4_brainpoolp256r1
#if (BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
#define RSIP_PRV_FUNC_NAME_KEY_PAIR_GENERATE_ECC_BRAINPOOLP256R1_WAIT_0     r_rsip_wrapper_pf4_brainpoolp256r1_wait_0
#define RSIP_PRV_FUNC_NAME_KEY_PAIR_GENERATE_ECC_BRAINPOOLP256R1_WAIT_1     r_rsip_wrapper_pf4_brainpoolp256r1_wait_1
#define RSIP_PRV_FUNC_NAME_KEY_PAIR_GENERATE_ECC_BRAINPOOLP256R1_END        r_rsip_wrapper_pf4_brainpoolp256r1_end
#endif //(BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
#define RSIP_PRV_FUNC_NAME_ENC_KEY_WRAP_ECC_BRAINPOOLP256R1_PUBLIC          r_rsip_wrapper_p6f_brainpoolp256r1_pub
#define RSIP_PRV_FUNC_NAME_ENC_KEY_WRAP_ECC_BRAINPOOLP256R1_PRIVATE         r_rsip_wrapper_p6f_brainpoolp256r1_priv
#define RSIP_PRV_FUNC_NAME_ECDSA_SIGN_BRAINPOOLP256R1                       r_rsip_wrapper_pf0_brainpoolp256r1
#if (BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
#define RSIP_PRV_FUNC_NAME_ECDSA_SIGN_BRAINPOOLP256R1_WAIT_0                r_rsip_wrapper_pf0_brainpoolp256r1_wait_0
#define RSIP_PRV_FUNC_NAME_ECDSA_SIGN_BRAINPOOLP256R1_WAIT_1                r_rsip_wrapper_pf0_brainpoolp256r1_wait_1
#define RSIP_PRV_FUNC_NAME_ECDSA_SIGN_BRAINPOOLP256R1_END                   r_rsip_wrapper_pf0_brainpoolp256r1_end
#endif //(BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
#define RSIP_PRV_FUNC_NAME_ECDSA_VERIFY_BRAINPOOLP256R1                     r_rsip_wrapper_pf1_brainpoolp256r1
#define RSIP_PRV_FUNC_NAME_ECDH_WRAPPED_BRAINPOOLP256R1                     r_rsip_wrapper_pe2_wrapped_brainpoolp256r1
#if (BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
#define RSIP_PRV_FUNC_NAME_ECDH_WRAPPED_BRAINPOOLP256R1_WAIT_0              r_rsip_wrapper_pe2_wrapped_brainpoolp256r1_wait_0
#define RSIP_PRV_FUNC_NAME_ECDH_WRAPPED_BRAINPOOLP256R1_WAIT_1              r_rsip_wrapper_pe2_wrapped_brainpoolp256r1_wait_1
#define RSIP_PRV_FUNC_NAME_ECDH_WRAPPED_BRAINPOOLP256R1_END                 r_rsip_wrapper_pe2_wrapped_brainpoolp256r1_end
#endif //(BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
#define RSIP_PRV_FUNC_NAME_ECDH_PLAIN_BRAINPOOLP256R1                       r_rsip_wrapper_pe2_plain_brainpoolp256r1
#if (BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
#define RSIP_PRV_FUNC_NAME_ECDH_PLAIN_BRAINPOOLP256R1_WAIT_0                r_rsip_wrapper_pe2_plain_brainpoolp256r1_wait_0
#define RSIP_PRV_FUNC_NAME_ECDH_PLAIN_BRAINPOOLP256R1_WAIT_1                r_rsip_wrapper_pe2_plain_brainpoolp256r1_wait_1
#define RSIP_PRV_FUNC_NAME_ECDH_PLAIN_BRAINPOOLP256R1_END                   r_rsip_wrapper_pe2_plain_brainpoolp256r1_end
#endif //(BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
#define RSIP_PRV_FUNC_NAME_PKI_ECDSA_VERIFY_INIT_BRAINPOOLP256R1            r_rsip_wrapper_peei_brainpoolp256r1
#define RSIP_PRV_FUNC_NAME_PKI_ECDSA_VERIFY_FINAL_BRAINPOOLP256R1           r_rsip_peef
#define RSIP_PRV_FUNC_NAME_PKI_CERT_KEY_IMPORT_ECC_BRAINPOOLP256R1          r_rsip_wrapper_pe1_brainpoolp256r1

#define RSIP_PRV_FUNC_NAME_KEY_PAIR_GENERATE_ECC_BRAINPOOLP384R1            r_rsip_wrapper_pf9_brainpoolp384r1
#if (BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
#define RSIP_PRV_FUNC_NAME_KEY_PAIR_GENERATE_ECC_BRAINPOOLP384R1_WAIT_0     r_rsip_wrapper_pf9_brainpoolp384r1_wait_0
#define RSIP_PRV_FUNC_NAME_KEY_PAIR_GENERATE_ECC_BRAINPOOLP384R1_WAIT_1     r_rsip_wrapper_pf9_brainpoolp384r1_wait_1
#define RSIP_PRV_FUNC_NAME_KEY_PAIR_GENERATE_ECC_BRAINPOOLP384R1_END        r_rsip_wrapper_pf9_brainpoolp384r1_end
#endif //(BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
#define RSIP_PRV_FUNC_NAME_ENC_KEY_WRAP_ECC_BRAINPOOLP384R1_PUBLIC          r_rsip_wrapper_p6f_brainpoolp384r1_pub
#define RSIP_PRV_FUNC_NAME_ENC_KEY_WRAP_ECC_BRAINPOOLP384R1_PRIVATE         r_rsip_wrapper_p6f_brainpoolp384r1_priv
#define RSIP_PRV_FUNC_NAME_ECDSA_SIGN_BRAINPOOLP384R1                       r_rsip_wrapper_pf5_brainpoolp384r1
#if (BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
#define RSIP_PRV_FUNC_NAME_ECDSA_SIGN_BRAINPOOLP384R1_WAIT_0                r_rsip_wrapper_pf5_brainpoolp384r1_wait_0
#define RSIP_PRV_FUNC_NAME_ECDSA_SIGN_BRAINPOOLP384R1_WAIT_1                r_rsip_wrapper_pf5_brainpoolp384r1_wait_1
#define RSIP_PRV_FUNC_NAME_ECDSA_SIGN_BRAINPOOLP384R1_END                   r_rsip_wrapper_pf5_brainpoolp384r1_end
#endif //(BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
#if (BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
#define RSIP_PRV_FUNC_NAME_ECDSA_VERIFY_BRAINPOOLP384R1                     r_rsip_wrapper_pf7_brainpoolp384r1
#else //(BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
#define RSIP_PRV_FUNC_NAME_ECDSA_VERIFY_BRAINPOOLP384R1                     r_rsip_wrapper_pf6_brainpoolp384r1
#endif //(BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
#define RSIP_PRV_FUNC_NAME_ECDH_WRAPPED_BRAINPOOLP384R1                     r_rsip_wrapper_p4e_wrapped_brainpoolp384r1
#if (BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
#define RSIP_PRV_FUNC_NAME_ECDH_WRAPPED_BRAINPOOLP384R1_WAIT_0              r_rsip_wrapper_p4e_wrapped_brainpoolp384r1_wait_0
#define RSIP_PRV_FUNC_NAME_ECDH_WRAPPED_BRAINPOOLP384R1_WAIT_1              r_rsip_wrapper_p4e_wrapped_brainpoolp384r1_wait_1
#define RSIP_PRV_FUNC_NAME_ECDH_WRAPPED_BRAINPOOLP384R1_END                 r_rsip_wrapper_p4e_wrapped_brainpoolp384r1_end
#endif //(BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
#define RSIP_PRV_FUNC_NAME_ECDH_PLAIN_BRAINPOOLP384R1                       r_rsip_wrapper_p4e_plain_brainpoolp384r1
#if (BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
#define RSIP_PRV_FUNC_NAME_ECDH_PLAIN_BRAINPOOLP384R1_WAIT_0                r_rsip_wrapper_p4e_plain_brainpoolp384r1_wait_0
#define RSIP_PRV_FUNC_NAME_ECDH_PLAIN_BRAINPOOLP384R1_WAIT_1                r_rsip_wrapper_p4e_plain_brainpoolp384r1_wait_1
#define RSIP_PRV_FUNC_NAME_ECDH_PLAIN_BRAINPOOLP384R1_END                   r_rsip_wrapper_p4e_plain_brainpoolp384r1_end
#endif //(BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
#define RSIP_PRV_FUNC_NAME_PKI_ECDSA_VERIFY_INIT_BRAINPOOLP384R1            r_rsip_wrapper_p51i_brainpoolp384r1
#define RSIP_PRV_FUNC_NAME_PKI_ECDSA_VERIFY_FINAL_BRAINPOOLP384R1           r_rsip_p51f
#define RSIP_PRV_FUNC_NAME_PKI_CERT_KEY_IMPORT_ECC_BRAINPOOLP384R1          r_rsip_wrapper_pe1_brainpoolp384r1

#define RSIP_PRV_FUNC_NAME_KEY_PAIR_GENERATE_ECC_EDWARDS25519               r_rsip_wrapper_p1a_edwards25519
#define RSIP_PRV_FUNC_NAME_ENC_KEY_WRAP_ECC_EDWARDS25519_PUBLIC             r_rsip_wrapper_p6f_edwards25519_pub
#define RSIP_PRV_FUNC_NAME_ENC_KEY_WRAP_ECC_EDWARDS25519_PRIVATE            r_rsip_wrapper_p6f_edwards25519_priv
#define RSIP_PRV_FUNC_NAME_EDDSA_SIGN_EDWARDS25519                          r_rsip_wrapper_p18_edwards25519
#define RSIP_PRV_FUNC_NAME_EDDSA_VERIFY_EDWARDS25519                        r_rsip_wrapper_p19_edwards25519
#if (BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
#define RSIP_PRV_FUNC_NAME_KEY_GENERATE_HMAC_SHA224                         r_rsip_p0a
#define RSIP_PRV_FUNC_NAME_ENC_KEY_WRAP_HMAC_SHA224                         r_rsip_wrapper_p6f_hmacsha224
#endif //(BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)

#define RSIP_PRV_FUNC_NAME_SHA1SHA2_INIT                                    r_rsip_p73i
#define RSIP_PRV_FUNC_NAME_SHA1SHA2_RESUME                                  r_rsip_p73r
#define RSIP_PRV_FUNC_NAME_SHA1SHA2_UPDATE                                  r_rsip_p73u
#define RSIP_PRV_FUNC_NAME_SHA1SHA2_SUSPEND                                 r_rsip_p73s
#define RSIP_PRV_FUNC_NAME_SHA1SHA2_FINAL                                   r_rsip_p73f

#define RSIP_PRV_FUNC_NAME_HMAC_SHA1SHA2_INIT                               r_rsip_p75i
#define RSIP_PRV_FUNC_NAME_HMAC_SHA1SHA2_RESUME                             r_rsip_p75r
#define RSIP_PRV_FUNC_NAME_HMAC_SHA1SHA2_UPDATE                             r_rsip_p75u
#define RSIP_PRV_FUNC_NAME_HMAC_SHA1SHA2_SUSPEND                            r_rsip_p75s
#define RSIP_PRV_FUNC_NAME_HMAC_SHA1SHA2_FINAL                              r_rsip_p75f

#define RSIP_PRV_FUNC_NAME_KDF_SHA1SHA2_INIT                                r_rsip_pefi
#define RSIP_PRV_FUNC_NAME_KDF_SHA1SHA2_RESUME                              r_rsip_pefr
#define RSIP_PRV_FUNC_NAME_KDF_SHA1SHA2_ENC_UPDATE                          r_rsip_pefe
#define RSIP_PRV_FUNC_NAME_KDF_SHA1SHA2_UPDATE                              r_rsip_pefu
#define RSIP_PRV_FUNC_NAME_KDF_SHA1SHA2_SUSPEND                             r_rsip_pefs
#define RSIP_PRV_FUNC_NAME_KDF_SHA1SHA2_FINAL                               r_rsip_peff

#define RSIP_PRV_FUNC_NAME_KDF_HMAC_SHA1SHA2_INIT                           r_rsip_pe5i
#define RSIP_PRV_FUNC_NAME_KDF_HMAC_SHA1SHA2_RESUME                         r_rsip_pe5r
#define RSIP_PRV_FUNC_NAME_KDF_HMAC_SHA1SHA2_ENC_UPDATE                     r_rsip_pe5e
#define RSIP_PRV_FUNC_NAME_KDF_HMAC_SHA1SHA2_UPDATE                         r_rsip_pe5u
#define RSIP_PRV_FUNC_NAME_KDF_HMAC_SHA1SHA2_SUSPEND                        r_rsip_pe5s
#define RSIP_PRV_FUNC_NAME_KDF_HMAC_SHA1SHA2_FINAL                          r_rsip_pe5f

#if (BSP_FEATURE_RSIP_RSIP_E31A_SUPPORTED == 1)
#define RSIP_PRV_FUNC_NAME_KEY_GENERATE_HMAC_SHA256                         r_rsip_wrapper_p55_hmacsha256
#elif (BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
#define RSIP_PRV_FUNC_NAME_KEY_GENERATE_HMAC_SHA256                         r_rsip_p0b
#endif
#define RSIP_PRV_FUNC_NAME_ENC_KEY_WRAP_HMAC_SHA256                         r_rsip_wrapper_p6f_hmacsha256

#if (BSP_FEATURE_RSIP_RSIP_E31A_SUPPORTED == 1)
#define RSIP_PRV_FUNC_NAME_KEY_GENERATE_HMAC_SHA384                         r_rsip_wrapper_p55_hmacsha384
#elif (BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
#define RSIP_PRV_FUNC_NAME_KEY_GENERATE_HMAC_SHA384                         r_rsip_p3c
#endif
#define RSIP_PRV_FUNC_NAME_ENC_KEY_WRAP_HMAC_SHA384                         r_rsip_wrapper_p6f_hmacsha384

#if (BSP_FEATURE_RSIP_RSIP_E31A_SUPPORTED == 1)
#define RSIP_PRV_FUNC_NAME_KEY_GENERATE_HMAC_SHA512                         r_rsip_wrapper_p55_hmacsha512
#elif (BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
#define RSIP_PRV_FUNC_NAME_KEY_GENERATE_HMAC_SHA512                         r_rsip_p3d
#endif
#define RSIP_PRV_FUNC_NAME_ENC_KEY_WRAP_HMAC_SHA512                         r_rsip_wrapper_p6f_hmacsha512

#if (BSP_FEATURE_RSIP_RSIP_E31A_SUPPORTED == 1)
#define RSIP_PRV_FUNC_NAME_KEY_GENERATE_HMAC_SHA512_224                     r_rsip_wrapper_p55_hmacsha512_224
#elif (BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
#define RSIP_PRV_FUNC_NAME_KEY_GENERATE_HMAC_SHA512_224                     r_rsip_p3e
#endif
#define RSIP_PRV_FUNC_NAME_ENC_KEY_WRAP_HMAC_SHA512_224                     r_rsip_wrapper_p6f_hmacsha512_224

#if (BSP_FEATURE_RSIP_RSIP_E31A_SUPPORTED == 1)
#define RSIP_PRV_FUNC_NAME_KEY_GENERATE_HMAC_SHA512_256                     r_rsip_wrapper_p55_hmacsha512_256
#elif (BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
#define RSIP_PRV_FUNC_NAME_KEY_GENERATE_HMAC_SHA512_256                     r_rsip_p3f
#endif
#define RSIP_PRV_FUNC_NAME_ENC_KEY_WRAP_HMAC_SHA512_256                     r_rsip_wrapper_p6f_hmacsha512_256

#if (BSP_FEATURE_RSIP_RSIP_E31A_SUPPORTED == 1)
#define RSIP_PRV_FUNC_NAME_KDF_SHA_ECDH_SECRET_MSG_WRAP_SHA256              r_rsip_wrapper_pe3_sha256_encmsg
#elif (BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
#define RSIP_PRV_FUNC_NAME_KDF_SHA_ECDH_SECRET_MSG_WRAP_SHA256              r_rsip_wrapper_pe3_sha256
#endif
#define RSIP_PRV_FUNC_NAME_KDF_SHA_DERIVED_KEY_IMPORT_SHA256_AES_128        r_rsip_wrapper_pe7_sha256_aes128
#define RSIP_PRV_FUNC_NAME_KDF_SHA_DERIVED_KEY_IMPORT_SHA256_AES_256        r_rsip_wrapper_pe7_sha256_aes256
#define RSIP_PRV_FUNC_NAME_KDF_SHA_DERIVED_IV_WRAP_SHA256_AES               r_rsip_wrapper_pe7_sha256_iv_aes

#if (BSP_FEATURE_RSIP_RSIP_E31A_SUPPORTED == 1)
#define RSIP_PRV_FUNC_NAME_KDF_SHA_ECDH_SECRET_MSG_WRAP_SHA384              r_rsip_wrapper_pe3_sha384_encmsg
#elif (BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
#define RSIP_PRV_FUNC_NAME_KDF_SHA_ECDH_SECRET_MSG_WRAP_SHA384              r_rsip_wrapper_pe3_sha384
#endif
#define RSIP_PRV_FUNC_NAME_KDF_SHA_DERIVED_KEY_IMPORT_SHA384_AES_128        r_rsip_wrapper_pe7_sha384_aes128
#define RSIP_PRV_FUNC_NAME_KDF_SHA_DERIVED_KEY_IMPORT_SHA384_AES_256        r_rsip_wrapper_pe7_sha384_aes256
#define RSIP_PRV_FUNC_NAME_KDF_SHA_DERIVED_IV_WRAP_SHA384_AES               r_rsip_wrapper_pe7_sha384_iv_aes

#if (BSP_FEATURE_RSIP_RSIP_E31A_SUPPORTED == 1)
#define RSIP_PRV_FUNC_NAME_KDF_ECDH_SECRET_KEY_IMPORT_SHA256                r_rsip_wrapper_pe3_sha256_enckey
#define RSIP_PRV_FUNC_NAME_KDF_ECDH_SECRET_MSG_WRAP_SHA256                  r_rsip_wrapper_pe3_sha256_encmsg
#elif (BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
#define RSIP_PRV_FUNC_NAME_KDF_ECDH_SECRET_KEY_IMPORT_SHA256                r_rsip_wrapper_pe4_sha256
#define RSIP_PRV_FUNC_NAME_KDF_ECDH_SECRET_MSG_WRAP_SHA256                  r_rsip_wrapper_pe3_sha256
#endif
#define RSIP_PRV_FUNC_NAME_KDF_MAC_KEY_IMPORT_SHA256                        r_rsip_wrapper_pe6_sha256
#define RSIP_PRV_FUNC_NAME_KDF_DERIVED_KEY_IMPORT_SHA256_AES_128            r_rsip_wrapper_pe7_sha256_aes128
#define RSIP_PRV_FUNC_NAME_KDF_DERIVED_KEY_IMPORT_SHA256_AES_256            r_rsip_wrapper_pe7_sha256_aes256
#define RSIP_PRV_FUNC_NAME_KDF_DERIVED_KEY_IMPORT_SHA256_HMAC_SHA1          NULL
#define RSIP_PRV_FUNC_NAME_KDF_DERIVED_KEY_IMPORT_SHA256_HMAC_SHA256        r_rsip_wrapper_pe7_sha256_hmac_sha256
#define RSIP_PRV_FUNC_NAME_KDF_DERIVED_KEY_IMPORT_SHA256_HMAC_SHA384        r_rsip_wrapper_pe7_sha256_hmac_sha384
#define RSIP_PRV_FUNC_NAME_KDF_DERIVED_KEY_IMPORT_SHA256_HMAC_SHA512        NULL
#define RSIP_PRV_FUNC_NAME_KDF_DERIVED_IV_WRAP_SHA256_AES                   r_rsip_wrapper_pe7_sha256_iv_aes
#define RSIP_PRV_FUNC_NAME_KDF_DERIVED_IV_WRAP_SHA256_TLS12                 NULL
#define RSIP_PRV_FUNC_NAME_KDF_DERIVED_IV_WRAP_SHA256_TLS13                 NULL

#if (BSP_FEATURE_RSIP_RSIP_E31A_SUPPORTED == 1)
#define RSIP_PRV_FUNC_NAME_KDF_ECDH_SECRET_KEY_IMPORT_SHA384                r_rsip_wrapper_pe3_sha384_enckey
#define RSIP_PRV_FUNC_NAME_KDF_ECDH_SECRET_MSG_WRAP_SHA384                  r_rsip_wrapper_pe3_sha384_encmsg
#elif (BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
#define RSIP_PRV_FUNC_NAME_KDF_ECDH_SECRET_KEY_IMPORT_SHA384                r_rsip_wrapper_pe4_sha384
#define RSIP_PRV_FUNC_NAME_KDF_ECDH_SECRET_MSG_WRAP_SHA384                  r_rsip_wrapper_pe3_sha384
#endif
#define RSIP_PRV_FUNC_NAME_KDF_MAC_KEY_IMPORT_SHA384                        r_rsip_wrapper_pe6_sha384
#define RSIP_PRV_FUNC_NAME_KDF_DERIVED_KEY_IMPORT_SHA384_AES_128            r_rsip_wrapper_pe7_sha384_aes128
#define RSIP_PRV_FUNC_NAME_KDF_DERIVED_KEY_IMPORT_SHA384_AES_256            r_rsip_wrapper_pe7_sha384_aes256
#define RSIP_PRV_FUNC_NAME_KDF_DERIVED_KEY_IMPORT_SHA384_HMAC_SHA1          NULL
#define RSIP_PRV_FUNC_NAME_KDF_DERIVED_KEY_IMPORT_SHA384_HMAC_SHA256        r_rsip_wrapper_pe7_sha384_hmac_sha256
#define RSIP_PRV_FUNC_NAME_KDF_DERIVED_KEY_IMPORT_SHA384_HMAC_SHA384        r_rsip_wrapper_pe7_sha384_hmac_sha384
#define RSIP_PRV_FUNC_NAME_KDF_DERIVED_KEY_IMPORT_SHA384_HMAC_SHA512        NULL
#define RSIP_PRV_FUNC_NAME_KDF_DERIVED_IV_WRAP_SHA384_AES                   r_rsip_wrapper_pe7_sha384_iv_aes
#define RSIP_PRV_FUNC_NAME_KDF_DERIVED_IV_WRAP_SHA384_TLS12                 NULL
#define RSIP_PRV_FUNC_NAME_KDF_DERIVED_IV_WRAP_SHA384_TLS13                 NULL

#define RSIP_PRV_FUNC_NAME_RFC3394_AES_128_KEY_WRAP                         r_rsip_wrapper_p8f_aes128
#define RSIP_PRV_FUNC_NAME_RFC3394_AES_128_KEY_UNWRAP                       r_rsip_wrapper_p90_aes128
#define RSIP_PRV_FUNC_NAME_RFC3394_AES_256_KEY_WRAP                         r_rsip_wrapper_p8f_aes256
#define RSIP_PRV_FUNC_NAME_RFC3394_AES_256_KEY_UNWRAP                       r_rsip_wrapper_p90_aes256

#define RSIP_PRV_FUNC_NAME_OTF_CHANNEL_0_AES_128                            NULL
#if (BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
#define RSIP_PRV_FUNC_NAME_OTF_CHANNEL_0_AES_256                            r_rsip_wrapper_p2d_ch0
#else //(BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
#define RSIP_PRV_FUNC_NAME_OTF_CHANNEL_0_AES_256                            NULL
#endif //(BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
#define RSIP_PRV_FUNC_NAME_OTF_CHANNEL_1_AES_128                            NULL
#define RSIP_PRV_FUNC_NAME_OTF_CHANNEL_1_AES_256                            NULL

#if (BSP_FEATURE_RSIP_RSIP_E31A_SUPPORTED == 1)
#define RSIP_PRV_FUNC_NAME_XDLMS_INITIATEREQUEST_AES_128                    r_rsip_wrapper_pda_aes128gcm
#define RSIP_PRV_FUNC_NAME_XDLMS_INITIATEREQUEST_AES_256                    r_rsip_wrapper_pdb_aes256gcm
#elif (BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
#define RSIP_PRV_FUNC_NAME_XDLMS_INITIATEREQUEST_AES_128                    NULL
#define RSIP_PRV_FUNC_NAME_XDLMS_INITIATEREQUEST_AES_256                    NULL
#endif

/* Key update inst data word */
#define RSIP_OEM_KEY_SIZE_DUMMY_INST_DATA_WORD                              (0U)
#define RSIP_OEM_KEY_SIZE_AES128_INST_DATA_WORD                             (8U)
#define RSIP_OEM_KEY_SIZE_AES192_INST_DATA_WORD                             (12U)
#define RSIP_OEM_KEY_SIZE_AES256_INST_DATA_WORD                             (12U)
#define RSIP_OEM_KEY_SIZE_AES128_XTS_INST_DATA_WORD                         (12U)
#define RSIP_OEM_KEY_SIZE_AES256_XTS_INST_DATA_WORD                         (20U)

#define RSIP_OEM_KEY_SIZE_ECC_SECP256R1_PUBLIC_KEY_INST_DATA_WORD           (20U)
#define RSIP_OEM_KEY_SIZE_ECC_SECP256R1_PRIVATE_KEY_INST_DATA_WORD          (12U)
#define RSIP_OEM_KEY_SIZE_ECC_SECP384R1_PUBLIC_KEY_INST_DATA_WORD           (28U)
#define RSIP_OEM_KEY_SIZE_ECC_SECP384R1_PRIVATE_KEY_INST_DATA_WORD          (16U)
#define RSIP_OEM_KEY_SIZE_ECC_SECP256K1_PUBLIC_KEY_INST_DATA_WORD           (20U)
#define RSIP_OEM_KEY_SIZE_ECC_SECP256K1_PRIVATE_KEY_INST_DATA_WORD          (12U)
#define RSIP_OEM_KEY_SIZE_ECC_BRAINPOOLP256R1_PUBLIC_KEY_INST_DATA_WORD     (20U)
#define RSIP_OEM_KEY_SIZE_ECC_BRAINPOOLP256R1_PRIVATE_KEY_INST_DATA_WORD    (12U)
#define RSIP_OEM_KEY_SIZE_ECC_BRAINPOOLP384R1_PUBLIC_KEY_INST_DATA_WORD     (28U)
#define RSIP_OEM_KEY_SIZE_ECC_BRAINPOOLP384R1_PRIVATE_KEY_INST_DATA_WORD    (16U)
#define RSIP_OEM_KEY_SIZE_ECC_EDWARDS25519_PUBLIC_KEY_INST_DATA_WORD        (12U)
#define RSIP_OEM_KEY_SIZE_ECC_EDWARDS25519_PRIVATE_KEY_INST_DATA_WORD       (12U)

#define RSIP_OEM_KEY_SIZE_HMAC_SHA224_KEY_INST_DATA_WORD                    (12U)
#define RSIP_OEM_KEY_SIZE_HMAC_SHA256_KEY_INST_DATA_WORD                    (12U)
#define RSIP_OEM_KEY_SIZE_HMAC_SHA384_KEY_INST_DATA_WORD                    (16U)
#define RSIP_OEM_KEY_SIZE_HMAC_SHA512_KEY_INST_DATA_WORD                    (20U)
#define RSIP_OEM_KEY_SIZE_HMAC_SHA512_224_KEY_INST_DATA_WORD                (20U)
#define RSIP_OEM_KEY_SIZE_HMAC_SHA512_256_KEY_INST_DATA_WORD                (20U)

#define RSIP_PRV_PKI_HASH_TYPE_SHA1                                         (0U)
#define RSIP_PRV_PKI_HASH_TYPE_SHA224                                       (0U)
#define RSIP_PRV_PKI_HASH_TYPE_SHA256                                       (1U)
#define RSIP_PRV_PKI_HASH_TYPE_SHA384                                       (4U)
#define RSIP_PRV_PKI_HASH_TYPE_SHA512                                       (5U)
#define RSIP_PRV_PKI_HASH_TYPE_SHA512_224                                   (2U)
#define RSIP_PRV_PKI_HASH_TYPE_SHA512_256                                   (3U)

typedef enum e_rsip_ecc_curve_type
{
    RSIP_ECC_CURVE_TYPE_NIST,
    RSIP_ECC_CURVE_TYPE_BRAINPOOL,
    RSIP_ECC_CURVE_TYPE_KOBLITZ
} rsip_ecc_type_t;

/**********************************************************************************************************************
 * Public Function Prototypes
 **********************************************************************************************************************/
#if (BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
rsip_ret_t r_rsip_wrapper_pf0_secp256r1(const uint32_t InData_KeyIndex[], const uint32_t InData_MsgDgst[]);
rsip_ret_t r_rsip_wrapper_pf0_secp256r1_wait_0(void);
rsip_ret_t r_rsip_wrapper_pf0_secp256r1_wait_1(void);
rsip_ret_t r_rsip_wrapper_pf0_secp256r1_end(uint32_t OutData_Signature[]);
#else //(BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
rsip_ret_t r_rsip_wrapper_pf0_secp256r1(const uint32_t InData_KeyIndex[],
                                        const uint32_t InData_MsgDgst[],
                                        uint32_t       OutData_Signature[]);
#endif //(BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
rsip_ret_t r_rsip_wrapper_pf1_secp256r1(const uint32_t InData_KeyIndex[],
                                        const uint32_t InData_MsgDgst[],
                                        const uint32_t InData_Signature[]);
#if (BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
rsip_ret_t r_rsip_wrapper_pf4_secp256r1(void);
rsip_ret_t r_rsip_wrapper_pf4_secp256r1_wait_0(void);
rsip_ret_t r_rsip_wrapper_pf4_secp256r1_wait_1(void);
rsip_ret_t r_rsip_wrapper_pf4_secp256r1_end(uint32_t OutData_PubKeyIndex[], uint32_t OutData_PrivKeyIndex[]);
rsip_ret_t r_rsip_wrapper_pf5_secp384r1(const uint32_t InData_KeyIndex[], const uint32_t InData_MsgDgst[]);
rsip_ret_t r_rsip_wrapper_pf5_secp384r1_wait_0(void);
rsip_ret_t r_rsip_wrapper_pf5_secp384r1_wait_1(void);
rsip_ret_t r_rsip_wrapper_pf5_secp384r1_end(uint32_t OutData_Signature[]);
#else //(BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
rsip_ret_t r_rsip_wrapper_pf4_secp256r1(uint32_t OutData_PubKeyIndex[], uint32_t OutData_PrivKeyIndex[]);
rsip_ret_t r_rsip_wrapper_pf5_secp384r1(const uint32_t InData_KeyIndex[],
                                        const uint32_t InData_MsgDgst[],
                                        uint32_t       OutData_Signature[]);
#endif //(BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
#if (BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
rsip_ret_t r_rsip_wrapper_pf7_secp384r1(const uint32_t InData_KeyIndex[],
                                        const uint32_t InData_MsgDgst[],
                                        const uint32_t InData_Signature[]);
#else //(BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
rsip_ret_t r_rsip_wrapper_pf6_secp384r1(const uint32_t InData_KeyIndex[],
                                        const uint32_t InData_MsgDgst[],
                                        const uint32_t InData_Signature[]);
#endif //(BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
#if (BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
rsip_ret_t r_rsip_wrapper_pf9_secp384r1(void);
rsip_ret_t r_rsip_wrapper_pf9_secp384r1_wait_0(void);
rsip_ret_t r_rsip_wrapper_pf9_secp384r1_wait_1(void);
rsip_ret_t r_rsip_wrapper_pf9_secp384r1_end(uint32_t OutData_PubKeyIndex[], uint32_t OutData_PrivKeyIndex[]);
rsip_ret_t r_rsip_wrapper_pf0_secp256k1(const uint32_t InData_KeyIndex[], const uint32_t InData_MsgDgst[]);
rsip_ret_t r_rsip_wrapper_pf0_secp256k1_wait_0(void);
rsip_ret_t r_rsip_wrapper_pf0_secp256k1_wait_1(void);
rsip_ret_t r_rsip_wrapper_pf0_secp256k1_end(uint32_t OutData_Signature[]);
#else //(BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
rsip_ret_t r_rsip_wrapper_pf9_secp384r1(uint32_t OutData_PubKeyIndex[], uint32_t OutData_PrivKeyIndex[]);
rsip_ret_t r_rsip_wrapper_pf0_secp256k1(const uint32_t InData_KeyIndex[],
                                        const uint32_t InData_MsgDgst[],
                                        uint32_t       OutData_Signature[]);
#endif //(BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
rsip_ret_t r_rsip_wrapper_pf1_secp256k1(const uint32_t InData_KeyIndex[],
                                        const uint32_t InData_MsgDgst[],
                                        const uint32_t InData_Signature[]);
#if (BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
rsip_ret_t r_rsip_wrapper_pf4_secp256k1(void);
rsip_ret_t r_rsip_wrapper_pf4_secp256k1_wait_0(void);
rsip_ret_t r_rsip_wrapper_pf4_secp256k1_wait_1(void);
rsip_ret_t r_rsip_wrapper_pf4_secp256k1_end(uint32_t OutData_PubKeyIndex[], uint32_t OutData_PrivKeyIndex[]);
rsip_ret_t r_rsip_wrapper_pf0_brainpoolp256r1(const uint32_t InData_KeyIndex[], const uint32_t InData_MsgDgst[]);
rsip_ret_t r_rsip_wrapper_pf0_brainpoolp256r1_wait_0(void);
rsip_ret_t r_rsip_wrapper_pf0_brainpoolp256r1_wait_1(void);
rsip_ret_t r_rsip_wrapper_pf0_brainpoolp256r1_end(uint32_t OutData_Signature[]);
#else //(BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
rsip_ret_t r_rsip_wrapper_pf4_secp256k1(uint32_t OutData_PubKeyIndex[], uint32_t OutData_PrivKeyIndex[]);
rsip_ret_t r_rsip_wrapper_pf0_brainpoolp256r1(const uint32_t InData_KeyIndex[],
                                              const uint32_t InData_MsgDgst[],
                                              uint32_t       OutData_Signature[]);
#endif //(BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
rsip_ret_t r_rsip_wrapper_pf1_brainpoolp256r1(const uint32_t InData_KeyIndex[],
                                              const uint32_t InData_MsgDgst[],
                                              const uint32_t InData_Signature[]);
#if (BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
rsip_ret_t r_rsip_wrapper_pf4_brainpoolp256r1(void);
rsip_ret_t r_rsip_wrapper_pf4_brainpoolp256r1_wait_0(void);
rsip_ret_t r_rsip_wrapper_pf4_brainpoolp256r1_wait_1(void);
rsip_ret_t r_rsip_wrapper_pf4_brainpoolp256r1_end(uint32_t OutData_PubKeyIndex[], uint32_t OutData_PrivKeyIndex[]);
rsip_ret_t r_rsip_wrapper_pf5_brainpoolp384r1(const uint32_t InData_KeyIndex[], const uint32_t InData_MsgDgst[]);
rsip_ret_t r_rsip_wrapper_pf5_brainpoolp384r1_wait_0(void);
rsip_ret_t r_rsip_wrapper_pf5_brainpoolp384r1_wait_1(void);
rsip_ret_t r_rsip_wrapper_pf5_brainpoolp384r1_end(uint32_t OutData_Signature[]);
#else //(BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
rsip_ret_t r_rsip_wrapper_pf4_brainpoolp256r1(uint32_t OutData_PubKeyIndex[], uint32_t OutData_PrivKeyIndex[]);
rsip_ret_t r_rsip_wrapper_pf5_brainpoolp384r1(const uint32_t InData_KeyIndex[],
                                              const uint32_t InData_MsgDgst[],
                                              uint32_t       OutData_Signature[]);
#endif //(BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
#if (BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
rsip_ret_t r_rsip_wrapper_pf7_brainpoolp384r1(const uint32_t InData_KeyIndex[],
                                              const uint32_t InData_MsgDgst[],
                                              const uint32_t InData_Signature[]);
#else //(BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
rsip_ret_t r_rsip_wrapper_pf6_brainpoolp384r1(const uint32_t InData_KeyIndex[],
                                              const uint32_t InData_MsgDgst[],
                                              const uint32_t InData_Signature[]);
#endif //(BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
#if (BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
rsip_ret_t r_rsip_wrapper_pf9_brainpoolp384r1(void);
rsip_ret_t r_rsip_wrapper_pf9_brainpoolp384r1_wait_0(void);
rsip_ret_t r_rsip_wrapper_pf9_brainpoolp384r1_wait_1(void);
rsip_ret_t r_rsip_wrapper_pf9_brainpoolp384r1_end(uint32_t OutData_PubKeyIndex[], uint32_t OutData_PrivKeyIndex[]);
#else //(BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
rsip_ret_t r_rsip_wrapper_pf9_brainpoolp384r1(uint32_t OutData_PubKeyIndex[], uint32_t OutData_PrivKeyIndex[]);
#endif //(BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
rsip_ret_t r_rsip_wrapper_p18_edwards25519(const uint32_t InData_PrivKeyIndex[],
                                           const uint32_t InData_PubKeyIndex[],
                                           const uint32_t InData_Msg[],
                                           const uint64_t InData_MsgLen,
                                           uint32_t       OutData_Signature[]);
rsip_ret_t r_rsip_wrapper_p19_edwards25519(const uint32_t InData_KeyIndex[],
                                           const uint32_t InData_Msg[],
                                           const uint64_t InData_MsgLen,
                                           const uint32_t InData_Signature[]);
rsip_ret_t r_rsip_wrapper_p1a_edwards25519(uint32_t OutData_PubKeyIndex[], uint32_t OutData_PrivKeyIndex[]);
rsip_ret_t r_rsip_wrapper_p6f_aes128(const uint32_t InData_IV[],
                                     const uint32_t InData_InstData[],
                                     uint32_t       OutData_KeyIndex[]);
rsip_ret_t r_rsip_wrapper_p6f_aes256(const uint32_t InData_IV[],
                                     const uint32_t InData_InstData[],
                                     uint32_t       OutData_KeyIndex[]);
#if (BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
rsip_ret_t r_rsip_wrapper_p6f_aes128xts(const uint32_t InData_IV[],
                                        const uint32_t InData_InstData[],
                                        uint32_t       OutData_KeyIndex[]);
rsip_ret_t r_rsip_wrapper_p6f_aes256xts(const uint32_t InData_IV[],
                                        const uint32_t InData_InstData[],
                                        uint32_t       OutData_KeyIndex[]);
#endif //(BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
rsip_ret_t r_rsip_wrapper_p6f_secp256r1_pub(const uint32_t InData_IV[],
                                            const uint32_t InData_InstData[],
                                            uint32_t       OutData_KeyIndex[]);
rsip_ret_t r_rsip_wrapper_p6f_secp256r1_priv(const uint32_t InData_IV[],
                                             const uint32_t InData_InstData[],
                                             uint32_t       OutData_KeyIndex[]);
rsip_ret_t r_rsip_wrapper_p6f_secp384r1_pub(const uint32_t InData_IV[],
                                            const uint32_t InData_InstData[],
                                            uint32_t       OutData_KeyIndex[]);
rsip_ret_t r_rsip_wrapper_p6f_secp384r1_priv(const uint32_t InData_IV[],
                                             const uint32_t InData_InstData[],
                                             uint32_t       OutData_KeyIndex[]);
rsip_ret_t r_rsip_wrapper_p6f_secp256k1_pub(const uint32_t InData_IV[],
                                            const uint32_t InData_InstData[],
                                            uint32_t       OutData_KeyIndex[]);
rsip_ret_t r_rsip_wrapper_p6f_secp256k1_priv(const uint32_t InData_IV[],
                                             const uint32_t InData_InstData[],
                                             uint32_t       OutData_KeyIndex[]);
rsip_ret_t r_rsip_wrapper_p6f_brainpoolp256r1_pub(const uint32_t InData_IV[],
                                                  const uint32_t InData_InstData[],
                                                  uint32_t       OutData_KeyIndex[]);
rsip_ret_t r_rsip_wrapper_p6f_brainpoolp256r1_priv(const uint32_t InData_IV[],
                                                   const uint32_t InData_InstData[],
                                                   uint32_t       OutData_KeyIndex[]);
rsip_ret_t r_rsip_wrapper_p6f_brainpoolp384r1_pub(const uint32_t InData_IV[],
                                                  const uint32_t InData_InstData[],
                                                  uint32_t       OutData_KeyIndex[]);
rsip_ret_t r_rsip_wrapper_p6f_brainpoolp384r1_priv(const uint32_t InData_IV[],
                                                   const uint32_t InData_InstData[],
                                                   uint32_t       OutData_KeyIndex[]);
rsip_ret_t r_rsip_wrapper_p6f_edwards25519_pub(const uint32_t InData_IV[],
                                               const uint32_t InData_InstData[],
                                               uint32_t       OutData_KeyIndex[]);
rsip_ret_t r_rsip_wrapper_p6f_edwards25519_priv(const uint32_t InData_IV[],
                                                const uint32_t InData_InstData[],
                                                uint32_t       OutData_KeyIndex[]);
#if (BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
rsip_ret_t r_rsip_wrapper_p6f_hmacsha224(const uint32_t InData_IV[],
                                         const uint32_t InData_InstData[],
                                         uint32_t       OutData_KeyIndex[]);
#endif //(BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
rsip_ret_t r_rsip_wrapper_p6f_hmacsha256(const uint32_t InData_IV[],
                                         const uint32_t InData_InstData[],
                                         uint32_t       OutData_KeyIndex[]);
rsip_ret_t r_rsip_wrapper_p6f_hmacsha384(const uint32_t InData_IV[],
                                         const uint32_t InData_InstData[],
                                         uint32_t       OutData_KeyIndex[]);
rsip_ret_t r_rsip_wrapper_p6f_hmacsha512(const uint32_t InData_IV[],
                                         const uint32_t InData_InstData[],
                                         uint32_t       OutData_KeyIndex[]);
rsip_ret_t r_rsip_wrapper_p6f_hmacsha512_224(const uint32_t InData_IV[],
                                             const uint32_t InData_InstData[],
                                             uint32_t       OutData_KeyIndex[]);
rsip_ret_t r_rsip_wrapper_p6f_hmacsha512_256(const uint32_t InData_IV[],
                                             const uint32_t InData_InstData[],
                                             uint32_t       OutData_KeyIndex[]);
#if (BSP_FEATURE_RSIP_RSIP_E31A_SUPPORTED == 1)
rsip_ret_t r_rsip_wrapper_p55_aes128(uint32_t OutData_KeyIndex[]);
rsip_ret_t r_rsip_wrapper_p55_aes256(uint32_t OutData_KeyIndex[]);
rsip_ret_t r_rsip_wrapper_p55_hmacsha256(uint32_t OutData_KeyIndex[]);
rsip_ret_t r_rsip_wrapper_p55_hmacsha384(uint32_t OutData_KeyIndex[]);
rsip_ret_t r_rsip_wrapper_p55_hmacsha512(uint32_t OutData_KeyIndex[]);
rsip_ret_t r_rsip_wrapper_p55_hmacsha512_224(uint32_t OutData_KeyIndex[]);
rsip_ret_t r_rsip_wrapper_p55_hmacsha512_256(uint32_t OutData_KeyIndex[]);
#endif /* (BSP_FEATURE_RSIP_RSIP_E31A_SUPPORTED == 1) */
rsip_ret_t r_rsip_wrapper_p8f_aes128(const uint32_t InData_KeyIndex[],
                                     const uint32_t InData_WrappedKeyType[],
                                     const uint32_t InData_WrappedKeyIndex[],
                                     uint32_t       OutData_Text[],
                                     uint32_t       KEY_INDEX_SIZE,
                                     uint32_t       WRAPPED_KEY_SIZE);
rsip_ret_t r_rsip_wrapper_p8f_aes256(const uint32_t InData_KeyIndex[],
                                     const uint32_t InData_WrappedKeyType[],
                                     const uint32_t InData_WrappedKeyIndex[],
                                     uint32_t       OutData_Text[],
                                     uint32_t       KEY_INDEX_SIZE,
                                     uint32_t       WRAPPED_KEY_SIZE);
rsip_ret_t r_rsip_wrapper_p90_aes128(const uint32_t InData_KeyIndex[],
                                     const uint32_t InData_WrappedKeyType[],
                                     const uint32_t InData_Text[],
                                     uint32_t       OutData_KeyIndex[],
                                     uint32_t       WRAPPED_KEY_SIZE,
                                     uint32_t       KEY_INDEX_SIZE);
rsip_ret_t r_rsip_wrapper_p90_aes256(const uint32_t InData_KeyIndex[],
                                     const uint32_t InData_WrappedKeyType[],
                                     const uint32_t InData_Text[],
                                     uint32_t       OutData_KeyIndex[],
                                     uint32_t       WRAPPED_KEY_SIZE,
                                     uint32_t       KEY_INDEX_SIZE);

/* AES-ECB/CBC/CTR */
rsip_ret_t r_rsip_wrapper_p47i_ecb_enc(const uint32_t InData_KeyIndex[], const uint32_t InData_IV[]);
rsip_ret_t r_rsip_wrapper_p47i_ecb_dec(const uint32_t InData_KeyIndex[], const uint32_t InData_IV[]);
rsip_ret_t r_rsip_wrapper_p47i_cbc_enc(const uint32_t InData_KeyIndex[], const uint32_t InData_IV[]);
rsip_ret_t r_rsip_wrapper_p47i_cbc_dec(const uint32_t InData_KeyIndex[], const uint32_t InData_IV[]);
rsip_ret_t r_rsip_wrapper_p47i_cbc_enc_wrapped_iv(const uint32_t InData_KeyIndex[], const uint32_t InData_IV[]);
rsip_ret_t r_rsip_wrapper_p47i_cbc_dec_wrapped_iv(const uint32_t InData_KeyIndex[], const uint32_t InData_IV[]);
rsip_ret_t r_rsip_wrapper_p47i_ctr(const uint32_t InData_KeyIndex[], const uint32_t InData_IV[]);
rsip_ret_t r_rsip_wrapper_p50i_ecb_enc(const uint32_t InData_KeyIndex[], const uint32_t InData_IV[]);
rsip_ret_t r_rsip_wrapper_p50i_ecb_dec(const uint32_t InData_KeyIndex[], const uint32_t InData_IV[]);
rsip_ret_t r_rsip_wrapper_p50i_cbc_enc(const uint32_t InData_KeyIndex[], const uint32_t InData_IV[]);
rsip_ret_t r_rsip_wrapper_p50i_cbc_dec(const uint32_t InData_KeyIndex[], const uint32_t InData_IV[]);
rsip_ret_t r_rsip_wrapper_p50i_cbc_enc_wrapped_iv(const uint32_t InData_KeyIndex[], const uint32_t InData_IV[]);
rsip_ret_t r_rsip_wrapper_p50i_cbc_dec_wrapped_iv(const uint32_t InData_KeyIndex[], const uint32_t InData_IV[]);
rsip_ret_t r_rsip_wrapper_p50i_ctr(const uint32_t InData_KeyIndex[], const uint32_t InData_IV[]);

/* AES-GCM */
rsip_ret_t r_rsip_wrapper_p29i_plain_iv(const uint32_t * InData_KeyIndex, const uint32_t * InData_IV);
rsip_ret_t r_rsip_wrapper_p29i_wrapped_iv(const uint32_t * InData_KeyIndex, const uint32_t * InData_IV);
rsip_ret_t r_rsip_wrapper_p32i_plain_iv(const uint32_t * InData_KeyIndex, const uint32_t * InData_IV);
rsip_ret_t r_rsip_wrapper_p32i_wrapped_iv(const uint32_t * InData_KeyIndex, const uint32_t * InData_IV);
rsip_ret_t r_rsip_wrapper_p34i_plain_iv(const uint32_t * InData_KeyIndex, const uint32_t * InData_IV);
rsip_ret_t r_rsip_wrapper_p34i_wrapped_iv(const uint32_t * InData_KeyIndex, const uint32_t * InData_IV);
rsip_ret_t r_rsip_wrapper_p36i_plain_iv(const uint32_t * InData_KeyIndex, const uint32_t * InData_IV);
rsip_ret_t r_rsip_wrapper_p36i_wrapped_iv(const uint32_t * InData_KeyIndex, const uint32_t * InData_IV);

/* AES-CCM */
rsip_ret_t r_rsip_wrapper_p95i_aes128ccm_encrypt(const uint32_t * InData_KeyIndex,
                                                 const uint32_t * InData_TextLen,
                                                 const uint32_t * InData_IV,
                                                 const uint32_t * InData_Header,
                                                 uint32_t         Header_Len);
#if (BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
rsip_ret_t r_rsip_wrapper_p99i_aes128ccm_decrypt(const uint32_t * InData_KeyIndex,
                                                 const uint32_t * InData_TextLen,
                                                 const uint32_t * InData_MACLength,
                                                 const uint32_t * InData_IV,
                                                 const uint32_t * InData_Header,
                                                 uint32_t         Header_Len);
#else
rsip_ret_t r_rsip_wrapper_p98i_aes128ccm_decrypt(const uint32_t * InData_KeyIndex,
                                                 const uint32_t * InData_TextLen,
                                                 const uint32_t * InData_MACLength,
                                                 const uint32_t * InData_IV,
                                                 const uint32_t * InData_Header,
                                                 uint32_t         Header_Len);
#endif //(BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
rsip_ret_t r_rsip_wrapper_pa1i_aes256ccm_encrypt(const uint32_t * InData_KeyIndex,
                                                 const uint32_t * InData_TextLen,
                                                 const uint32_t * InData_IV,
                                                 const uint32_t * InData_Header,
                                                 uint32_t         Header_Len);
rsip_ret_t r_rsip_wrapper_pa4i_aes256ccm_decrypt(const uint32_t * InData_KeyIndex,
                                                 const uint32_t * InData_TextLen,
                                                 const uint32_t * InData_MACLength,
                                                 const uint32_t * InData_IV,
                                                 const uint32_t * InData_Header,
                                                 uint32_t         Header_Len);

/* AES-MAC */
rsip_ret_t r_rsip_wrapper_p41f_aes128mac_generate(const uint32_t * InData_Text,
                                                  uint32_t       * OutData_DataT,
                                                  const uint32_t   all_msg_len);
rsip_ret_t r_rsip_wrapper_p41f_aes128mac_verify(const uint32_t * InData_Text,
                                                const uint32_t * InData_DataT,
                                                const uint32_t * InData_DataTLen,
                                                const uint32_t   all_msg_len);
rsip_ret_t r_rsip_wrapper_p44f_aes256mac_generate(const uint32_t * InData_Text,
                                                  uint32_t       * OutData_DataT,
                                                  const uint32_t   all_msg_len);
rsip_ret_t r_rsip_wrapper_p44f_aes256mac_verify(const uint32_t * InData_Text,
                                                const uint32_t * InData_DataT,
                                                const uint32_t * InData_DataTLen,
                                                const uint32_t   all_msg_len);

/* ECDH */
#if (BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
rsip_ret_t r_rsip_wrapper_pe2_wrapped_secp256r1(const uint32_t InData_PubKey[], const uint32_t InData_KeyIndex[]);
rsip_ret_t r_rsip_wrapper_pe2_wrapped_secp256r1_wait_0(void);
rsip_ret_t r_rsip_wrapper_pe2_wrapped_secp256r1_wait_1(void);
rsip_ret_t r_rsip_wrapper_pe2_wrapped_secp256r1_end(uint32_t OutData_EncSecret[]);

rsip_ret_t r_rsip_wrapper_pe2_plain_secp256r1(const uint32_t InData_PubKey[], const uint32_t InData_KeyIndex[]);
rsip_ret_t r_rsip_wrapper_pe2_plain_secp256r1_wait_0(void);
rsip_ret_t r_rsip_wrapper_pe2_plain_secp256r1_wait_1(void);
rsip_ret_t r_rsip_wrapper_pe2_plain_secp256r1_end(uint32_t OutData_EncSecret[]);

rsip_ret_t r_rsip_wrapper_pe2_wrapped_brainpoolp256r1(const uint32_t InData_PubKey[], const uint32_t InData_KeyIndex[]);
rsip_ret_t r_rsip_wrapper_pe2_wrapped_brainpoolp256r1_wait_0(void);
rsip_ret_t r_rsip_wrapper_pe2_wrapped_brainpoolp256r1_wait_1(void);
rsip_ret_t r_rsip_wrapper_pe2_wrapped_brainpoolp256r1_end(uint32_t OutData_EncSecret[]);

rsip_ret_t r_rsip_wrapper_pe2_plain_brainpoolp256r1(const uint32_t InData_PubKey[], const uint32_t InData_KeyIndex[]);
rsip_ret_t r_rsip_wrapper_pe2_plain_brainpoolp256r1_wait_0(void);
rsip_ret_t r_rsip_wrapper_pe2_plain_brainpoolp256r1_wait_1(void);
rsip_ret_t r_rsip_wrapper_pe2_plain_brainpoolp256r1_end(uint32_t OutData_EncSecret[]);

rsip_ret_t r_rsip_wrapper_p4e_wrapped_secp384r1(const uint32_t InData_PubKey[], const uint32_t InData_KeyIndex[]);
rsip_ret_t r_rsip_wrapper_p4e_wrapped_secp384r1_wait_0(void);
rsip_ret_t r_rsip_wrapper_p4e_wrapped_secp384r1_wait_1(void);
rsip_ret_t r_rsip_wrapper_p4e_wrapped_secp384r1_end(uint32_t OutData_EncSecret[]);

rsip_ret_t r_rsip_wrapper_p4e_plain_secp384r1(const uint32_t InData_PubKey[], const uint32_t InData_KeyIndex[]);
rsip_ret_t r_rsip_wrapper_p4e_plain_secp384r1_wait_0(void);
rsip_ret_t r_rsip_wrapper_p4e_plain_secp384r1_wait_1(void);
rsip_ret_t r_rsip_wrapper_p4e_plain_secp384r1_end(uint32_t OutData_EncSecret[]);

rsip_ret_t r_rsip_wrapper_p4e_wrapped_brainpoolp384r1(const uint32_t InData_PubKey[], const uint32_t InData_KeyIndex[]);
rsip_ret_t r_rsip_wrapper_p4e_wrapped_brainpoolp384r1_wait_0(void);
rsip_ret_t r_rsip_wrapper_p4e_wrapped_brainpoolp384r1_wait_1(void);
rsip_ret_t r_rsip_wrapper_p4e_wrapped_brainpoolp384r1_end(uint32_t OutData_EncSecret[]);

rsip_ret_t r_rsip_wrapper_p4e_plain_brainpoolp384r1(const uint32_t InData_PubKey[], const uint32_t InData_KeyIndex[]);
rsip_ret_t r_rsip_wrapper_p4e_plain_brainpoolp384r1_wait_0(void);
rsip_ret_t r_rsip_wrapper_p4e_plain_brainpoolp384r1_wait_1(void);
rsip_ret_t r_rsip_wrapper_p4e_plain_brainpoolp384r1_end(uint32_t OutData_EncSecret[]);
#else //(BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
rsip_ret_t r_rsip_wrapper_pe2_wrapped_secp256r1(const uint32_t InData_PubKey[],
                                                const uint32_t InData_KeyIndex[],
                                                uint32_t       OutData_EncSecret[]);

rsip_ret_t r_rsip_wrapper_pe2_plain_secp256r1(const uint32_t InData_PubKey[],
                                              const uint32_t InData_KeyIndex[],
                                              uint32_t       OutData_EncSecret[]);

rsip_ret_t r_rsip_wrapper_pe2_wrapped_brainpoolp256r1(const uint32_t InData_PubKey[],
                                                      const uint32_t InData_KeyIndex[],
                                                      uint32_t       OutData_EncSecret[]);

rsip_ret_t r_rsip_wrapper_pe2_plain_brainpoolp256r1(const uint32_t InData_PubKey[],
                                                    const uint32_t InData_KeyIndex[],
                                                    uint32_t       OutData_EncSecret[]);

rsip_ret_t r_rsip_wrapper_p4e_wrapped_secp384r1(const uint32_t InData_PubKey[],
                                                const uint32_t InData_KeyIndex[],
                                                uint32_t       OutData_EncSecret[]);

rsip_ret_t r_rsip_wrapper_p4e_plain_secp384r1(const uint32_t InData_PubKey[],
                                              const uint32_t InData_KeyIndex[],
                                              uint32_t       OutData_EncSecret[]);

rsip_ret_t r_rsip_wrapper_p4e_wrapped_brainpoolp384r1(const uint32_t InData_PubKey[],
                                                      const uint32_t InData_KeyIndex[],
                                                      uint32_t       OutData_EncSecret[]);

rsip_ret_t r_rsip_wrapper_p4e_plain_brainpoolp384r1(const uint32_t InData_PubKey[],
                                                    const uint32_t InData_KeyIndex[],
                                                    uint32_t       OutData_EncSecret[]);
#endif //(BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)

/* PKI */
rsip_ret_t r_rsip_wrapper_peei_secp256r1(const uint32_t InData_KeyIndex[],
                                         const uint32_t InData_MsgDgst[],
                                         const uint32_t InData_Signature[]);

rsip_ret_t r_rsip_wrapper_peei_brainpoolp256r1(const uint32_t InData_KeyIndex[],
                                               const uint32_t InData_MsgDgst[],
                                               const uint32_t InData_Signature[]);

rsip_ret_t r_rsip_wrapper_p51i_secp384r1(const uint32_t InData_KeyIndex[],
                                         const uint32_t InData_MsgDgst[],
                                         const uint32_t InData_Signature[]);

rsip_ret_t r_rsip_wrapper_p51i_brainpoolp384r1(const uint32_t InData_KeyIndex[],
                                               const uint32_t InData_MsgDgst[],
                                               const uint32_t InData_Signature[]);

rsip_ret_t r_rsip_wrapper_pe1_secp256r1(const uint32_t InData_HashType[],
                                        const uint32_t InData_Certificate[],
                                        const uint32_t InData_CertificateLength[],
                                        const uint32_t InData_CertificatePubKey[],
                                        const uint32_t InData_EncCertificateInfo[],
                                        uint32_t       OutData_KeyIndex[]);

rsip_ret_t r_rsip_wrapper_pe1_secp384r1(const uint32_t InData_HashType[],
                                        const uint32_t InData_Certificate[],
                                        const uint32_t InData_CertificateLength[],
                                        const uint32_t InData_CertificatePubKey[],
                                        const uint32_t InData_EncCertificateInfo[],
                                        uint32_t       OutData_KeyIndex[]);

rsip_ret_t r_rsip_wrapper_pe1_brainpoolp256r1(const uint32_t InData_HashType[],
                                              const uint32_t InData_Certificate[],
                                              const uint32_t InData_CertificateLength[],
                                              const uint32_t InData_CertificatePubKey[],
                                              const uint32_t InData_EncCertificateInfo[],
                                              uint32_t       OutData_KeyIndex[]);

rsip_ret_t r_rsip_wrapper_pe1_brainpoolp384r1(const uint32_t InData_HashType[],
                                              const uint32_t InData_Certificate[],
                                              const uint32_t InData_CertificateLength[],
                                              const uint32_t InData_CertificatePubKey[],
                                              const uint32_t InData_EncCertificateInfo[],
                                              uint32_t       OutData_KeyIndex[]);

/* KDF */
#if (BSP_FEATURE_RSIP_RSIP_E31A_SUPPORTED == 1)
rsip_ret_t r_rsip_wrapper_pe3_sha256_encmsg(const uint32_t InData_EncSecret[], uint32_t OutData_EncMsg[]);
rsip_ret_t r_rsip_wrapper_pe3_sha384_encmsg(const uint32_t InData_EncSecret[], uint32_t OutData_EncMsg[]);
rsip_ret_t r_rsip_wrapper_pe3_sha256_enckey(const uint32_t InData_EncSecret[], uint32_t OutData_KeyIndex[]);
rsip_ret_t r_rsip_wrapper_pe3_sha384_enckey(const uint32_t InData_EncSecret[], uint32_t OutData_KeyIndex[]);
#elif (BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
rsip_ret_t r_rsip_wrapper_pe3_sha256(const uint32_t InData_EncSecret[], uint32_t OutData_EncMsg[]);
rsip_ret_t r_rsip_wrapper_pe3_sha384(const uint32_t InData_EncSecret[], uint32_t OutData_EncMsg[]);
rsip_ret_t r_rsip_wrapper_pe4_sha256(const uint32_t InData_EncSecret[], uint32_t OutData_KeyIndex[]);
rsip_ret_t r_rsip_wrapper_pe4_sha384(const uint32_t InData_EncSecret[], uint32_t OutData_KeyIndex[]);
#endif
rsip_ret_t r_rsip_wrapper_pe6_sha256(const uint32_t InData_KDFInfo[],
                                     const uint32_t InData_KDFInfo_Count[],
                                     const uint32_t InData_OutDataLength[],
                                     uint32_t       OutData_KeyIndex[]);
rsip_ret_t r_rsip_wrapper_pe6_sha384(const uint32_t InData_KDFInfo[],
                                     const uint32_t InData_KDFInfo_Count[],
                                     const uint32_t InData_OutDataLength[],
                                     uint32_t       OutData_KeyIndex[]);
rsip_ret_t r_rsip_wrapper_pe7_sha256_aes128(const uint32_t InData_KDFInfo[],
                                            const uint32_t InData_KDFInfo_Count[],
                                            const uint32_t InData_OutDataLocation[],
                                            uint32_t       OutData_KeyIndex[]);
rsip_ret_t r_rsip_wrapper_pe7_sha256_aes256(const uint32_t InData_KDFInfo[],
                                            const uint32_t InData_KDFInfo_Count[],
                                            const uint32_t InData_OutDataLocation[],
                                            uint32_t       OutData_KeyIndex[]);
rsip_ret_t r_rsip_wrapper_pe7_sha256_hmac_sha256(const uint32_t InData_KDFInfo[],
                                                 const uint32_t InData_KDFInfo_Count[],
                                                 const uint32_t InData_OutDataLocation[],
                                                 uint32_t       OutData_HMACKeyIndex[]);
rsip_ret_t r_rsip_wrapper_pe7_sha256_hmac_sha384(const uint32_t InData_KDFInfo[],
                                                 const uint32_t InData_KDFInfo_Count[],
                                                 const uint32_t InData_OutDataLocation[],
                                                 uint32_t       OutData_HMACKeyIndex[]);
rsip_ret_t r_rsip_wrapper_pe7_sha256_iv_aes(const uint32_t InData_KDFInfo[],
                                            const uint32_t InData_KDFInfo_Count[],
                                            const uint32_t InData_OutDataLocation[],
                                            const uint32_t InData_SeqNum[],
                                            uint32_t       OutData_EncIV[]);
rsip_ret_t r_rsip_wrapper_pe7_sha384_aes128(const uint32_t InData_KDFInfo[],
                                            const uint32_t InData_KDFInfo_Count[],
                                            const uint32_t InData_OutDataLocation[],
                                            uint32_t       OutData_KeyIndex[]);
rsip_ret_t r_rsip_wrapper_pe7_sha384_aes256(const uint32_t InData_KDFInfo[],
                                            const uint32_t InData_KDFInfo_Count[],
                                            const uint32_t InData_OutDataLocation[],
                                            uint32_t       OutData_KeyIndex[]);
rsip_ret_t r_rsip_wrapper_pe7_sha384_hmac_sha256(const uint32_t InData_KDFInfo[],
                                                 const uint32_t InData_KDFInfo_Count[],
                                                 const uint32_t InData_OutDataLocation[],
                                                 uint32_t       OutData_HMACKeyIndex[]);
rsip_ret_t r_rsip_wrapper_pe7_sha384_hmac_sha384(const uint32_t InData_KDFInfo[],
                                                 const uint32_t InData_KDFInfo_Count[],
                                                 const uint32_t InData_OutDataLocation[],
                                                 uint32_t       OutData_HMACKeyIndex[]);
rsip_ret_t r_rsip_wrapper_pe7_sha384_iv_aes(const uint32_t InData_KDFInfo[],
                                            const uint32_t InData_KDFInfo_Count[],
                                            const uint32_t InData_OutDataLocation[],
                                            const uint32_t InData_SeqNum[],
                                            uint32_t       OutData_EncIV[]);
#if (BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
rsip_ret_t r_rsip_wrapper_p2d_ch0(const uint32_t InData_KeyIndex[], const uint32_t InData_DOTFSEED[]);
#endif //(BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)

/* DLMS/COSEM */
#if (BSP_FEATURE_RSIP_RSIP_E31A_SUPPORTED == 1)
rsip_ret_t r_rsip_wrapper_pda_aes128gcm(const uint32_t InData_KeyIndex[],
                                        const uint32_t InData_IV[],
                                        const uint32_t InData_DataA[],
                                        const uint32_t InData_DataALen[],
                                        const uint32_t InData_EncAPDU[],
                                        const uint32_t InData_EncAPDULen[],
                                        const uint32_t InData_DataT[],
                                        const uint32_t InData_DataTLen[],
                                        uint32_t       OutData_Data1[],
                                        uint32_t       OutData_KeyIndex[],
                                        uint32_t       OutData_Data2[],
                                        uint32_t       MAX_CNT);
rsip_ret_t r_rsip_wrapper_pdb_aes256gcm(const uint32_t InData_KeyIndex[],
                                        const uint32_t InData_IV[],
                                        const uint32_t InData_DataA[],
                                        const uint32_t InData_DataALen[],
                                        const uint32_t InData_EncAPDU[],
                                        const uint32_t InData_EncAPDULen[],
                                        const uint32_t InData_DataT[],
                                        const uint32_t InData_DataTLen[],
                                        uint32_t       OutData_Data1[],
                                        uint32_t       OutData_KeyIndex[],
                                        uint32_t       OutData_Data2[],
                                        uint32_t       MAX_CNT);
#endif /* (BSP_FEATURE_RSIP_RSIP_E31A_SUPPORTED == 1) */

#endif                                 /* R_RSIP_WRAPPER_H */
