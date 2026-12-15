/*
* Copyright (c) 2020 - 2025 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/


/**********************************************************************************************************************
 * File Name    : r_sce_if.h
 * Version      : 1.09
 * Description  : Interface definition for the r_sce module.
 *********************************************************************************************************************/

/**********************************************************************************************************************
 * Includes   <System Includes> , "Project Includes"
 *********************************************************************************************************************/

// added for RA6M4 start
// #include "platform.h"
#include "bsp_api.h"
#include "r_transfer_api.h"
#include "r_elc_api.h"
#include "r_sce_cfg.h"

// added for RA6M4 end

/**********************************************************************************************************************
 * Macro definitions
 *********************************************************************************************************************/

#ifndef R_SCE_IF_HEADER_FILE
 #define R_SCE_IF_HEADER_FILE

/* Version Number of API. */
 #define SCE_VERSION_MAJOR                                         (1U)
 #define SCE_VERSION_MINOR                                         (9U)

/* Various information. */
 #define HW_SCE_SRAM_WORD_SIZE                                     (4U)
 #define HW_SCE_SINST_WORD_SIZE                                    (0U)
 #define HW_SCE_SINST2_WORD_SIZE                                   (0U)
 #define HW_SCE_SHEAP_WORD_SIZE                                    (20U)
 #define HW_SCE_MAC_SIZE                                           (16U)

/* For AES operation. */
 #define HW_SCE_AES128_KEY_INDEX_WORD_SIZE     (9U)
 #define HW_SCE_AES192_KEY_INDEX_WORD_SIZE     (13U)
 #define HW_SCE_AES256_KEY_INDEX_WORD_SIZE     (13U)
 #define HW_SCE_AES128_KEY_WORD_SIZE           (4U)
 #define HW_SCE_AES192_KEY_WORD_SIZE           (8U)
 #define HW_SCE_AES256_KEY_WORD_SIZE           (8U)
 #define HW_SCE_AES128_KEY_BYTE_SIZE           (16U)
 #define HW_SCE_AES192_KEY_BYTE_SIZE           (32U)
 #define HW_SCE_AES256_KEY_BYTE_SIZE           (32U)
 #define HW_SCE_AES_BLOCK_BYTE_SIZE            (16U)
 #define HW_SCE_AES_BLOCK_BIT_SIZE             (128U)
 #define HW_SCE_AES_CBC_IV_BYTE_SIZE           (16U)
 #define HW_SCE_AES_CTR_ICOUNTER_BYTE_SIZE     (16U)
 #define HW_SCE_AES_GCM_AAD_BLOCK_BYTE_SIZE    (16U)
 #define HW_SCE_AES_CCM_B_FORMAT_BYTE_SIZE     (128U)
 #define HW_SCE_AES_CCM_COUNTER_BYTE_SIZE      (16U)
 #define HW_SCE_AES128XTS_KEY_BYTE_SIZE        (32U)
 #define HW_SCE_AES256XTS_KEY_BYTE_SIZE        (64U)
 #define HW_SCE_AES128XTS_KEY_BIT_SIZE         (256U)
 #define HW_SCE_AES256XTS_KEY_BIT_SIZE         (512U)
 #define HW_SCE_AES_XTS_IV_BYTE_SIZE           (16U)
 #define HW_SCE_AES128XTS_KEY_INDEX_WORD_SIZE  (13U)
 #define HW_SCE_AES256XTS_KEY_INDEX_WORD_SIZE  (21U)

/* For TDES operation. */
 #define HW_SCE_TDES_KEY_INDEX_WORD_SIZE       (16U)
 #define HW_SCE_TDES_BLOCK_BYTE_SIZE           (8U)
 #define HW_SCE_TDES_CBC_IV_BYTE_SIZE          (8U)
 #define HW_SCE_TDES_KEY_WORD_SIZE             (8U)
 #define HW_SCE_TDES_KEY_BYTE_SIZE             (32U)

/* For ARC4 operation. */
#define HW_SCE_ARC4_KEY_INDEX_WORD_SIZE       (72U)
#define HW_SCE_ARC4_KEY_WORD_SIZE             (64U)
#define HW_SCE_ARC4_KEY_BYTE_SIZE             (256U)
#define HW_SCE_ARC4_BLOCK_BYTE_SIZE           (16U)

/* For SHA operation. */
#define HW_SCE_SHA1_HASH_LENGTH_BYTE_SIZE      (20U)
#define HW_SCE_SHA256_HASH_LENGTH_BYTE_SIZE    (32U)
#define HW_SCE_SHA384_HASH_LENGTH_BYTE_SIZE    (48U)
#define HW_SCE_SHA512_HASH_LENGTH_BYTE_SIZE    (64U)
#define HW_SCE_SHA256_HASH_STATE_BUFFER_SIZE   (8U)
#define HW_SCE_SHA384_HASH_STATE_BUFFER_SIZE   (12U)
#define HW_SCE_SHA512_HASH_STATE_BUFFER_SIZE   (16U)

/* For MD5 operation. */
 #define HW_SCE_MD5_HASH_LENGTH_BYTE_SIZE       (16U)

/* For HMAC operation. */
 #define HW_SCE_HMAC_KEY_BYTE_SIZE              (32U)
 #define HW_SCE_HMAC_KEY_INDEX_BYTE_SIZE        (32U)
  #define HW_SCE_HMAC_KEY_INDEX_WORD_SIZE        (8U)
 
 /* For RSA operation. */
 #define HW_SCE_RSA_1024_KEY_N_LENGTH_BYTE_SIZE                  (128U)
 #define HW_SCE_RSA_1024_KEY_E_LENGTH_BYTE_SIZE                  (4U)
 #define HW_SCE_RSA_1024_KEY_D_LENGTH_BYTE_SIZE                  (128U)
 #define HW_SCE_RSA_2048_KEY_N_LENGTH_BYTE_SIZE                  (256U)
 #define HW_SCE_RSA_2048_KEY_E_LENGTH_BYTE_SIZE                  (4U)
 #define HW_SCE_RSA_2048_KEY_D_LENGTH_BYTE_SIZE                  (256U)
 #define HW_SCE_RSA_3072_KEY_N_LENGTH_BYTE_SIZE                  (96  * 4U)
 #define HW_SCE_RSA_3072_KEY_E_LENGTH_BYTE_SIZE                  (4U)
 #define HW_SCE_RSA_3072_KEY_D_LENGTH_BYTE_SIZE                  (96  * 4U)
 #define HW_SCE_RSA_4096_KEY_N_LENGTH_BYTE_SIZE                  (128 * 4U)
 #define HW_SCE_RSA_4096_KEY_E_LENGTH_BYTE_SIZE                  (4U)
 #define HW_SCE_RSA_4096_KEY_D_LENGTH_BYTE_SIZE                  (128 * 4U)
 #define HW_SCE_RSA_1024_PUBLIC_KEY_MANAGEMENT_INFO1_WORD_SIZE   (1U)
 #define HW_SCE_RSA_1024_PUBLIC_KEY_MANAGEMENT_INFO2_WORD_SIZE   (36U)
 #define HW_SCE_RSA_1024_PRIVATE_KEY_MANAGEMENT_INFO1_WORD_SIZE  (1U)
 #define HW_SCE_RSA_1024_PRIVATE_KEY_MANAGEMENT_INFO2_WORD_SIZE  (68U)
 #define HW_SCE_RSA_2048_PUBLIC_KEY_MANAGEMENT_INFO1_WORD_SIZE   (1U)
 #define HW_SCE_RSA_2048_PUBLIC_KEY_MANAGEMENT_INFO2_WORD_SIZE   (68U)
 #define HW_SCE_RSA_2048_PRIVATE_KEY_MANAGEMENT_INFO1_WORD_SIZE  (1U)
 #define HW_SCE_RSA_2048_PRIVATE_KEY_MANAGEMENT_INFO2_WORD_SIZE  (132U)
 #define HW_SCE_RSA_3072_PUBLIC_KEY_MANAGEMENT_INFO1_WORD_SIZE   (1U)
 #define HW_SCE_RSA_3072_PUBLIC_KEY_MANAGEMENT_INFO2_WORD_SIZE   (19U)
 #define HW_SCE_RSA_3072_PRIVATE_KEY_MANAGEMENT_INFO1_WORD_SIZE  (1U)
 #define HW_SCE_RSA_3072_PRIVATE_KEY_MANAGEMENT_INFO2_WORD_SIZE  (132U)
 #define HW_SCE_RSA_4096_PUBLIC_KEY_MANAGEMENT_INFO1_WORD_SIZE   (1U)
 #define HW_SCE_RSA_4096_PUBLIC_KEY_MANAGEMENT_INFO2_WORD_SIZE   (19U)
 #define HW_SCE_RSA_4096_PRIVATE_KEY_MANAGEMENT_INFO1_WORD_SIZE  (1U)
 #define HW_SCE_RSA_4096_PRIVATE_KEY_MANAGEMENT_INFO2_WORD_SIZE  (132U)
 #define HW_SCE_RSA_KEY_GENERATION_DUMMY_BYTE_SIZE               (12U)
 #define HW_SCE_RSA1024_NE_KEY_BYTE_SIZE                         (144U)
 #define HW_SCE_RSA1024_ND_KEY_BYTE_SIZE                         (256U)
 #define HW_SCE_RSA2048_NE_KEY_BYTE_SIZE                         (272U)
 #define HW_SCE_RSA2048_ND_KEY_BYTE_SIZE                         (512U)
 #define HW_SCE_RSA3072_NE_KEY_BYTE_SIZE                         (96  * 4 + 16U)
 #define HW_SCE_RSA3072_ND_KEY_BYTE_SIZE                         (192 * 4U)
 #define HW_SCE_RSA4096_NE_KEY_BYTE_SIZE                         (128 * 4 + 16U)
 #define HW_SCE_RSA4096_ND_KEY_BYTE_SIZE                         (256 * 4U)
 #define HW_SCE_RSA1024_NE_KEY_INDEX_WORD_SIZE                   (73U)
 #define HW_SCE_RSA1024_ND_KEY_INDEX_WORD_SIZE                   (101U)
 #define HW_SCE_RSA2048_NE_KEY_INDEX_WORD_SIZE                   (137U)
 #define HW_SCE_RSA2048_ND_KEY_INDEX_WORD_SIZE                   (197U)
 #define HW_SCE_RSA3072_NE_KEY_INDEX_WORD_SIZE                   (137U)
 #define HW_SCE_RSA3072_ND_KEY_INDEX_WORD_SIZE                   (197U)
 #define HW_SCE_RSA4096_NE_KEY_INDEX_WORD_SIZE                   (137U)
 #define HW_SCE_RSA4096_ND_KEY_INDEX_WORD_SIZE                   (197U)
 #define HW_SCE_RSA1024_RANDOM_PUBLIC_KEY_INDEX_WORD_SIZE        (76U)
 #define HW_SCE_RSA1024_RANDOM_PRIVATE_KEY_INDEX_WORD_SIZE       (104U)
 #define HW_SCE_RSA2048_RANDOM_PUBLIC_KEY_INDEX_WORD_SIZE        (140U)
 #define HW_SCE_RSA2048_RANDOM_PRIVATE_KEY_INDEX_WORD_SIZE       (200U)
 #define HW_SCE_RSA_RSAES_PKCS_MIN_KEY_N_BYTE_SIZE               (11U)
 #define HW_SCE_RSA_1024_DATA_BYTE_SIZE                          (128U)
 #define HW_SCE_RSA_2048_DATA_BYTE_SIZE                          (256U)
 #define HW_SCE_RSA_3072_DATA_BYTE_SIZE                          (96  * 4U)
 #define HW_SCE_RSA_4096_DATA_BYTE_SIZE                          (128 * 4U)
 
 /* RSA HASH type. */
 #define HW_SCE_RSA_HASH_MD5                                     (0x01)  /* MD5     */
 #define HW_SCE_RSA_HASH_SHA1                                    (0x02)  /* SHA-1   */
 #define HW_SCE_RSA_HASH_SHA256                                  (0x03)  /* SHA-256 */
 
/* For ECC operation. */
 #define HW_SCE_ECC_PUBLIC_KEY_MANAGEMENT_INFO1_WORD_SIZE     (1U)
 #define HW_SCE_ECC_PUBLIC_KEY_MANAGEMENT_INFO2_WORD_SIZE     (4U)
 #define HW_SCE_ECC_KEY_LENGTH_BYTE_SIZE                     (112U)
 #define HW_SCE_ECC_PUBLIC_KEY_MANAGEMENT_INFO_WORD_SIZE     (4U)
 #define HW_SCE_ECC_PRIVATE_KEY_MANAGEMENT_INFO_WORD_SIZE    (20U)
 #define HW_SCE_ECC_PUBLIC_KEY_BYTE_SIZE                     (64U)
 #define HW_SCE_ECC_P384_PUBLIC_KEY_BYTE_SIZE                (96U)
 #define HW_SCE_ECC_PRIVATE_KEY_BYTE_SIZE                    (32U)
 #define HW_SCE_ECC_P384_PRIVATE_KEY_BYTE_SIZE               (48U)
 #define HW_SCE_ECDSA_DATA_BYTE_SIZE                         (64U)
 #define HW_SCE_ECDSA_P384_DATA_BYTE_SIZE                    (96U)
 #define HW_SCE_ECC_P521_PUBLIC_KEY_BYTE_SIZE                (160U)
 #define HW_SCE_ECC_ED25519_PUBLIC_KEY_BYTE_SIZE             (32U)
 #define HW_SCE_ECDSA_P521_DATA_BYTE_SIZE                    (160U)
 #define HW_SCE_SHARED_SECRET_KEY_INDEX_WORD_SIZE            (16U)
 #define HW_SCE_ALGORITHM_ID_ENCODED_DATA_BYTE_SIZE          (7U)
 #define HW_SCE_PRIVATE_KEY_WRAPPING_WORD_SIZE               (5U)

/* For KeyWrap. */
 #define HW_SCE_KEYWRAP_AES128                                       (0U)
 #define HW_SCE_KEYWRAP_AES256                                       (2U)

/* For TLS. */
#define HW_SCE_TLS_RSA_NE_KEY_BYTE_SIZE                     (272U)
#define HW_SCE_TLS_RSA_NE_KEY_INDEX_WORD_SIZE               (140U)
#define HW_SCE_TLS_ROOT_PUBLIC_KEY_WORD_SIZE                (140U)
#define HW_SCE_TLS_P256_ECC_KEY_WORD_SIZE                   (16U)
#define HW_SCE_TLS_EPHEMERAL_ECDH_PUBLIC_KEY_WORD_SIZE      (16U)
#define HW_SCE_TLS_MASTER_SECRET_WORD_SIZE                  (20U)
#define HW_SCE_TLS_GENERATE_MAC_KEY_WORD_SIZE               (16U)
#define HW_SCE_TLS_GENERATE_AES128_CRYPTO_KEY_WORD_SIZE     (12U)
#define HW_SCE_TLS_GENERATE_AES256_CRYPTO_KEY_WORD_SIZE     (16U)
#define HW_SCE_TLS_GENERATE_VERIFY_DATA_BYTE_SIZE           (12U)
#define HW_SCE_TLS_RSA_WITH_AES_128_CBC_SHA                 (0U)
#define HW_SCE_TLS_RSA_WITH_AES_256_CBC_SHA                 (1U)
#define HW_SCE_TLS_RSA_WITH_AES_128_CBC_SHA256              (2U)
#define HW_SCE_TLS_RSA_WITH_AES_256_CBC_SHA256              (3U)
#define HW_SCE_TLS_ECDHE_ECDSA_WITH_AES_128_CBC_SHA256      (4U)
#define HW_SCE_TLS_ECDHE_RSA_WITH_AES_128_CBC_SHA256        (5U)
#define HW_SCE_TLS_ECDHE_ECDSA_WITH_AES_128_GCM_SHA256      (6U)
#define HW_SCE_TLS_ECDHE_RSA_WITH_AES_128_GCM_SHA256        (7U)
#define HW_SCE_TLS_GENERATE_CLIENT_VERIFY                   (0U)
#define HW_SCE_TLS_GENERATE_SERVER_VERIFY                   (1U)
#define HW_SCE_TLS_PUBLIC_KEY_TYPE_RSA2048                  (0U)
#define HW_SCE_TLS_PUBLIC_KEY_TYPE_ECDSA_P256               (2U)

/* TLS-HMAC. */
#define HW_SCE_TLS_HMAC_KEY_INDEX_BYTE_SIZE                 (64U)
#define HW_SCE_TLS_HMAC_KEY_INDEX_WORD_SIZE                 (16U)

/* TLS-AES. */
#define HW_SCE_TLS_AES128_KEY_INDEX_WORD_SIZE               (12U)
#define HW_SCE_TLS_AES256_KEY_INDEX_WORD_SIZE               (16U)

/* Key update. */
 #define HW_SCE_UPDATE_KEY_RING_INDEX_WORD_SIZE                      (16U)


/* Firmware update. */
#define HW_SCE_FIRMWARE_MAC_BYTE_SIZE           (16U)
#if defined BSP_MCU_RX231 || defined BSP_MCU_RX23W
#define HW_SCE_SECURE_BOOT_AREA_TOP             (0xFFFF8000)
#else
#define HW_SCE_SECURE_BOOT_AREA_TOP             (0xFFFF0000)
#endif  /* defined BSP_MCU_RX231 || defined BSP_MCU_RX23W */

#define SCE_OEM_KEY_SIZE_DUMMY_INST_DATA_WORD                    (0)
#define SCE_OEM_KEY_SIZE_AES128_INST_DATA_WORD                   (8)
#define SCE_OEM_KEY_SIZE_AES192_INST_DATA_WORD                   (12)
#define SCE_OEM_KEY_SIZE_AES256_INST_DATA_WORD                   (12)
#define SCE_OEM_KEY_SIZE_AES128_XTS_INST_DATA_WORD               (12)
#define SCE_OEM_KEY_SIZE_AES256_XTS_INST_DATA_WORD               (20)

#define SCE_OEM_KEY_SIZE_RSA1024_PUBLIC_KEY_INST_DATA_WORD       (40)
#define SCE_OEM_KEY_SIZE_RSA1024_PRIVATE_KEY_INST_DATA_WORD      (68)
#define SCE_OEM_KEY_SIZE_RSA2048_PUBLIC_KEY_INST_DATA_WORD       (72)
#define SCE_OEM_KEY_SIZE_RSA2048_PRIVATE_KEY_INST_DATA_WORD      (132)
#define SCE_OEM_KEY_SIZE_RSA3072_PUBLIC_KEY_INST_DATA_WORD       (104)
#define SCE_OEM_KEY_SIZE_RSA3072_PRIVATE_KEY_INST_DATA_WORD      (196)
#define SCE_OEM_KEY_SIZE_RSA4096_PUBLIC_KEY_INST_DATA_WORD       (136)
#define SCE_OEM_KEY_SIZE_RSA4096_PRIVATE_KEY_INST_DATA_WORD      (260)

#define SCE_OEM_KEY_SIZE_ECCP192_PUBLIC_KEY_INST_DATA_WORD       (20)
#define SCE_OEM_KEY_SIZE_ECCP192_PRIVATE_KEY_INST_DATA_WORD      (12)
#define SCE_OEM_KEY_SIZE_ECCP224_PUBLIC_KEY_INST_DATA_WORD       (20)
#define SCE_OEM_KEY_SIZE_ECCP224_PRIVATE_KEY_INST_DATA_WORD      (12)
#define SCE_OEM_KEY_SIZE_ECCP256_PUBLIC_KEY_INST_DATA_WORD       (20)
#define SCE_OEM_KEY_SIZE_ECCP256_PRIVATE_KEY_INST_DATA_WORD      (12)
#define SCE_OEM_KEY_SIZE_ECCP384_PUBLIC_KEY_INST_DATA_WORD       (28)
#define SCE_OEM_KEY_SIZE_ECCP384_PRIVATE_KEY_INST_DATA_WORD      (16)
#define SCE_OEM_KEY_SIZE_HMAC_SHA224_INST_DATA_WORD              (12)
#define SCE_OEM_KEY_SIZE_HMAC_SHA256_INST_DATA_WORD              (12)
#define SCE_OEM_KEY_SIZE_ECCP256R1_PUBLIC_KEY_INST_DATA_WORD     (20)
#define SCE_OEM_KEY_SIZE_ECCP256R1_PRIVATE_KEY_INST_DATA_WORD    (12)
#define SCE_OEM_KEY_SIZE_ECCP384R1_PUBLIC_KEY_INST_DATA_WORD     (28)
#define SCE_OEM_KEY_SIZE_ECCP384R1_PRIVATE_KEY_INST_DATA_WORD    (16)
#define SCE_OEM_KEY_SIZE_ECCP512R1_PUBLIC_KEY_INST_DATA_WORD     (36)
#define SCE_OEM_KEY_SIZE_ECCP512R1_PRIVATE_KEY_INST_DATA_WORD    (20)
#define SCE_OEM_KEY_SIZE_ECCSECP256K1_PUBLIC_KEY_INST_DATA_WORD  (20)
#define SCE_OEM_KEY_SIZE_ECCSECP256K1_PRIVATE_KEY_INST_DATA_WORD (12)
#define SCE_OEM_KEY_SIZE_ECCP521_PUBLIC_KEY_INST_DATA_WORD       (44)
#define SCE_OEM_KEY_SIZE_ECCP521_PRIVATE_KEY_INST_DATA_WORD      (24)
#define SCE_OEM_KEY_SIZE_ECCED25519_PRIVATE_KEY_INST_DATA_WORD   (12)
#define SCE_OEM_KEY_SIZE_HMAC_SHA384_INST_DATA_WORD              (16)
#define SCE_OEM_KEY_SIZE_HMAC_SHA512_INST_DATA_WORD              (20)
#define SCE_OEM_KEY_SIZE_HMAC_SHA512_224_INST_DATA_WORD          (20)
#define SCE_OEM_KEY_SIZE_HMAC_SHA512_256_INST_DATA_WORD          (20)

/* DomainParams */
#define RSIP_PRV_WORD_SIZE_DOMAINPARAM_NIST_P256            (72U)
#define RSIP_PRV_WORD_SIZE_DOMAINPARAM_NIST_P384            (104U)
#define RSIP_PRV_WORD_SIZE_DOMAINPARAM_NIST_ED25519         (76U)
#define RSIP_PRV_WORD_SIZE_DOMAINPARAM_BRAINPOOL_256R1      (72U)
#define RSIP_PRV_WORD_SIZE_DOMAINPARAM_BRAINPOOL_384R1      (104U)
#define RSIP_PRV_WORD_SIZE_DOMAINPARAM_KOBLITZ_SECP256K1    (72U)

#define NUM_SCE_EVENT                                        (9U)

/**********************************************************************************************************************
 * Global Typedef definitions
 *********************************************************************************************************************/

/* request type for Callback of firmware update */
typedef enum
{
    SCE_FW_CB_REQ_PRG_WT = 0U,
    SCE_FW_CB_REQ_PRG_RD,
    SCE_FW_CB_REQ_BUFF_CNT,
    SCE_FW_CB_REQ_PRG_WT_LAST_BLK,
    SCE_FW_CB_REQ_GET_UPDATE_PRG_CHKSUM,
    SCE_FW_CB_REQ_STORE_MAC,
} SCE_FW_CB_REQ_TYPE;

/* key index type */
typedef enum
{
    SCE_KEY_INDEX_TYPE_INVALID = 0U,
    SCE_KEY_INDEX_TYPE_AES128,
    SCE_KEY_INDEX_TYPE_AES192,
    SCE_KEY_INDEX_TYPE_AES256,
    SCE_KEY_INDEX_TYPE_TDES,
    SCE_KEY_INDEX_TYPE_HMAC_SHA1,
    SCE_KEY_INDEX_TYPE_HMAC_SHA256,
    SCE_KEY_INDEX_TYPE_RSA1024_PUBLIC,
    SCE_KEY_INDEX_TYPE_RSA1024_PRIVATE,
    SCE_KEY_INDEX_TYPE_RSA2048_PUBLIC,
    SCE_KEY_INDEX_TYPE_RSA2048_PRIVATE,
    SCE_KEY_INDEX_TYPE_RSA3072_PUBLIC,
    SCE_KEY_INDEX_TYPE_RSA3072_PRIVATE,
    SCE_KEY_INDEX_TYPE_RSA4096_PUBLIC,
    SCE_KEY_INDEX_TYPE_RSA4096_PRIVATE,
    SCE_KEY_INDEX_TYPE_AES128_FOR_TLS,
    SCE_KEY_INDEX_TYPE_AES192_FOR_TLS,
    SCE_KEY_INDEX_TYPE_AES256_FOR_TLS,
    SCE_KEY_INDEX_TYPE_HMAC_SHA1_FOR_TLS,
    SCE_KEY_INDEX_TYPE_HMAC_SHA256_FOR_TLS,
    SCE_KEY_INDEX_TYPE_UPDATE_KEY_RING,
    SCE_KEY_INDEX_TYPE_TLS_CA_CERTIFICATION_PUBLIC_KEY,
    SCE_KEY_INDEX_TYPE_TLS_P256_ECC_KEY,
    SCE_KEY_INDEX_TYPE_ECC_P192_PUBLIC,
    SCE_KEY_INDEX_TYPE_ECC_P224_PUBLIC,
    SCE_KEY_INDEX_TYPE_ECC_P256_PUBLIC,
    SCE_KEY_INDEX_TYPE_ECC_P384_PUBLIC,
    SCE_KEY_INDEX_TYPE_ECC_P192_PRIVATE,
    SCE_KEY_INDEX_TYPE_ECC_P224_PRIVATE,
    SCE_KEY_INDEX_TYPE_ECC_P256_PRIVATE,
    SCE_KEY_INDEX_TYPE_ECC_P384_PRIVATE,
    SCE_KEY_INDEX_TYPE_ECC_P256R1_PUBLIC,
    SCE_KEY_INDEX_TYPE_ECC_P384R1_PUBLIC,
    SCE_KEY_INDEX_TYPE_ECC_P256R1_PRIVATE,
    SCE_KEY_INDEX_TYPE_ECC_P384R1_PRIVATE,
    SCE_KEY_INDEX_TYPE_ECC_SECP256K1_PUBLIC,
    SCE_KEY_INDEX_TYPE_ECC_SECP256K1_PRIVATE,
    SCE_KEY_INDEX_TYPE_ECDH_SHARED_SECRET,
    SCE_KEY_INDEX_TYPE_AES128_XTS,
    SCE_KEY_INDEX_TYPE_AES256_XTS,
    SCE_KEY_INDEX_TYPE_AES128_GCM_FOR_DLMS_COSEM,
    SCE_KEY_INDEX_TYPE_AES128_KEY_WRAP_FOR_DLMS_COSEM,
    SCE_KEY_INDEX_TYPE_AES192_GCM_FOR_DLMS_COSEM,
    SCE_KEY_INDEX_TYPE_AES192_KEY_WRAP_FOR_DLMS_COSEM,
    SCE_KEY_INDEX_TYPE_HMAC_SHA224,
    SCE_KEY_INDEX_TYPE_HMAC_SHA384,
    SCE_KEY_INDEX_TYPE_HMAC_SHA512,
    SCE_KEY_INDEX_TYPE_HMAC_SHA512_224,
    SCE_KEY_INDEX_TYPE_HMAC_SHA512_226,
    SCE_KEY_INDEX_TYPE_ECC_ED25519_PRIVATE,
} SCE_KEY_INDEX_TYPE;

// added for RA6M4 start


typedef enum e_sce_hash_type
{
    SCE_OEM_CMD_HASH_TYPE_SHA1 = 0,
    SCE_OEM_CMD_HASH_TYPE_SHA224 = 1,
    SCE_OEM_CMD_HASH_TYPE_SHA256 = 2,
    SCE_OEM_CMD_HASH_TYPE_SHA512_224 = 3,
    SCE_OEM_CMD_HASH_TYPE_SHA512_256 = 4,
    SCE_OEM_CMD_HASH_TYPE_SHA384 = 5,
    SCE_OEM_CMD_HASH_TYPE_SHA512 = 6
} sce_hash_type_t;

typedef enum e_sce_hash_cmd
{
    SCE_OEM_CMD_HASH_ONESHOT           = 0,
    SCE_OEM_CMD_HASH_INIT_TO_SUSPEND   = 1,
    SCE_OEM_CMD_HASH_RESUME_TO_SUSPEND = 2,
    SCE_OEM_CMD_HASH_RESUME_TO_FINAL   = 3,

    SCE_OEM_CMD_HASH_INIT              = 4,
    SCE_OEM_CMD_HASH_UPDATE            = 5,
    SCE_OEM_CMD_HASH_SUSPEND           = 6,
    SCE_OEM_CMD_HASH_RESUME            = 7,
    SCE_OEM_CMD_HASH_FINAL             = 8
} sce_hash_cmd_t;

typedef struct sce_hash_user_ctx
{
    uint32_t hash_data_state[HW_SCE_SHA256_HASH_STATE_BUFFER_SIZE];
    sce_hash_cmd_t operation_cmd;
}sce_hash_user_ctx_t;

/* LIFE CYCLE */
typedef enum
{
    SCE_CM1        = 0x00000041,
    SCE_CM2        = 0x0000007F,
    SCE_OEM        = 0x00000032,
    SCE_LCK_BOOT   = 0x00000005,
    SCE_RMA_REQ    = 0x00000028,
    SCE_RMA_ACK    = 0x00000017,
    SCE_RMA_RET    = 0x00000023,
} lifecycle_t;

 /* OEM Command */
 typedef enum e_sce_oem_cmd
 {
     SCE_OEM_CMD_AES128 = 5,
     SCE_OEM_CMD_AES192,
     SCE_OEM_CMD_AES256,
     SCE_OEM_CMD_AES128_XTS,
     SCE_OEM_CMD_AES256_XTS,
     SCE_OEM_CMD_RSA1024_PUBLIC,
     SCE_OEM_CMD_RSA1024_PRIVATE,
     SCE_OEM_CMD_RSA2048_PUBLIC,
     SCE_OEM_CMD_RSA2048_PRIVATE,
     SCE_OEM_CMD_RSA3072_PUBLIC,
     SCE_OEM_CMD_RSA3072_PRIVATE,
     SCE_OEM_CMD_RSA4096_PUBLIC,
     SCE_OEM_CMD_RSA4096_PRIVATE,
     SCE_OEM_CMD_ECC_P192_PUBLIC,
     SCE_OEM_CMD_ECC_P192_PRIVATE,
     SCE_OEM_CMD_ECC_P224_PUBLIC,
     SCE_OEM_CMD_ECC_P224_PRIVATE,
     SCE_OEM_CMD_ECC_P256_PUBLIC,
     SCE_OEM_CMD_ECC_P256_PRIVATE,
     SCE_OEM_CMD_ECC_P384_PUBLIC,
     SCE_OEM_CMD_ECC_P384_PRIVATE,
     SCE_OEM_CMD_HMAC_SHA224,
     SCE_OEM_CMD_HMAC_SHA256,
     SCE_OEM_CMD_ECC_P256R1_PUBLIC,
     SCE_OEM_CMD_ECC_P256R1_PRIVATE,
     SCE_OEM_CMD_ECC_P384R1_PUBLIC,
     SCE_OEM_CMD_ECC_P384R1_PRIVATE,
     SCE_OEM_CMD_ECC_P512R1_PUBLIC,
     SCE_OEM_CMD_ECC_P512R1_PRIVATE,
     SCE_OEM_CMD_ECC_SECP256K1_PUBLIC,
     SCE_OEM_CMD_ECC_SECP256K1_PRIVATE,
     SCE_OEM_CMD_ECC_P521_PUBLIC,
     SCE_OEM_CMD_ECC_P521_PRIVATE,
     SCE_OEM_CMD_ED25519_PUBLIC,
     SCE_OEM_CMD_ED25519_PRIVATE,
     SCE_OEM_CMD_HMAC_SHA384,
     SCE_OEM_CMD_HMAC_SHA512,
     SCE_OEM_CMD_HMAC_SHA512_224,
     SCE_OEM_CMD_HMAC_SHA512_256,
     SCE_OEM_CMD_RSA2048_PUBLIC_FOR_TLS = 254,
     SCE_OEM_CMD_NUM
 } sce_oem_cmd_t;

 typedef enum e_sce_oem_key_type
{
    SCE_OEM_KEY_TYPE_ENCRYPTED = 0,
    SCE_OEM_KEY_TYPE_PLAIN     = 1
} sce_oem_key_type_t;

// added for RA6M4 end

/* Byte data structure */
typedef struct sce_byte_data
{
    uint8_t * pdata;
    uint32_t  data_length;
    uint32_t  data_type;
} sce_byte_data_t;

/* RSA byte data structure */
typedef sce_byte_data_t sce_rsa_byte_data_t;

/* ECDSA byte data structure */
typedef sce_byte_data_t sce_ecdsa_byte_data_t;

/* AES key index data structure */
typedef struct sce_aes_key_index
{
    uint32_t type;

    /* AES128, AES192, AES256, AES128 for TLS, AES256 for TLS, AES128 for XTS, AES256 for XTS  are supported */
    uint32_t value[HW_SCE_AES256XTS_KEY_INDEX_WORD_SIZE];
} sce_aes_key_index_t;

/* TDES key index data structure */
typedef struct sce_tdes_key_index
{
    uint32_t type;
    uint32_t value[HW_SCE_TDES_KEY_INDEX_WORD_SIZE]; /* DES/TDES are supported */
} sce_tdes_key_index_t;

/* HMAC-SHA key index data structure */
typedef struct sce_hmac_sha_key_index
{
    uint32_t type;

    /* HMAC-SHA1, HMAC-SHA256, HMAC-SHA for TLS, HMAC-SHA256 for TLS are supported */
    uint32_t value[HW_SCE_TLS_HMAC_KEY_INDEX_WORD_SIZE];
} sce_hmac_sha_key_index_t;

/* RSA 1024bit public key index data structure */
typedef struct sce_rsa1024_public_key_index
{
    uint32_t type;
    struct
    {
        uint32_t key_management_info1[HW_SCE_RSA_1024_PUBLIC_KEY_MANAGEMENT_INFO1_WORD_SIZE];
        uint8_t  key_n[HW_SCE_RSA_1024_KEY_N_LENGTH_BYTE_SIZE];    /* plaintext */
        uint8_t  key_e[HW_SCE_RSA_1024_KEY_E_LENGTH_BYTE_SIZE];    /* plaintext */
        uint8_t  dummy[HW_SCE_RSA_KEY_GENERATION_DUMMY_BYTE_SIZE]; /* dummy data */
        uint32_t key_management_info2[HW_SCE_RSA_1024_PUBLIC_KEY_MANAGEMENT_INFO2_WORD_SIZE];
    } value;
} sce_rsa1024_public_key_index_t;

/* RSA 1024bit private key index data structure */
typedef struct sce_rsa1024_private_key_index
{
    uint32_t type;
    struct
    {
        uint32_t key_management_info1[HW_SCE_RSA_1024_PRIVATE_KEY_MANAGEMENT_INFO1_WORD_SIZE];
        uint8_t  key_n[HW_SCE_RSA_1024_KEY_N_LENGTH_BYTE_SIZE]; /* plaintext */
        uint32_t key_management_info2[HW_SCE_RSA_1024_PRIVATE_KEY_MANAGEMENT_INFO2_WORD_SIZE];
    } value;
} sce_rsa1024_private_key_index_t;

/* RSA 2048bit public key index data structure */
typedef struct sce_rsa2048_public_key_index
{
    uint32_t type;
    struct
    {
        uint32_t key_management_info1[HW_SCE_RSA_2048_PUBLIC_KEY_MANAGEMENT_INFO1_WORD_SIZE];
        uint8_t  key_n[HW_SCE_RSA_2048_KEY_N_LENGTH_BYTE_SIZE];    /* plaintext */
        uint8_t  key_e[HW_SCE_RSA_2048_KEY_E_LENGTH_BYTE_SIZE];    /* plaintext */
        uint8_t  dummy[HW_SCE_RSA_KEY_GENERATION_DUMMY_BYTE_SIZE]; /* dummy data */
        uint32_t key_management_info2[HW_SCE_RSA_2048_PUBLIC_KEY_MANAGEMENT_INFO2_WORD_SIZE];
    } value;
} sce_rsa2048_public_key_index_t;

/* RSA 2048bit private key index data structure */
typedef struct sce_rsa2048_private_key_index
{
    uint32_t type;
    struct
    {
        uint32_t key_management_info1[HW_SCE_RSA_2048_PRIVATE_KEY_MANAGEMENT_INFO1_WORD_SIZE];
        uint8_t  key_n[HW_SCE_RSA_2048_KEY_N_LENGTH_BYTE_SIZE]; /* plaintext */
        uint32_t key_management_info2[HW_SCE_RSA_2048_PRIVATE_KEY_MANAGEMENT_INFO2_WORD_SIZE];
    } value;
} sce_rsa2048_private_key_index_t;

/* RSA 3072bit public key index data structure */
typedef struct sce_rsa3072_public_key_index
{
    uint32_t type;
    struct
    {
        uint32_t key_management_info1[HW_SCE_RSA_3072_PUBLIC_KEY_MANAGEMENT_INFO1_WORD_SIZE];
        uint8_t  key_n[HW_SCE_RSA_3072_KEY_N_LENGTH_BYTE_SIZE];    /* plaintext */
        uint8_t  key_e[HW_SCE_RSA_3072_KEY_E_LENGTH_BYTE_SIZE];    /* plaintext */
        uint8_t  dummy[HW_SCE_RSA_KEY_GENERATION_DUMMY_BYTE_SIZE]; /* dummy data */
        uint32_t key_management_info2[HW_SCE_RSA_3072_PUBLIC_KEY_MANAGEMENT_INFO2_WORD_SIZE];
    } value;
} sce_rsa3072_public_key_index_t;

/* RSA 3072bit private key index data structure */
typedef struct sce_rsa3072_private_key_index
{
    uint32_t type;
    struct
    {
        uint32_t key_management_info1[HW_SCE_RSA_3072_PRIVATE_KEY_MANAGEMENT_INFO1_WORD_SIZE];
        uint8_t  key_n[HW_SCE_RSA_3072_KEY_N_LENGTH_BYTE_SIZE]; /* plaintext */
        uint32_t key_management_info2[HW_SCE_RSA_3072_PRIVATE_KEY_MANAGEMENT_INFO2_WORD_SIZE];
    } value;
} sce_rsa3072_private_key_index_t;

/* RSA 4096bit public key index data structure */
typedef struct sce_rsa4096_public_key_index
{
    uint32_t type;
    struct
    {
        uint32_t key_management_info1[HW_SCE_RSA_4096_PUBLIC_KEY_MANAGEMENT_INFO1_WORD_SIZE];
        uint8_t  key_n[HW_SCE_RSA_4096_KEY_N_LENGTH_BYTE_SIZE];    /* plaintext */
        uint8_t  key_e[HW_SCE_RSA_4096_KEY_E_LENGTH_BYTE_SIZE];    /* plaintext */
        uint8_t  dummy[HW_SCE_RSA_KEY_GENERATION_DUMMY_BYTE_SIZE]; /* dummy data */
        uint32_t key_management_info2[HW_SCE_RSA_4096_PUBLIC_KEY_MANAGEMENT_INFO2_WORD_SIZE];
    } value;
} sce_rsa4096_public_key_index_t;

/* RSA 4096bit private key index data structure */
typedef struct sce_rsa4096_private_key_index
{
    uint32_t type;
    struct
    {
        uint32_t key_management_info1[HW_SCE_RSA_4096_PRIVATE_KEY_MANAGEMENT_INFO1_WORD_SIZE];
        uint8_t  key_n[HW_SCE_RSA_4096_KEY_N_LENGTH_BYTE_SIZE]; /* plaintext */
        uint32_t key_management_info2[HW_SCE_RSA_4096_PRIVATE_KEY_MANAGEMENT_INFO2_WORD_SIZE];
    } value;
} sce_rsa4096_private_key_index_t;

/* RSA 1024bit key index pair structure */
typedef struct sce_rsa1024_key_pair_index
{
    sce_rsa1024_private_key_index_t priv_key;
    sce_rsa1024_public_key_index_t  pub_key;
} sce_rsa1024_key_pair_index_t;

/* RSA 2048bit key index pair structure */
typedef struct sce_rsa2048_key_pair_index
{
    sce_rsa2048_private_key_index_t priv_key;
    sce_rsa2048_public_key_index_t  pub_key;
} sce_rsa2048_key_pair_index_t;

/* RSA 3072bit key index pair structure */
typedef struct sce_rsa3072_key_pair_index
{
    sce_rsa3072_private_key_index_t priv_key;
    sce_rsa3072_public_key_index_t  pub_key;
} sce_rsa3072_key_pair_index_t;

/* RSA 4096bit key index pair structure */
typedef struct sce_rsa4096_key_pair_index
{
    sce_rsa4096_private_key_index_t priv_key;
    sce_rsa4096_public_key_index_t  pub_key;
} sce_rsa4096_key_pair_index_t;

/* ECC P-192/224/256 public key index data structure */
typedef struct sce_ecc_public_key_index
{
    uint32_t type;
    struct
    {
        uint32_t key_management_info1[HW_SCE_ECC_PUBLIC_KEY_MANAGEMENT_INFO1_WORD_SIZE];
        uint8_t  key_q[HW_SCE_ECC_PUBLIC_KEY_BYTE_SIZE];
        uint32_t key_management_info2[HW_SCE_ECC_PUBLIC_KEY_MANAGEMENT_INFO2_WORD_SIZE];
    } value;
    struct
    {
        uint8_t key[HW_SCE_ECC_PUBLIC_KEY_BYTE_SIZE];
    } plain_value;
} sce_ecc_public_key_index_t;

/* ECC P-384 public key index data structure */
typedef struct sce_ecc384_public_key_index
{
    uint32_t type;
    struct
    {
        uint32_t key_management_info1[HW_SCE_ECC_PUBLIC_KEY_MANAGEMENT_INFO1_WORD_SIZE];
        uint8_t  key_q[HW_SCE_ECC_P384_PUBLIC_KEY_BYTE_SIZE];
        uint32_t key_management_info2[HW_SCE_ECC_PUBLIC_KEY_MANAGEMENT_INFO2_WORD_SIZE];
    } value;
    struct
    {
        uint8_t key[HW_SCE_ECC_P384_PUBLIC_KEY_BYTE_SIZE];
    } plain_value;
} sce_ecc384_public_key_index_t;

/* ECC P-521 public key index data structure */
typedef struct sce_ecc521_public_key_index
{
    uint32_t type;
    struct
    {
        uint32_t key_management_info1[HW_SCE_ECC_PUBLIC_KEY_MANAGEMENT_INFO1_WORD_SIZE];
        uint8_t  key_q[HW_SCE_ECC_P521_PUBLIC_KEY_BYTE_SIZE];
        uint32_t key_management_info2[HW_SCE_ECC_PUBLIC_KEY_MANAGEMENT_INFO2_WORD_SIZE];
    } value;
    struct
    {
        uint8_t key[HW_SCE_ECC_P521_PUBLIC_KEY_BYTE_SIZE];
    } plain_value;
} sce_ecc521_public_key_index_t;

/* ECC ED-25519 public key index data structure */
typedef struct sce_ecc25519_public_key_index
{
    uint32_t type;
    struct
    {
        uint32_t key_management_info1[HW_SCE_ECC_PUBLIC_KEY_MANAGEMENT_INFO1_WORD_SIZE];
        uint8_t  key_q[HW_SCE_ECC_ED25519_PUBLIC_KEY_BYTE_SIZE];
        uint32_t key_management_info2[HW_SCE_ECC_PUBLIC_KEY_MANAGEMENT_INFO2_WORD_SIZE];
    } value;
    struct
    {
        uint8_t key[HW_SCE_ECC_ED25519_PUBLIC_KEY_BYTE_SIZE];
    } plain_value;
} sce_ecc25519_public_key_index_t;

/* ECC P-192/224/256 private key index data structure */
typedef struct sce_ecc_private_key_index
{
    uint32_t type;
    uint32_t value[HW_SCE_ECC_PRIVATE_KEY_MANAGEMENT_INFO_WORD_SIZE];
} sce_ecc_private_key_index_t;

/* ECC P-192/224/256 key index pair structure */
typedef struct sce_ecc_key_pair_index
{
    sce_ecc_private_key_index_t priv_key;
    sce_ecc_public_key_index_t  pub_key;
} sce_ecc_key_pair_index_t;

/* ECDH key index data structure */
typedef struct sce_ecdh_key_index
{
    uint32_t type;
    uint32_t value[HW_SCE_SHARED_SECRET_KEY_INDEX_WORD_SIZE];
} sce_ecdh_key_index_t;

/* TLS CA certification public key index data structure */
typedef struct sce_tls_ca_certification_public_key_index
{
    uint32_t type;
    uint32_t value[HW_SCE_TLS_ROOT_PUBLIC_KEY_WORD_SIZE];
} sce_tls_ca_certification_public_key_index_t;

/* TLS P-256 ECC key index data structure */
typedef struct sce_tls_p256_ecc_key_index
{
    uint32_t type;
    uint32_t value[HW_SCE_TLS_P256_ECC_KEY_WORD_SIZE];
} sce_tls_p256_ecc_key_index_t;

/* Update key ring index data structure */
typedef struct sce_update_key_ring
{
    uint32_t type;
    uint32_t value[HW_SCE_UPDATE_KEY_RING_INDEX_WORD_SIZE];
} sce_update_key_ring_t;

/* The work area for AES */
typedef struct sce_aes_handle
{
    uint32_t            id;
    sce_aes_key_index_t key_index;
    uint32_t            current_input_data_size;
    uint8_t             last_1_block_as_fraction[HW_SCE_AES_BLOCK_BYTE_SIZE];
    uint8_t             last_2_block_as_fraction[HW_SCE_AES_BLOCK_BYTE_SIZE * 2];
    uint8_t             current_ivec[HW_SCE_AES_CBC_IV_BYTE_SIZE];
    uint8_t             current_icounter[HW_SCE_AES_CTR_ICOUNTER_BYTE_SIZE];
    uint8_t             flag_call_init;
} sce_aes_handle_t;

/* The work area for TDES */
typedef struct sce_tdes_handle
{
    uint32_t             id;
    sce_tdes_key_index_t key_index;
    uint32_t             current_input_data_size;
    uint8_t              last_1_block_as_fraction[HW_SCE_TDES_BLOCK_BYTE_SIZE];
    uint8_t              current_ivec[HW_SCE_TDES_CBC_IV_BYTE_SIZE * 2];
    uint8_t              flag_call_init;
} sce_tdes_handle_t;

/* The work area for MD5 */
typedef struct sce_sha_md5_handle
{
    uint32_t id;
    uint8_t  sha_buffer[HW_SCE_SHA256_HASH_LENGTH_BYTE_SIZE * 4];
    uint32_t all_received_length;
    uint32_t buffering_length;

    /* SHA1(20byte), SHA256(32byte), MD5(16byte) are supported */
    uint8_t current_hash[HW_SCE_SHA256_HASH_LENGTH_BYTE_SIZE];
    uint8_t flag_call_init;
} sce_sha_md5_handle_t;

/* The work area for HMAC-SHA */
typedef struct sce_hmac_sha_handle
{
    uint32_t                 id;
    sce_hmac_sha_key_index_t key_index;
    uint8_t  hmac_buffer[HW_SCE_SHA256_HASH_LENGTH_BYTE_SIZE * 4];
    uint32_t all_received_length;
    uint32_t buffering_length;
    uint8_t  flag_call_init;
} sce_hmac_sha_handle_t;

/* The work area for CMAC */
typedef struct sce_cmac_handle
{
    uint32_t            id;
    sce_aes_key_index_t key_index;
    uint8_t             cmac_buffer[HW_SCE_AES_BLOCK_BYTE_SIZE];
    uint32_t            all_received_length;
    uint32_t            buffering_length;
    uint8_t             flag_call_init;
} sce_cmac_handle_t;

/* The work area for GCM */
typedef struct sce_gcm_handle
{
    uint32_t            id;
    sce_aes_key_index_t key_index;
    uint8_t             gcm_buffer[HW_SCE_AES_BLOCK_BYTE_SIZE];
    uint8_t             gcm_aad_buffer[HW_SCE_AES_GCM_AAD_BLOCK_BYTE_SIZE];
    uint32_t            all_received_length;
    uint32_t            all_received_aad_length;
    uint32_t            buffering_length;
    uint32_t            buffering_aad_length;
    uint8_t             flag_call_init;
    uint8_t             flag_update_input_data;
} sce_gcm_handle_t;

/* The work area for CCM */
typedef struct sce_ccm_handle
{
    uint32_t            id;
    sce_aes_key_index_t key_index;
    uint8_t             formatted_data[HW_SCE_AES_CCM_B_FORMAT_BYTE_SIZE];
    uint8_t             counter[HW_SCE_AES_CCM_COUNTER_BYTE_SIZE];
    uint8_t             ccm_buffer[HW_SCE_AES_BLOCK_BYTE_SIZE];
    uint32_t            all_received_length;
    uint32_t            buffering_length;
    uint8_t             flag_call_init;
} sce_ccm_handle_t;

/* The work area for ECDH */
typedef struct sce_ecdh_handle
{
    uint32_t id;
    uint32_t flag_use_key_id;
    uint32_t key_id;
    uint32_t key_type;
    uint8_t  flag_call_init;
    uint8_t  flag_call_make_public;
    uint8_t  flag_call_read_public;
    uint8_t  flag_call_shared_secret;
} sce_ecdh_handle_t;

/* The work area for firmware update */
typedef struct sce_firmware_generate_mac_resume_handle
{
    uint32_t iLoop;
    uint32_t counter;
    uint32_t previous_counter;
    bool     use_resume_flag;
} sce_firmware_generate_mac_resume_handle_t;

/*! TRN mode */
typedef enum
{
    SCE_TRN_MODE_256bit      = 0,          /*!< TRN size is 8 words */
    SCE_TRN_MODE_FULLENTROPY = 1,          /*!< TRN size is 88 words (352bytes, full entropy) */
    SCE_TRN_MODE_VERIFY      = 2,          /*!< MAC Verify for DRBG state and get Pre TRN Mode */
    SCE_TRN_MODE_INVALID     = 0xffffffff, /*!< No TRN input has occurred yet */
} trn_mode_t;

/*! BIST execution mode */
typedef enum
{
    SCE_BIST_SKIP             = 0xC35A3CA5,      /*!< BIST skip */
    SCE_BIST_EXE_NON_BLK      = 0x3CA5C35A,      /*!< BIST exe non blocking mode */
    SCE_BIST_EXE_BLK          = 0xAAAAAAAA,      /*!< BIST exe blocking mode */
} bist_mode_t;

/*! SCE IRQ MASK */
typedef enum
{
    SCE_IRQ_MASK_NONE               = 0x00000000, ///< All available sources can trigger an interrupt.
    SCE_IRQ_MASK_ROM_OK             = 0x00000001, ///< ROM_OK             signal is masked.
    SCE_IRQ_MASK_SEDERROUT          = 0x00000002, ///< SEDERROUT          signal is masked.
    SCE_IRQ_MASK_DEDERROUT          = 0x00000004, ///< DEDERROUT          signal is masked.
    SCE_IRQ_MASK_INTERNAL_BUS_ERROR = 0x00000008, ///< INTERNAL_BUS_ERROR signal is masked.
    SCE_IRQ_MASK_LONG_PLG           = 0x00000010, ///< LONG_PLG           signal is masked.
    SCE_IRQ_MASK_PROC_BUSY          = 0x00000020, ///< PROC_BUSY          signal is masked.
    SCE_IRQ_MASK_LBIST_BUSY         = 0x00000040, ///< LBIST_BUSY         signal is masked.
    SCE_IRQ_MASK_SEC_DBG            = 0x00000080, ///< SEC_DBG            signal is masked.
    SCE_IRQ_MASK_NONSEC_DBG         = 0x00000100, ///< NONSEC_DBG         signal is masked.
    SCE_IRQ_MASK_ALL                = 0x000001ff, ///< All                signal is masked.
} sce_irq_mask_t;

/*! sce driver state */
typedef enum
{
    SCE_STATE_CLOSE           = 0,      /*!< Closed */
    SCE_STATE_LBIST_BUSY      = 1,      /*!< LBIST BUSY */
    SCE_STATE_AFTER_LBIST     = 2,      /*!< After LBIST */
    SCE_STATE_SELF_CHECK1_END = 3,      /*!< Self Check 1 END */
    SCE_STATE_SELF_CHECK2_END = 4,      /*!< Self Check 2 END */
    SCE_STATE_OPEN            = 5,      /*!< Opened */
} sce_state_t;

 /** Events that can trigger a callback function */
typedef enum e_sce_event
{
    SCE_EVENT_ROM_OK_IRQ             = 0x1,   ///< ROM_OK
    SCE_EVENT_SEDERROUT_IRQ          = 0x2,   ///< SEDERROUT
    SCE_EVENT_DEDERROUT_IRQ          = 0x4,   ///< DEDERROUT
    SCE_EVENT_INTERNAL_BUS_ERROR_IRQ = 0x8,   ///< INTERNAL_BUS_ERROR
    SCE_EVENT_LONG_PLG_IRQ           = 0x10,  ///< LONG_PLG
    SCE_EVENT_PROC_BUSY_IRQ          = 0x20,  ///< PROC_BUSY
    SCE_EVENT_LBIST_BUSY_IRQ         = 0x40,  ///< LBIST_BUSY
    SCE_EVENT_PATHCTRL0_IRQ          = 0x80,  ///< PATHCTRL0
    SCE_EVENT_PATHCTRL1_IRQ          = 0x100, ///< PATHCTRL1
} sce_event_t;

 #if (SCE_CFG_DTC_ENABLE) || (SCE_CFG_DMA_ENABLE)
typedef enum e_sce_chain_mode
{
    SCE_CHAIN_MODE_NONE      = 0,
    SCE_CHAIN_MODE_WRITE     = 1,
    SCE_CHAIN_MODE_WRITEREAD = 2,
} sce_chain_mode_t;
 #endif

/** SCE Callback parameter definition */
typedef struct st_sce_callback_args
{
    sce_event_t event;                 ///< Event code
    void const * p_context;            ///< Context provided to user during callback
} sce_callback_args_t;

//extended structure
typedef struct st_sce_extend_extended_cfg
{
    trn_mode_t      trn_mode;          ///< TRN mode
    uint8_t * (* trn_cb)(void);        ///< a function pointer returning a pointer to the TRN buffer (MAX size is 88 * 4 = 352 bytes)

    bist_mode_t     bist_mode;         ///< BIST execution mode

    uint8_t         gen_ipl;           ///< Generic interrupt priority
    IRQn_Type       gen_irq;           ///< Generic interrupt IRQ number
    sce_irq_mask_t  irq_mask;          ///< RSIP_IRQ_MASK_REG setting

    /** Transfer API support */
    transfer_instance_t const * p_transfer_tx;   ///< Transfer instance, transmit to RSIP. Set to NULL if unused.
    transfer_instance_t const * p_transfer_rx;   ///< Transfer instance, receive from RSIP. Set to NULL if unused.
    elc_instance_t      const * p_elc;           ///< Pointer to ELC instance for Transfer. Set to NULL if unused.
    elc_software_event_t elc_swevt_tx_num;       ///< ELC Software Event number for Transfer TX
    elc_software_event_t elc_swevt_rx_num;       ///< ELC Software Event number for Transfer RX
    uint8_t              elc_swevt_tx_ipl;       ///< ELC Software Event interrupt priority for Transfer TX
    uint8_t              elc_swevt_rx_ipl;       ///< ELC Software Event interrupt priority for Transfer RX
    IRQn_Type            elc_swevt_tx_irq;       ///< ELC Software Event interrupt number for Transfer TX
    IRQn_Type            elc_swevt_rx_irq;       ///< ELC Software Event interrupt number for Transfer RX
} sce_extended_cfg_t;

/** configuration block */
typedef struct st_sce_cfg
{
    void const * p_extend;             ///< pointer to extended structure
} sce_cfg_t;

/** instance control block */
typedef struct st_sce_instance_ctrl
{
	volatile sce_state_t     state;             ///< sce driver state
    void (* p_callback)(sce_callback_args_t *); ///< Pointer to callback that is called when a sce_event_t occurs.
    sce_callback_args_t * p_callback_memory;    ///< Pointer to non-secure memory that can be used to pass arguments to a callback in non-secure memory.
    void const * p_context;                     ///< Pointer to context to be passed into callback function

    sce_cfg_t const * p_cfg;           ///< pointer to configuration block
} sce_instance_ctrl_t;

typedef void sce_ctrl_t;               ///< pointer to instance control block

/* The callback function pointer type for HW_SCE_GenerateFirmwareMAC */
typedef void (* SCE_GEN_MAC_CB_FUNC_T)(SCE_FW_CB_REQ_TYPE req_type, uint32_t iLoop, uint32_t * counter,
                                       uint32_t * InData_UpProgram, uint32_t * OutData_Program, uint32_t MAX_CNT);

typedef void (* sce_chain_callback_t)(void);

typedef enum e_sce_pk_nb_kind
{
    SCE_PK_NB_KIND_NONE = 0,
    SCE_PK_NB_KIND_SCALAR_MULT,
    SCE_PK_NB_KIND_ECDSA_SIGN,
    SCE_PK_NB_KIND_KEY_PAIR_GENERATE,
} sce_pk_nb_kind_t;

typedef enum e_sce_pk_nb_phase
{
    SCE_PK_NB_PHASE_NONE = 0,
    SCE_PK_NB_PHASE_WAIT_0,
} sce_pk_nb_phase_t;

/**********************************************************************************************************************
 * External global variables
 *********************************************************************************************************************/

/**********************************************************************************************************************
 * Exported global functions
 *********************************************************************************************************************/
fsp_err_t HW_SCE_Open(lifecycle_t                                   lifecycle,
                      sce_tls_ca_certification_public_key_index_t * key_index_1,
                      sce_update_key_ring_t                       * key_index_2);
fsp_err_t HW_SCE_Close(sce_ctrl_t * const p_api_ctrl);
void      HW_SCE_SoftwareReset(void);
fsp_err_t HW_SCE_SelfCheck2(void);
fsp_err_t HW_SCE_SelfCheck3(void);
fsp_err_t HW_SCE_McuSpecificInitStart (sce_ctrl_t * const p_api_ctrl, sce_cfg_t const * const p_cfg);
fsp_err_t HW_SCE_McuSpecificInitAfterLbist (sce_ctrl_t * const p_api_ctrl);
fsp_err_t HW_SCE_McuSpecificInitAfterSelfCheck1 (sce_ctrl_t * const p_api_ctrl);
fsp_err_t HW_SCE_CallbackSet (sce_ctrl_t * const          p_api_ctrl,
                             void (                    * p_callback)(sce_callback_args_t *),
                             void const * const          p_context,
                             sce_callback_args_t * const p_callback_memory);
fsp_err_t HW_SCE_DrbgTrnModeGet(trn_mode_t * const pre_trn_mode);

fsp_err_t HW_SCE_Ecc256ScalarMultiplicationSubNonBlocking (const uint32_t InData_CurveType[], const uint32_t InData_KeyMode[], const uint32_t InData_KeyIndex[], const uint32_t InData_Key[], const uint32_t InData_PubKey[], const uint32_t InData_DomainParam[], uint32_t OutData_R[]);
fsp_err_t HW_SCE_Ecc384ScalarMultiplicationSubNonBlocking (const uint32_t InData_CurveType[], const uint32_t InData_KeyMode[], const uint32_t InData_KeyIndex[], const uint32_t InData_Key[], const uint32_t InData_PubKey[], const uint32_t InData_DomainParam[], uint32_t OutData_R[]);
fsp_err_t HW_SCE_EcdsaSignatureGenerateSubNonBlocking (const uint32_t InData_CurveType[], const uint32_t InData_KeyMode[], const uint32_t InData_KeyIndex[], const uint32_t InData_Key[], const uint32_t InData_MsgDgst[], const uint32_t InData_DomainParam[], uint32_t OutData_Signature[]);
fsp_err_t HW_SCE_EcdsaP384SignatureGenerateSubNonBlocking (const uint32_t InData_CurveType[], const uint32_t InData_KeyMode[], const uint32_t InData_KeyIndex[], const uint32_t InData_Key[], const uint32_t InData_MsgDgst[], const uint32_t InData_DomainParam[], uint32_t OutData_Signature[]);
fsp_err_t HW_SCE_GenerateEccRandomKeyIndexSubNonBlocking (const uint32_t InData_KeyMode[], const uint32_t InData_CurveType[], const uint32_t InData_DomainParam[], uint32_t OutData_PubKey[], uint32_t OutData_PrivKeyIndex[], uint32_t OutData_PrivKey[]);
fsp_err_t HW_SCE_GenerateEccP384RandomKeyIndexSubNonBlocking (const uint32_t InData_KeyMode[], const uint32_t InData_CurveType[], const uint32_t InData_DomainParam[], uint32_t OutData_PubKey[], uint32_t OutData_PrivKeyIndex[], uint32_t OutData_PrivKey[]);
fsp_err_t HW_SCE_PkNbKindPhaseResultGet (sce_pk_nb_kind_t * p_kind, sce_pk_nb_phase_t * p_phase, fsp_err_t * p_result);
fsp_err_t HW_SCE_PkNbCheckResume (fsp_err_t * p_result);

// added for RA6M4 start
fsp_err_t HW_SCE_FwIntegrityCheck(void);
fsp_err_t HW_SCE_UpdateOemKeyIndex(lifecycle_t   lifecycle,
                                   sce_oem_cmd_t key_type,
                                   uint8_t     * iv,
                                   uint8_t     * encrypted_oem_key,
                                   uint32_t    * key_index);

// added for RA6M4 end

fsp_err_t HW_SCE_GenerateAes128KeyIndex(uint8_t             * encrypted_provisioning_key,
                                        uint8_t             * iv,
                                        uint8_t             * encrypted_key,
                                        sce_aes_key_index_t * key_index);
fsp_err_t HW_SCE_GenerateAes192KeyIndex(uint8_t             * encrypted_provisioning_key,
                                        uint8_t             * iv,
                                        uint8_t             * encrypted_key,
                                        sce_aes_key_index_t * key_index);
fsp_err_t HW_SCE_GenerateAes256KeyIndex(uint8_t             * encrypted_provisioning_key,
                                        uint8_t             * iv,
                                        uint8_t             * encrypted_key,
                                        sce_aes_key_index_t * key_index);
fsp_err_t HW_SCE_GenerateTdesKeyIndex(uint8_t              * encrypted_provisioning_key,
                                      uint8_t              * iv,
                                      uint8_t              * encrypted_key,
                                      sce_tdes_key_index_t * key_index);
fsp_err_t HW_SCE_GenerateRsa1024PublicKeyIndex(uint8_t                        * encrypted_provisioning_key,
                                               uint8_t                        * iv,
                                               uint8_t                        * encrypted_key,
                                               sce_rsa1024_public_key_index_t * key_index);
fsp_err_t HW_SCE_GenerateRsa1024PrivateKeyIndex(uint8_t                         * encrypted_provisioning_key,
                                                uint8_t                         * iv,
                                                uint8_t                         * encrypted_key,
                                                sce_rsa1024_private_key_index_t * key_index);
fsp_err_t HW_SCE_GenerateRsa2048PublicKeyIndex(uint8_t                        * encrypted_provisioning_key,
                                               uint8_t                        * iv,
                                               uint8_t                        * encrypted_key,
                                               sce_rsa2048_public_key_index_t * key_index);
fsp_err_t HW_SCE_GenerateRsa2048PrivateKeyIndex(uint8_t                         * encrypted_provisioning_key,
                                                uint8_t                         * iv,
                                                uint8_t                         * encrypted_key,
                                                sce_rsa2048_private_key_index_t * key_index);
fsp_err_t HW_SCE_GenerateRsa3072PublicKeyIndex(uint8_t                        * encrypted_provisioning_key,
                                               uint8_t                        * iv,
                                               uint8_t                        * encrypted_key,
                                               sce_rsa3072_public_key_index_t * key_index);
fsp_err_t HW_SCE_GenerateRsa3072PrivateKeyIndex(uint8_t                         * encrypted_provisioning_key,
                                                uint8_t                         * iv,
                                                uint8_t                         * encrypted_key,
                                                sce_rsa3072_private_key_index_t * key_index);
fsp_err_t HW_SCE_GenerateRsa4096PublicKeyIndex(uint8_t                        * encrypted_provisioning_key,
                                               uint8_t                        * iv,
                                               uint8_t                        * encrypted_key,
                                               sce_rsa4096_public_key_index_t * key_index);
fsp_err_t HW_SCE_GenerateRsa4096PrivateKeyIndex(uint8_t                         * encrypted_provisioning_key,
                                                uint8_t                         * iv,
                                                uint8_t                         * encrypted_key,
                                                sce_rsa4096_private_key_index_t * key_index);
fsp_err_t HW_SCE_GenerateTlsRsaPublicKeyIndex(uint8_t                                     * encrypted_provisioning_key,
                                              uint8_t                                     * iv,
                                              uint8_t                                     * encrypted_key,
                                              sce_tls_ca_certification_public_key_index_t * key_index);
fsp_err_t HW_SCE_GenerateEccP192PublicKeyIndex(uint8_t                    * encrypted_provisioning_key,
                                               uint8_t                    * iv,
                                               uint8_t                    * encrypted_key,
                                               sce_ecc_public_key_index_t * key_index);
fsp_err_t HW_SCE_GenerateEccP224PublicKeyIndex(uint8_t                    * encrypted_provisioning_key,
                                               uint8_t                    * iv,
                                               uint8_t                    * encrypted_key,
                                               sce_ecc_public_key_index_t * key_index);
fsp_err_t HW_SCE_GenerateEccP256PublicKeyIndex(uint8_t                    * encrypted_provisioning_key,
                                               uint8_t                    * iv,
                                               uint8_t                    * encrypted_key,
                                               sce_ecc_public_key_index_t * key_index);
fsp_err_t HW_SCE_GenerateEccP384PublicKeyIndex(uint8_t                    * encrypted_provisioning_key,
                                               uint8_t                    * iv,
                                               uint8_t                    * encrypted_key,
                                               sce_ecc_public_key_index_t * key_index);
fsp_err_t HW_SCE_GenerateEccP192PrivateKeyIndex(uint8_t                     * encrypted_provisioning_key,
                                                uint8_t                     * iv,
                                                uint8_t                     * encrypted_key,
                                                sce_ecc_private_key_index_t * key_index);
fsp_err_t HW_SCE_GenerateEccP224PrivateKeyIndex(uint8_t                     * encrypted_provisioning_key,
                                                uint8_t                     * iv,
                                                uint8_t                     * encrypted_key,
                                                sce_ecc_private_key_index_t * key_index);
fsp_err_t HW_SCE_GenerateEccP256PrivateKeyIndex(uint8_t                     * encrypted_provisioning_key,
                                                uint8_t                     * iv,
                                                uint8_t                     * encrypted_key,
                                                sce_ecc_private_key_index_t * key_index);
fsp_err_t HW_SCE_GenerateEccP384PrivateKeyIndex(uint8_t                     * encrypted_provisioning_key,
                                                uint8_t                     * iv,
                                                uint8_t                     * encrypted_key,
                                                sce_ecc_private_key_index_t * key_index);
fsp_err_t HW_SCE_GenerateSha1HmacKeyIndex(uint8_t                  * encrypted_provisioning_key,
                                          uint8_t                  * iv,
                                          uint8_t                  * encrypted_key,
                                          sce_hmac_sha_key_index_t * key_index);
fsp_err_t HW_SCE_GenerateSha256HmacKeyIndex(uint8_t                  * encrypted_provisioning_key,
                                            uint8_t                  * iv,
                                            uint8_t                  * encrypted_key,
                                            sce_hmac_sha_key_index_t * key_index);
fsp_err_t HW_SCE_GenerateTlsP256EccKeyIndex(sce_tls_p256_ecc_key_index_t * tls_p256_ecc_key_index,
                                            uint8_t                      * ephemeral_ecdh_public_key);
fsp_err_t HW_SCE_GenerateAes128RandomKeyIndex(sce_aes_key_index_t * key_index);
fsp_err_t HW_SCE_GenerateAes192RandomKeyIndex(sce_aes_key_index_t * key_index);
fsp_err_t HW_SCE_GenerateAes256RandomKeyIndex(sce_aes_key_index_t * key_index);
fsp_err_t HW_SCE_GenerateAes128XtsRandomKeyIndex(sce_aes_key_index_t * key_index);
fsp_err_t HW_SCE_GenerateAes256XtsRandomKeyIndex(sce_aes_key_index_t * key_index);
fsp_err_t HW_SCE_GenerateRsa1024RandomKeyIndex(sce_rsa1024_key_pair_index_t * key_pair_index);
fsp_err_t HW_SCE_GenerateRsa2048RandomKeyIndex(sce_rsa2048_key_pair_index_t * key_pair_index);
fsp_err_t HW_SCE_GenerateRsa3072RandomKeyIndex(sce_rsa3072_key_pair_index_t * key_pair_index);
fsp_err_t HW_SCE_GenerateRsa4096RandomKeyIndex(sce_rsa4096_key_pair_index_t * key_pair_index);
fsp_err_t HW_SCE_GenerateTdesRandomKeyIndex(sce_tdes_key_index_t * key_index);
fsp_err_t HW_SCE_GenerateEccP192RandomKeyIndex(uint32_t * indata_curvetype, sce_ecc_key_pair_index_t * key_pair_index);
fsp_err_t HW_SCE_GenerateEccP224RandomKeyIndex(uint32_t * indata_curvetype, sce_ecc_key_pair_index_t * key_pair_index);
fsp_err_t HW_SCE_GenerateEccP256RandomKeyIndex(uint32_t * indata_curvetype, sce_ecc_key_pair_index_t * key_pair_index);
fsp_err_t HW_SCE_GenerateEccP384RandomKeyIndex(uint32_t * indata_curvetype, sce_ecc_key_pair_index_t * key_pair_index);
fsp_err_t HW_SCE_GenerateRandomNumber(uint32_t * random);
fsp_err_t HW_SCE_GenerateUpdateKeyRingKeyIndex(lifecycle_t             lifecycle,
                                               uint8_t               * encrypted_provisioning_key,
                                               uint8_t               * iv,
                                               uint8_t               * encrypted_key,
                                               sce_update_key_ring_t * key_index);
uint32_t HW_SCE_GetVersion(void);

fsp_err_t HW_SCE_GenerateAes128PlainKeyIndex(uint8_t * plain_key, sce_aes_key_index_t * key_index);
fsp_err_t HW_SCE_GenerateAes192PlainKeyIndex(uint8_t * plain_key, sce_aes_key_index_t * key_index);
fsp_err_t HW_SCE_GenerateAes256PlainKeyIndex(uint8_t * plain_key, sce_aes_key_index_t * key_index);
fsp_err_t HW_SCE_GenerateAes128XtsPlainKeyIndex(uint8_t * plain_key, sce_aes_key_index_t * key_index);
fsp_err_t HW_SCE_GenerateAes256XtsPlainKeyIndex(uint8_t * plain_key, sce_aes_key_index_t * key_index);
fsp_err_t HW_SCE_GenerateRsa2048PublicPlainKeyIndex(uint8_t * plain_key, sce_rsa2048_public_key_index_t * key_index);
fsp_err_t HW_SCE_GenerateRsa2048PrivatePlainKeyIndex(uint8_t * plain_key, sce_rsa2048_private_key_index_t * key_index);
fsp_err_t HW_SCE_GenerateRsa3072PublicPlainKeyIndex(uint8_t * plain_key, sce_rsa3072_public_key_index_t * key_index);
fsp_err_t HW_SCE_GenerateRsa3072PrivatePlainKeyIndex(uint8_t * plain_key, sce_rsa3072_private_key_index_t * key_index);
fsp_err_t HW_SCE_GenerateRsa4096PublicPlainKeyIndex(uint8_t * plain_key, sce_rsa4096_public_key_index_t * key_index);
fsp_err_t HW_SCE_GenerateRsa4096PrivatePlainKeyIndex(uint8_t * plain_key, sce_rsa4096_private_key_index_t * key_index);
fsp_err_t HW_SCE_GenerateEccP224PublicPlainKeyIndex(uint8_t * plain_key, sce_ecc_public_key_index_t * key_index);
fsp_err_t HW_SCE_GenerateEccP256PublicPlainKeyIndex(uint8_t * plain_key, sce_ecc_public_key_index_t * key_index);
fsp_err_t HW_SCE_GenerateEccP384PublicPlainKeyIndex(uint8_t * plain_key, sce_ecc_public_key_index_t * key_index);
fsp_err_t HW_SCE_GenerateEccP224PrivatePlainKeyIndex(uint8_t * plain_key, sce_ecc_private_key_index_t * key_index);
fsp_err_t HW_SCE_GenerateEccP256PrivatePlainKeyIndex(uint8_t * plain_key, sce_ecc_private_key_index_t * key_index);
fsp_err_t HW_SCE_GenerateEccP384PrivatePlainKeyIndex(uint8_t * plain_key, sce_ecc_private_key_index_t * key_index);
fsp_err_t HW_SCE_GenerateSha256HmacPlainKeyIndex(uint8_t * plain_key, sce_hmac_sha_key_index_t * key_index);

fsp_err_t HW_SCE_GenerateEccP256r1PublicPlainKeyIndex(uint8_t * plain_key, sce_ecc_public_key_index_t * key_index);
fsp_err_t HW_SCE_GenerateEccP384r1PublicPlainKeyIndex(uint8_t * plain_key, sce_ecc_public_key_index_t * key_index);
fsp_err_t HW_SCE_GenerateEccP256r1PrivatePlainKeyIndex(uint8_t * plain_key, sce_ecc_private_key_index_t * key_index);
fsp_err_t HW_SCE_GenerateEccP384r1PrivatePlainKeyIndex(uint8_t * plain_key, sce_ecc_private_key_index_t * key_index);

fsp_err_t HW_SCE_GenerateEccSecp256k1PublicPlainKeyIndex(uint8_t * plain_key, sce_ecc_public_key_index_t * key_index);
fsp_err_t HW_SCE_GenerateEccSecp256k1PrivatePlainKeyIndex(uint8_t * plain_key, sce_ecc_private_key_index_t * key_index);

fsp_err_t HW_SCE_UpdateAes128KeyIndex(lifecycle_t           lifecycle,
                                      uint8_t             * iv,
                                      uint8_t             * encrypted_key,
                                      sce_aes_key_index_t * key_index);
fsp_err_t HW_SCE_UpdateAes192KeyIndex(lifecycle_t           lifecycle,
                                      uint8_t             * iv,
                                      uint8_t             * encrypted_key,
                                      sce_aes_key_index_t * key_index);
fsp_err_t HW_SCE_UpdateAes256KeyIndex(lifecycle_t           lifecycle,
                                      uint8_t             * iv,
                                      uint8_t             * encrypted_key,
                                      sce_aes_key_index_t * key_index);
fsp_err_t HW_SCE_UpdateAes128XtsKeyIndex(lifecycle_t           lifecycle,
                                         uint8_t             * iv,
                                         uint8_t             * encrypted_key,
                                         sce_aes_key_index_t * key_index);
fsp_err_t HW_SCE_UpdateAes256XtsKeyIndex(lifecycle_t           lifecycle,
                                         uint8_t             * iv,
                                         uint8_t             * encrypted_key,
                                         sce_aes_key_index_t * key_index);
fsp_err_t HW_SCE_UpdateTdesKeyIndex(uint8_t * iv, uint8_t * encrypted_key, sce_tdes_key_index_t * key_index);
fsp_err_t HW_SCE_UpdateRsa1024PublicKeyIndex(uint8_t                        * iv,
                                             uint8_t                        * encrypted_key,
                                             sce_rsa1024_public_key_index_t * key_index);
fsp_err_t HW_SCE_UpdateRsa1024PrivateKeyIndex(uint8_t                         * iv,
                                              uint8_t                         * encrypted_key,
                                              sce_rsa1024_private_key_index_t * key_index);
fsp_err_t HW_SCE_UpdateRsa2048PublicKeyIndex(uint8_t                        * iv,
                                             uint8_t                        * encrypted_key,
                                             sce_rsa2048_public_key_index_t * key_index);
fsp_err_t HW_SCE_UpdateRsa2048PrivateKeyIndex(uint8_t                         * iv,
                                              uint8_t                         * encrypted_key,
                                              sce_rsa2048_private_key_index_t * key_index);
fsp_err_t HW_SCE_UpdateRsa3072PublicKeyIndex(uint8_t                        * iv,
                                             uint8_t                        * encrypted_key,
                                             sce_rsa3072_public_key_index_t * key_index);
fsp_err_t HW_SCE_UpdateRsa3072PrivateKeyIndex(uint8_t                         * iv,
                                              uint8_t                         * encrypted_key,
                                              sce_rsa3072_private_key_index_t * key_index);
fsp_err_t HW_SCE_UpdateRsa4096PublicKeyIndex(uint8_t                        * iv,
                                             uint8_t                        * encrypted_key,
                                             sce_rsa4096_public_key_index_t * key_index);
fsp_err_t HW_SCE_UpdateRsa4096PrivateKeyIndex(uint8_t                         * iv,
                                              uint8_t                         * encrypted_key,
                                              sce_rsa4096_private_key_index_t * key_index);
fsp_err_t HW_SCE_UpdateTlsRsaPublicKeyIndex(uint8_t                                     * iv,
                                            uint8_t                                     * encrypted_key,
                                            sce_tls_ca_certification_public_key_index_t * key_index);
fsp_err_t HW_SCE_UpdateEccP192PublicKeyIndex(uint8_t                    * iv,
                                             uint8_t                    * encrypted_key,
                                             sce_ecc_public_key_index_t * key_index);
fsp_err_t HW_SCE_UpdateEccP224PublicKeyIndex(uint8_t                    * iv,
                                             uint8_t                    * encrypted_key,
                                             sce_ecc_public_key_index_t * key_index);
fsp_err_t HW_SCE_UpdateEccP256PublicKeyIndex(uint8_t                    * iv,
                                             uint8_t                    * encrypted_key,
                                             sce_ecc_public_key_index_t * key_index);
fsp_err_t HW_SCE_UpdateEccP384PublicKeyIndex(uint8_t                    * iv,
                                             uint8_t                    * encrypted_key,
                                             sce_ecc_public_key_index_t * key_index);
fsp_err_t HW_SCE_UpdateEccP192PrivateKeyIndex(uint8_t                     * iv,
                                              uint8_t                     * encrypted_key,
                                              sce_ecc_private_key_index_t * key_index);
fsp_err_t HW_SCE_UpdateEccP224PrivateKeyIndex(uint8_t                     * iv,
                                              uint8_t                     * encrypted_key,
                                              sce_ecc_private_key_index_t * key_index);
fsp_err_t HW_SCE_UpdateEccP256PrivateKeyIndex(uint8_t                     * iv,
                                              uint8_t                     * encrypted_key,
                                              sce_ecc_private_key_index_t * key_index);
fsp_err_t HW_SCE_UpdateEccP384PrivateKeyIndex(uint8_t                     * iv,
                                              uint8_t                     * encrypted_key,
                                              sce_ecc_private_key_index_t * key_index);
fsp_err_t HW_SCE_Ecc256ScalarMultiplication(uint32_t * InData_CurveType,
                                            uint32_t * InData_Cmd,
                                            uint32_t * InData_KeyIndex,
                                            uint32_t * InData_PubKey,
                                            uint32_t * OutData_R);
fsp_err_t HW_SCE_Ecc384ScalarMultiplication(uint32_t * InData_CurveType,
                                            uint32_t * InData_KeyIndex,
                                            uint32_t * InData_PubKey,
                                            uint32_t * OutData_R);
fsp_err_t HW_SCE_UpdateSha1HmacKeyIndex(uint8_t * iv, uint8_t * encrypted_key, sce_hmac_sha_key_index_t * key_index);
fsp_err_t HW_SCE_UpdateSha256HmacKeyIndex(uint8_t * iv, uint8_t * encrypted_key, sce_hmac_sha_key_index_t * key_index);

fsp_err_t HW_SCE_StartUpdateFirmware(void);
fsp_err_t HW_SCE_GenerateFirmwareMAC(uint32_t                                  * InData_KeyIndex,
                                     uint32_t                                  * InData_SessionKey,
                                     uint32_t                                  * InData_UpProgram,
                                     uint32_t                                  * InData_IV,
                                     uint32_t                                  * OutData_Program,
                                     uint32_t                                    MAX_CNT,
                                     SCE_GEN_MAC_CB_FUNC_T                       p_callback,
                                     sce_firmware_generate_mac_resume_handle_t * sce_firmware_generate_mac_resume_handle);
fsp_err_t HW_SCE_VerifyFirmwareMAC(uint32_t * InData_Program, uint32_t MAX_CNT, uint32_t * InData_MAC);

fsp_err_t HW_SCE_Aes128EcbEncryptInit(sce_aes_handle_t * handle, sce_aes_key_index_t * key_index);
fsp_err_t HW_SCE_Aes128EcbEncryptUpdate(sce_aes_handle_t * handle,
                                        uint8_t          * plain,
                                        uint8_t          * cipher,
                                        uint32_t           plain_length);
fsp_err_t HW_SCE_Aes128EcbEncryptFinal(sce_aes_handle_t * handle, uint8_t * cipher, uint32_t * cipher_length);
fsp_err_t HW_SCE_Aes128EcbDecryptInit(sce_aes_handle_t * handle, sce_aes_key_index_t * key_index);
fsp_err_t HW_SCE_Aes128EcbDecryptUpdate(sce_aes_handle_t * handle,
                                        uint8_t          * cipher,
                                        uint8_t          * plain,
                                        uint32_t           cipher_length);
fsp_err_t HW_SCE_Aes128EcbDecryptFinal(sce_aes_handle_t * handle, uint8_t * plain, uint32_t * plain_length);
fsp_err_t HW_SCE_Aes128CbcEncryptInit(sce_aes_handle_t * handle, sce_aes_key_index_t * key_index, uint8_t * ivec);
fsp_err_t HW_SCE_Aes128CbcEncryptUpdate(sce_aes_handle_t * handle,
                                        uint8_t          * plain,
                                        uint8_t          * cipher,
                                        uint32_t           plain_length);
fsp_err_t HW_SCE_Aes128CbcEncryptFinal(sce_aes_handle_t * handle, uint8_t * cipher, uint32_t * cipher_length);
fsp_err_t HW_SCE_Aes128CbcDecryptInit(sce_aes_handle_t * handle, sce_aes_key_index_t * key_index, uint8_t * ivec);
fsp_err_t HW_SCE_Aes128CbcDecryptUpdate(sce_aes_handle_t * handle,
                                        uint8_t          * cipher,
                                        uint8_t          * plain,
                                        uint32_t           cipher_length);
fsp_err_t HW_SCE_Aes128CbcDecryptFinal(sce_aes_handle_t * handle, uint8_t * plain, uint32_t * plain_length);

fsp_err_t HW_SCE_Aes192EcbEncryptInit(sce_aes_handle_t * handle, sce_aes_key_index_t * key_index);
fsp_err_t HW_SCE_Aes192EcbEncryptUpdate(sce_aes_handle_t * handle,
                                        uint8_t          * plain,
                                        uint8_t          * cipher,
                                        uint32_t           plain_length);
fsp_err_t HW_SCE_Aes192EcbEncryptFinal(sce_aes_handle_t * handle, uint8_t * cipher, uint32_t * cipher_length);
fsp_err_t HW_SCE_Aes192EcbDecryptInit(sce_aes_handle_t * handle, sce_aes_key_index_t * key_index);
fsp_err_t HW_SCE_Aes192EcbDecryptUpdate(sce_aes_handle_t * handle,
                                        uint8_t          * cipher,
                                        uint8_t          * plain,
                                        uint32_t           cipher_length);
fsp_err_t HW_SCE_Aes192EcbDecryptFinal(sce_aes_handle_t * handle, uint8_t * plain, uint32_t * plain_length);
fsp_err_t HW_SCE_Aes192CbcEncryptInit(sce_aes_handle_t * handle, sce_aes_key_index_t * key_index, uint8_t * ivec);
fsp_err_t HW_SCE_Aes192CbcEncryptUpdate(sce_aes_handle_t * handle,
                                        uint8_t          * plain,
                                        uint8_t          * cipher,
                                        uint32_t           plain_length);
fsp_err_t HW_SCE_Aes192CbcEncryptFinal(sce_aes_handle_t * handle, uint8_t * cipher, uint32_t * cipher_length);
fsp_err_t HW_SCE_Aes192CbcDecryptInit(sce_aes_handle_t * handle, sce_aes_key_index_t * key_index, uint8_t * ivec);
fsp_err_t HW_SCE_Aes192CbcDecryptUpdate(sce_aes_handle_t * handle,
                                        uint8_t          * cipher,
                                        uint8_t          * plain,
                                        uint32_t           cipher_length);
fsp_err_t HW_SCE_Aes192CbcDecryptFinal(sce_aes_handle_t * handle, uint8_t * plain, uint32_t * plain_length);

fsp_err_t HW_SCE_Aes256EcbEncryptInit(sce_aes_handle_t * handle, sce_aes_key_index_t * key_index);
fsp_err_t HW_SCE_Aes256EcbEncryptUpdate(sce_aes_handle_t * handle,
                                        uint8_t          * plain,
                                        uint8_t          * cipher,
                                        uint32_t           plain_length);
fsp_err_t HW_SCE_Aes256EcbEncryptFinal(sce_aes_handle_t * handle, uint8_t * cipher, uint32_t * cipher_length);
fsp_err_t HW_SCE_Aes256EcbDecryptInit(sce_aes_handle_t * handle, sce_aes_key_index_t * key_index);
fsp_err_t HW_SCE_Aes256EcbDecryptUpdate(sce_aes_handle_t * handle,
                                        uint8_t          * cipher,
                                        uint8_t          * plain,
                                        uint32_t           cipher_length);
fsp_err_t HW_SCE_Aes256EcbDecryptFinal(sce_aes_handle_t * handle, uint8_t * plain, uint32_t * plain_length);
fsp_err_t HW_SCE_Aes256CbcEncryptInit(sce_aes_handle_t * handle, sce_aes_key_index_t * key_index, uint8_t * ivec);
fsp_err_t HW_SCE_Aes256CbcEncryptUpdate(sce_aes_handle_t * handle,
                                        uint8_t          * plain,
                                        uint8_t          * cipher,
                                        uint32_t           plain_length);
fsp_err_t HW_SCE_Aes256CbcEncryptFinal(sce_aes_handle_t * handle, uint8_t * cipher, uint32_t * cipher_length);
fsp_err_t HW_SCE_Aes256CbcDecryptInit(sce_aes_handle_t * handle, sce_aes_key_index_t * key_index, uint8_t * ivec);
fsp_err_t HW_SCE_Aes256CbcDecryptUpdate(sce_aes_handle_t * handle,
                                        uint8_t          * cipher,
                                        uint8_t          * plain,
                                        uint32_t           cipher_length);
fsp_err_t HW_SCE_Aes256CbcDecryptFinal(sce_aes_handle_t * handle, uint8_t * plain, uint32_t * plain_length);

fsp_err_t HW_SCE_Aes128CtrEncryptInit(sce_aes_handle_t * handle, sce_aes_key_index_t * key_index, uint8_t * icounter);
fsp_err_t HW_SCE_Aes128CtrEncryptUpdate(sce_aes_handle_t * handle,
                                        uint8_t          * plain,
                                        uint8_t          * cipher,
                                        uint32_t           plain_length);
fsp_err_t HW_SCE_Aes128CtrEncryptFinal(sce_aes_handle_t * handle, uint8_t * cipher, uint32_t * cipher_length);
fsp_err_t HW_SCE_Aes128CtrDecryptInit(sce_aes_handle_t * handle, sce_aes_key_index_t * key_index, uint8_t * icounter);
fsp_err_t HW_SCE_Aes128CtrDecryptUpdate(sce_aes_handle_t * handle,
                                        uint8_t          * cipher,
                                        uint8_t          * plain,
                                        uint32_t           cipher_length);
fsp_err_t HW_SCE_Aes128CtrDecryptFinal(sce_aes_handle_t * handle, uint8_t * plain, uint32_t * plain_length);

fsp_err_t HW_SCE_Aes192CtrEncryptInit(sce_aes_handle_t * handle, sce_aes_key_index_t * key_index, uint8_t * icounter);
fsp_err_t HW_SCE_Aes192CtrEncryptUpdate(sce_aes_handle_t * handle,
                                        uint8_t          * plain,
                                        uint8_t          * cipher,
                                        uint32_t           plain_length);
fsp_err_t HW_SCE_Aes192CtrEncryptFinal(sce_aes_handle_t * handle, uint8_t * cipher, uint32_t * cipher_length);
fsp_err_t HW_SCE_Aes192CtrDecryptInit(sce_aes_handle_t * handle, sce_aes_key_index_t * key_index, uint8_t * icounter);
fsp_err_t HW_SCE_Aes192CtrDecryptUpdate(sce_aes_handle_t * handle,
                                        uint8_t          * cipher,
                                        uint8_t          * plain,
                                        uint32_t           cipher_length);
fsp_err_t HW_SCE_Aes192CtrDecryptFinal(sce_aes_handle_t * handle, uint8_t * plain, uint32_t * plain_length);

fsp_err_t HW_SCE_Aes256CtrEncryptInit(sce_aes_handle_t * handle, sce_aes_key_index_t * key_index, uint8_t * icounter);
fsp_err_t HW_SCE_Aes256CtrEncryptUpdate(sce_aes_handle_t * handle,
                                        uint8_t          * plain,
                                        uint8_t          * cipher,
                                        uint32_t           plain_length);
fsp_err_t HW_SCE_Aes256CtrEncryptFinal(sce_aes_handle_t * handle, uint8_t * cipher, uint32_t * cipher_length);
fsp_err_t HW_SCE_Aes256CtrDecryptInit(sce_aes_handle_t * handle, sce_aes_key_index_t * key_index, uint8_t * icounter);
fsp_err_t HW_SCE_Aes256CtrDecryptUpdate(sce_aes_handle_t * handle,
                                        uint8_t          * cipher,
                                        uint8_t          * plain,
                                        uint32_t           cipher_length);
fsp_err_t HW_SCE_Aes256CtrDecryptFinal(sce_aes_handle_t * handle, uint8_t * plain, uint32_t * plain_length);

fsp_err_t HW_SCE_Aes128XtsEncryptInit(sce_aes_handle_t * handle, sce_aes_key_index_t * key_index, uint8_t * ivec);
fsp_err_t HW_SCE_Aes128XtsEncryptUpdate(sce_aes_handle_t * handle,
                                        uint8_t          * plain,
                                        uint8_t          * cipher,
                                        uint32_t           text_bitlen);
fsp_err_t HW_SCE_Aes128XtsEncryptFinal(sce_aes_handle_t * handle,
                                       uint8_t          * plain,
                                       uint8_t          * cipher,
                                       uint32_t           text_bitlen);
fsp_err_t HW_SCE_Aes128XtsDecryptInit(sce_aes_handle_t * handle, sce_aes_key_index_t * key_index, uint8_t * ivec);
fsp_err_t HW_SCE_Aes128XtsDecryptUpdate(sce_aes_handle_t * handle,
                                        uint8_t          * cipher,
                                        uint8_t          * plain,
                                        uint32_t           text_bitlen);
fsp_err_t HW_SCE_Aes128XtsDecryptFinal(sce_aes_handle_t * handle,
                                       uint8_t          * cipher,
                                       uint8_t          * plain,
                                       uint32_t           text_bitlen);
fsp_err_t HW_SCE_Aes256XtsEncryptInit(sce_aes_handle_t * handle, sce_aes_key_index_t * key_index, uint8_t * ivec);
fsp_err_t HW_SCE_Aes256XtsEncryptUpdate(sce_aes_handle_t * handle,
                                        uint8_t          * plain,
                                        uint8_t          * cipher,
                                        uint32_t           text_bitlen);
fsp_err_t HW_SCE_Aes256XtsEncryptFinal(sce_aes_handle_t * handle,
                                       uint8_t          * plain,
                                       uint8_t          * cipher,
                                       uint32_t           text_bitlen);
fsp_err_t HW_SCE_Aes256XtsDecryptInit(sce_aes_handle_t * handle, sce_aes_key_index_t * key_index, uint8_t * ivec);
fsp_err_t HW_SCE_Aes256XtsDecryptUpdate(sce_aes_handle_t * handle,
                                        uint8_t          * cipher,
                                        uint8_t          * plain,
                                        uint32_t           text_bitlen);
fsp_err_t HW_SCE_Aes256XtsDecryptFinal(sce_aes_handle_t * handle,
                                       uint8_t          * cipher,
                                       uint8_t          * plain,
                                       uint32_t           text_bitlen);

fsp_err_t HW_SCE_Aes128GcmEncryptInit(sce_gcm_handle_t    * handle,
                                      sce_aes_key_index_t * key_index,
                                      uint8_t             * ivec,
                                      uint32_t              ivec_len);
fsp_err_t HW_SCE_Aes128GcmEncryptUpdate(sce_gcm_handle_t * handle,
                                        uint8_t          * plain,
                                        uint8_t          * cipher,
                                        uint32_t           plain_data_len,
                                        uint8_t          * aad,
                                        uint32_t           aad_len);
fsp_err_t HW_SCE_Aes128GcmEncryptFinal(sce_gcm_handle_t * handle,
                                       uint8_t          * cipher,
                                       uint32_t         * cipher_data_len,
                                       uint8_t          * atag);
fsp_err_t HW_SCE_Aes128GcmDecryptInit(sce_gcm_handle_t    * handle,
                                      sce_aes_key_index_t * key_index,
                                      uint8_t             * ivec,
                                      uint32_t              ivec_len);
fsp_err_t HW_SCE_Aes128GcmDecryptUpdate(sce_gcm_handle_t * handle,
                                        uint8_t          * cipher,
                                        uint8_t          * plain,
                                        uint32_t           cipher_data_len,
                                        uint8_t          * aad,
                                        uint32_t           aad_len);
fsp_err_t HW_SCE_Aes128GcmDecryptFinal(sce_gcm_handle_t * handle,
                                       uint8_t          * plain,
                                       uint32_t         * plain_data_len,
                                       uint8_t          * atag,
                                       uint32_t           atag_len);

fsp_err_t HW_SCE_Aes192GcmEncryptInit(sce_gcm_handle_t    * handle,
                                      sce_aes_key_index_t * key_index,
                                      uint8_t             * ivec,
                                      uint32_t              ivec_len);
fsp_err_t HW_SCE_Aes192GcmEncryptUpdate(sce_gcm_handle_t * handle,
                                        uint8_t          * plain,
                                        uint8_t          * cipher,
                                        uint32_t           plain_data_len,
                                        uint8_t          * aad,
                                        uint32_t           aad_len);
fsp_err_t HW_SCE_Aes192GcmEncryptFinal(sce_gcm_handle_t * handle,
                                       uint8_t          * cipher,
                                       uint32_t         * cipher_data_len,
                                       uint8_t          * atag);
fsp_err_t HW_SCE_Aes192GcmDecryptInit(sce_gcm_handle_t    * handle,
                                      sce_aes_key_index_t * key_index,
                                      uint8_t             * ivec,
                                      uint32_t              ivec_len);
fsp_err_t HW_SCE_Aes192GcmDecryptUpdate(sce_gcm_handle_t * handle,
                                        uint8_t          * cipher,
                                        uint8_t          * plain,
                                        uint32_t           cipher_data_len,
                                        uint8_t          * aad,
                                        uint32_t           aad_len);
fsp_err_t HW_SCE_Aes192GcmDecryptFinal(sce_gcm_handle_t * handle,
                                       uint8_t          * plain,
                                       uint32_t         * plain_data_len,
                                       uint8_t          * atag,
                                       uint32_t           atag_len);

fsp_err_t HW_SCE_Aes256GcmEncryptInit(sce_gcm_handle_t    * handle,
                                      sce_aes_key_index_t * key_index,
                                      uint8_t             * ivec,
                                      uint32_t              ivec_len);
fsp_err_t HW_SCE_Aes256GcmEncryptUpdate(sce_gcm_handle_t * handle,
                                        uint8_t          * plain,
                                        uint8_t          * cipher,
                                        uint32_t           plain_data_len,
                                        uint8_t          * aad,
                                        uint32_t           aad_len);
fsp_err_t HW_SCE_Aes256GcmEncryptFinal(sce_gcm_handle_t * handle,
                                       uint8_t          * cipher,
                                       uint32_t         * cipher_data_len,
                                       uint8_t          * atag);
fsp_err_t HW_SCE_Aes256GcmDecryptInit(sce_gcm_handle_t    * handle,
                                      sce_aes_key_index_t * key_index,
                                      uint8_t             * ivec,
                                      uint32_t              ivec_len);
fsp_err_t HW_SCE_Aes256GcmDecryptUpdate(sce_gcm_handle_t * handle,
                                        uint8_t          * cipher,
                                        uint8_t          * plain,
                                        uint32_t           cipher_data_len,
                                        uint8_t          * aad,
                                        uint32_t           aad_len);
fsp_err_t HW_SCE_Aes256GcmDecryptFinal(sce_gcm_handle_t * handle,
                                       uint8_t          * plain,
                                       uint32_t         * plain_data_len,
                                       uint8_t          * atag,
                                       uint32_t           atag_len);

fsp_err_t HW_SCE_Aes128CcmEncryptInit(sce_ccm_handle_t    * handle,
                                      sce_aes_key_index_t * key_index,
                                      uint8_t             * nonce,
                                      uint32_t              nonce_len,
                                      uint8_t             * adata,
                                      uint8_t               a_len,
                                      uint32_t              payload_len,
                                      uint32_t              mac_len);
fsp_err_t HW_SCE_Aes128CcmEncryptUpdate(sce_ccm_handle_t * handle,
                                        uint8_t          * plain,
                                        uint8_t          * cipher,
                                        uint32_t           plain_length);
fsp_err_t HW_SCE_Aes128CcmEncryptFinal(sce_ccm_handle_t * handle,
                                       uint8_t          * cipher,
                                       uint32_t         * cipher_length,
                                       uint8_t          * mac,
                                       uint32_t           mac_length);
fsp_err_t HW_SCE_Aes128CcmDecryptInit(sce_ccm_handle_t    * handle,
                                      sce_aes_key_index_t * key_index,
                                      uint8_t             * nonce,
                                      uint32_t              nonce_len,
                                      uint8_t             * adata,
                                      uint8_t               a_len,
                                      uint32_t              payload_len,
                                      uint32_t              mac_len);
fsp_err_t HW_SCE_Aes128CcmDecryptUpdate(sce_ccm_handle_t * handle,
                                        uint8_t          * cipher,
                                        uint8_t          * plain,
                                        uint32_t           cipher_length);
fsp_err_t HW_SCE_Aes128CcmDecryptFinal(sce_ccm_handle_t * handle,
                                       uint8_t          * plain,
                                       uint32_t         * plain_length,
                                       uint8_t          * mac,
                                       uint32_t           mac_length);

fsp_err_t HW_SCE_Aes192CcmEncryptInit(sce_ccm_handle_t    * handle,
                                      sce_aes_key_index_t * key_index,
                                      uint8_t             * nonce,
                                      uint32_t              nonce_len,
                                      uint8_t             * adata,
                                      uint8_t               a_len,
                                      uint32_t              payload_len,
                                      uint32_t              mac_len);
fsp_err_t HW_SCE_Aes192CcmEncryptUpdate(sce_ccm_handle_t * handle,
                                        uint8_t          * plain,
                                        uint8_t          * cipher,
                                        uint32_t           plain_length);
fsp_err_t HW_SCE_Aes192CcmEncryptFinal(sce_ccm_handle_t * handle,
                                       uint8_t          * cipher,
                                       uint32_t         * cipher_length,
                                       uint8_t          * mac,
                                       uint32_t           mac_length);
fsp_err_t HW_SCE_Aes192CcmDecryptInit(sce_ccm_handle_t    * handle,
                                      sce_aes_key_index_t * key_index,
                                      uint8_t             * nonce,
                                      uint32_t              nonce_len,
                                      uint8_t             * adata,
                                      uint8_t               a_len,
                                      uint32_t              payload_len,
                                      uint32_t              mac_len);
fsp_err_t HW_SCE_Aes192CcmDecryptUpdate(sce_ccm_handle_t * handle,
                                        uint8_t          * cipher,
                                        uint8_t          * plain,
                                        uint32_t           cipher_length);
fsp_err_t HW_SCE_Aes192CcmDecryptFinal(sce_ccm_handle_t * handle,
                                       uint8_t          * plain,
                                       uint32_t         * plain_length,
                                       uint8_t          * mac,
                                       uint32_t           mac_length);

fsp_err_t HW_SCE_Aes256CcmEncryptInit(sce_ccm_handle_t    * handle,
                                      sce_aes_key_index_t * key_index,
                                      uint8_t             * nonce,
                                      uint32_t              nonce_len,
                                      uint8_t             * adata,
                                      uint8_t               a_len,
                                      uint32_t              payload_len,
                                      uint32_t              mac_len);
fsp_err_t HW_SCE_Aes256CcmEncryptUpdate(sce_ccm_handle_t * handle,
                                        uint8_t          * plain,
                                        uint8_t          * cipher,
                                        uint32_t           plain_length);
fsp_err_t HW_SCE_Aes256CcmEncryptFinal(sce_ccm_handle_t * handle,
                                       uint8_t          * cipher,
                                       uint32_t         * cipher_length,
                                       uint8_t          * mac,
                                       uint32_t           mac_length);
fsp_err_t HW_SCE_Aes256CcmDecryptInit(sce_ccm_handle_t    * handle,
                                      sce_aes_key_index_t * key_index,
                                      uint8_t             * nonce,
                                      uint32_t              nonce_len,
                                      uint8_t             * adata,
                                      uint8_t               a_len,
                                      uint32_t              payload_len,
                                      uint32_t              mac_len);
fsp_err_t HW_SCE_Aes256CcmDecryptUpdate(sce_ccm_handle_t * handle,
                                        uint8_t          * cipher,
                                        uint8_t          * plain,
                                        uint32_t           cipher_length);
fsp_err_t HW_SCE_Aes256CcmDecryptFinal(sce_ccm_handle_t * handle,
                                       uint8_t          * plain,
                                       uint32_t         * plain_length,
                                       uint8_t          * mac,
                                       uint32_t           mac_length);

fsp_err_t HW_SCE_Aes128CmacGenerateInit(sce_cmac_handle_t * handle, sce_aes_key_index_t * key_index);
fsp_err_t HW_SCE_Aes128CmacGenerateUpdate(sce_cmac_handle_t * handle, uint8_t * message, uint32_t message_length);
fsp_err_t HW_SCE_Aes128CmacGenerateFinal(sce_cmac_handle_t * handle, uint8_t * mac);
fsp_err_t HW_SCE_Aes128CmacVerifyInit(sce_cmac_handle_t * handle, sce_aes_key_index_t * key_index);
fsp_err_t HW_SCE_Aes128CmacVerifyUpdate(sce_cmac_handle_t * handle, uint8_t * message, uint32_t message_length);
fsp_err_t HW_SCE_Aes128CmacVerifyFinal(sce_cmac_handle_t * handle, uint8_t * mac, uint32_t mac_length);
fsp_err_t HW_SCE_Aes256CmacGenerateInit(sce_cmac_handle_t * handle, sce_aes_key_index_t * key_index);
fsp_err_t HW_SCE_Aes256CmacGenerateUpdate(sce_cmac_handle_t * handle, uint8_t * message, uint32_t message_length);
fsp_err_t HW_SCE_Aes256CmacGenerateFinal(sce_cmac_handle_t * handle, uint8_t * mac);
fsp_err_t HW_SCE_Aes256CmacVerifyInit(sce_cmac_handle_t * handle, sce_aes_key_index_t * key_index);
fsp_err_t HW_SCE_Aes256CmacVerifyUpdate(sce_cmac_handle_t * handle, uint8_t * message, uint32_t message_length);
fsp_err_t HW_SCE_Aes256CmacVerifyFinal(sce_cmac_handle_t * handle, uint8_t * mac, uint32_t mac_length);

fsp_err_t HW_SCE_TdesEcbEncryptInit(sce_tdes_handle_t * handle, sce_tdes_key_index_t * key_index);
fsp_err_t HW_SCE_TdesEcbEncryptUpdate(sce_tdes_handle_t * handle,
                                      uint8_t           * plain,
                                      uint8_t           * cipher,
                                      uint32_t            plain_length);
fsp_err_t HW_SCE_TdesEcbEncryptFinal(sce_tdes_handle_t * handle, uint8_t * cipher, uint32_t * cipher_length);
fsp_err_t HW_SCE_TdesEcbDecryptInit(sce_tdes_handle_t * handle, sce_tdes_key_index_t * key_index);
fsp_err_t HW_SCE_TdesEcbDecryptUpdate(sce_tdes_handle_t * handle,
                                      uint8_t           * cipher,
                                      uint8_t           * plain,
                                      uint32_t            cipher_length);
fsp_err_t HW_SCE_TdesEcbDecryptFinal(sce_tdes_handle_t * handle, uint8_t * plain, uint32_t * plain_length);
fsp_err_t HW_SCE_TdesCbcEncryptInit(sce_tdes_handle_t * handle, sce_tdes_key_index_t * key_index, uint8_t * ivec);
fsp_err_t HW_SCE_TdesCbcEncryptUpdate(sce_tdes_handle_t * handle,
                                      uint8_t           * plain,
                                      uint8_t           * cipher,
                                      uint32_t            plain_length);
fsp_err_t HW_SCE_TdesCbcEncryptFinal(sce_tdes_handle_t * handle, uint8_t * cipher, uint32_t * cipher_length);
fsp_err_t HW_SCE_TdesCbcDecryptInit(sce_tdes_handle_t * handle, sce_tdes_key_index_t * key_index, uint8_t * ivec);
fsp_err_t HW_SCE_TdesCbcDecryptUpdate(sce_tdes_handle_t * handle,
                                      uint8_t           * cipher,
                                      uint8_t           * plain,
                                      uint32_t            cipher_length);
fsp_err_t HW_SCE_TdesCbcDecryptFinal(sce_tdes_handle_t * handle, uint8_t * plain, uint32_t * plain_length);

fsp_err_t HW_SCE_Md5Init(sce_sha_md5_handle_t * handle);
fsp_err_t HW_SCE_Md5Update(sce_sha_md5_handle_t * handle, uint8_t * message, uint32_t message_length);
fsp_err_t HW_SCE_Md5Final(sce_sha_md5_handle_t * handle, uint8_t * digest, uint32_t * digest_length);

fsp_err_t HW_SCE_Sha1Init(sce_sha_md5_handle_t * handle);
fsp_err_t HW_SCE_Sha1Update(sce_sha_md5_handle_t * handle, uint8_t * message, uint32_t message_length);
fsp_err_t HW_SCE_Sha1Final(sce_sha_md5_handle_t * handle, uint8_t * digest, uint32_t * digest_length);
fsp_err_t HW_SCE_Sha256Init(sce_sha_md5_handle_t * handle);
fsp_err_t HW_SCE_Sha256Update(sce_sha_md5_handle_t * handle, uint8_t * message, uint32_t message_length);
fsp_err_t HW_SCE_Sha256Final(sce_sha_md5_handle_t * handle, uint8_t * digest, uint32_t * digest_length);

fsp_err_t HW_SCE_Sha1HmacGenerateInit(sce_hmac_sha_handle_t * handle, sce_hmac_sha_key_index_t * key_index);
fsp_err_t HW_SCE_Sha1HmacGenerateUpdate(sce_hmac_sha_handle_t * handle, uint8_t * message, uint32_t message_length);
fsp_err_t HW_SCE_Sha1HmacGenerateFinal(sce_hmac_sha_handle_t * handle, uint8_t * mac);
fsp_err_t HW_SCE_Sha256HmacGenerateInit(sce_hmac_sha_handle_t * handle, sce_hmac_sha_key_index_t * key_index);
fsp_err_t HW_SCE_Sha256HmacGenerateUpdate(sce_hmac_sha_handle_t * handle, uint8_t * message, uint32_t message_length);
fsp_err_t HW_SCE_Sha256HmacGenerateFinal(sce_hmac_sha_handle_t * handle, uint8_t * mac);
fsp_err_t HW_SCE_Sha1HmacVerifyInit(sce_hmac_sha_handle_t * handle, sce_hmac_sha_key_index_t * key_index);
fsp_err_t HW_SCE_Sha1HmacVerifyUpdate(sce_hmac_sha_handle_t * handle, uint8_t * message, uint32_t message_length);
fsp_err_t HW_SCE_Sha1HmacVerifyFinal(sce_hmac_sha_handle_t * handle, uint8_t * mac, uint32_t mac_length);
fsp_err_t HW_SCE_Sha256HmacVerifyInit(sce_hmac_sha_handle_t * handle, sce_hmac_sha_key_index_t * key_index);
fsp_err_t HW_SCE_Sha256HmacVerifyUpdate(sce_hmac_sha_handle_t * handle, uint8_t * message, uint32_t message_length);
fsp_err_t HW_SCE_Sha256HmacVerifyFinal(sce_hmac_sha_handle_t * handle, uint8_t * mac, uint32_t mac_length);

fsp_err_t HW_SCE_RsassaPkcs1024SignatureGenerate(sce_rsa_byte_data_t             * message_hash,
                                                 sce_rsa_byte_data_t             * signature,
                                                 sce_rsa1024_private_key_index_t * key_index,
                                                 uint8_t                           hash_type);
fsp_err_t HW_SCE_RsassaPkcs1024SignatureVerification(sce_rsa_byte_data_t            * signature,
                                                     sce_rsa_byte_data_t            * message_hash,
                                                     sce_rsa1024_public_key_index_t * key_index,
                                                     uint8_t                          hash_type);
fsp_err_t HW_SCE_RsassaPkcs2048SignatureGenerate(sce_rsa_byte_data_t             * message_hash,
                                                 sce_rsa_byte_data_t             * signature,
                                                 sce_rsa2048_private_key_index_t * key_index,
                                                 uint8_t                           hash_type);
fsp_err_t HW_SCE_RsassaPkcs2048SignatureVerification(sce_rsa_byte_data_t            * signature,
                                                     sce_rsa_byte_data_t            * message_hash,
                                                     sce_rsa2048_public_key_index_t * key_index,
                                                     uint8_t                          hash_type);
fsp_err_t HW_SCE_RsassaPkcs3072SignatureGenerate(sce_rsa_byte_data_t             * message_hash,
                                                 sce_rsa_byte_data_t             * signature,
                                                 sce_rsa3072_private_key_index_t * key_index,
                                                 uint8_t                           hash_type);
fsp_err_t HW_SCE_RsassaPkcs3072SignatureVerification(sce_rsa_byte_data_t            * signature,
                                                     sce_rsa_byte_data_t            * message_hash,
                                                     sce_rsa3072_public_key_index_t * key_index,
                                                     uint8_t                          hash_type);
fsp_err_t HW_SCE_RsassaPkcs4096SignatureGenerate(sce_rsa_byte_data_t             * message_hash,
                                                 sce_rsa_byte_data_t             * signature,
                                                 sce_rsa4096_private_key_index_t * key_index,
                                                 uint8_t                           hash_type);
fsp_err_t HW_SCE_RsassaPkcs4096SignatureVerification(sce_rsa_byte_data_t            * signature,
                                                     sce_rsa_byte_data_t            * message_hash,
                                                     sce_rsa4096_public_key_index_t * key_index,
                                                     uint8_t                          hash_type);

fsp_err_t HW_SCE_RsaesPkcs1024Encrypt(sce_rsa_byte_data_t            * plain,
                                      sce_rsa_byte_data_t            * cipher,
                                      sce_rsa1024_public_key_index_t * key_index);
fsp_err_t HW_SCE_RsaesPkcs1024Decrypt(sce_rsa_byte_data_t             * cipher,
                                      sce_rsa_byte_data_t             * plain,
                                      sce_rsa1024_private_key_index_t * key_index);
fsp_err_t HW_SCE_RsaesPkcs2048Encrypt(sce_rsa_byte_data_t            * plain,
                                      sce_rsa_byte_data_t            * cipher,
                                      sce_rsa2048_public_key_index_t * key_index);
fsp_err_t HW_SCE_RsaesPkcs2048Decrypt(sce_rsa_byte_data_t             * cipher,
                                      sce_rsa_byte_data_t             * plain,
                                      sce_rsa2048_private_key_index_t * key_index);
fsp_err_t HW_SCE_RsaesPkcs3072Encrypt(sce_rsa_byte_data_t            * plain,
                                      sce_rsa_byte_data_t            * cipher,
                                      sce_rsa3072_public_key_index_t * key_index);
fsp_err_t HW_SCE_RsaesPkcs3072Decrypt(sce_rsa_byte_data_t             * cipher,
                                      sce_rsa_byte_data_t             * plain,
                                      sce_rsa3072_private_key_index_t * key_index);
fsp_err_t HW_SCE_RsaesPkcs4096Encrypt(sce_rsa_byte_data_t            * plain,
                                      sce_rsa_byte_data_t            * cipher,
                                      sce_rsa4096_public_key_index_t * key_index);
fsp_err_t HW_SCE_RsaesPkcs4096Decrypt(sce_rsa_byte_data_t             * cipher,
                                      sce_rsa_byte_data_t             * plain,
                                      sce_rsa4096_private_key_index_t * key_index);

fsp_err_t HW_SCE_TlsRootCertificateVerification(uint32_t   public_key_type,
                                                uint8_t  * certificate,
                                                uint32_t   certificate_length,
                                                uint32_t   public_key_n_start_position,
                                                uint32_t   public_key_n_end_position,
                                                uint32_t   public_key_e_start_position,
                                                uint32_t   public_key_e_end_position,
                                                uint8_t  * signature,
                                                uint32_t * encrypted_root_public_key);
fsp_err_t HW_SCE_TlsCertificateVerification(uint32_t   public_key_type,
                                            uint32_t * encrypted_input_public_key,
                                            uint8_t  * certificate,
                                            uint32_t   certificate_length,
                                            uint8_t  * signature,
                                            uint32_t   public_key_n_start_position,
                                            uint32_t   public_key_n_end_position,
                                            uint32_t   public_key_e_start_position,
                                            uint32_t   public_key_e_end_position,
                                            uint32_t * encrypted_output_public_key);
fsp_err_t HW_SCE_TlsGeneratePreMasterSecret(uint32_t * sce_pre_master_secret);
fsp_err_t HW_SCE_TlsGenerateMasterSecret(uint32_t   select_cipher_suite,
                                         uint32_t * sce_pre_master_secret,
                                         uint8_t  * client_random,
                                         uint8_t  * server_random,
                                         uint32_t * sce_master_secret);
fsp_err_t HW_SCE_TlsEncryptPreMasterSecretWithRsa2048PublicKey(uint32_t * encrypted_public_key,
                                                               uint32_t * sce_pre_master_secret,
                                                               uint8_t  * encrypted_pre_master_secret);
fsp_err_t HW_SCE_TlsGenerateSessionKey(uint32_t                   select_cipher_suite,
                                       uint32_t                 * sce_master_secret,
                                       uint8_t                  * client_random,
                                       uint8_t                  * server_random,
                                       uint8_t                  * nonce_explicit,
                                       sce_hmac_sha_key_index_t * client_mac_key_index,
                                       sce_hmac_sha_key_index_t * server_mac_key_index,
                                       sce_aes_key_index_t      * client_crypto_key_index,
                                       sce_aes_key_index_t      * server_crypto_key_index,
                                       uint8_t                  * client_iv,
                                       uint8_t                  * server_iv);
fsp_err_t HW_SCE_TlsGenerateVerifyData(uint32_t   select_verify_data,
                                       uint32_t * sce_master_secret,
                                       uint8_t  * hand_shake_hash,
                                       uint8_t  * verify_data);
fsp_err_t HW_SCE_TlsGeneratePreMasterSecretWithEccP256Key(uint32_t                     * encrypted_public_key,
                                                          sce_tls_p256_ecc_key_index_t * tls_p256_ecc_key_index,
                                                          uint32_t                     * sce_pre_master_secret);
fsp_err_t HW_SCE_TlsServersEphemeralEcdhPublicKeyRetrieves(uint32_t   public_key_type,
                                                           uint8_t  * client_random,
                                                           uint8_t  * server_random,
                                                           uint8_t  * server_ephemeral_ecdh_public_key,
                                                           uint8_t  * server_key_exchange_signature,
                                                           uint32_t * encrypted_public_key,
                                                           uint32_t * encrypted_ephemeral_ecdh_public_key);

fsp_err_t HW_SCE_EcdsaP192SignatureGenerate(sce_ecdsa_byte_data_t       * message_hash,
                                            sce_ecdsa_byte_data_t       * signature,
                                            sce_ecc_private_key_index_t * key_index);
fsp_err_t HW_SCE_EcdsaP224SignatureGenerate(uint32_t                    * indata_curvetype,
                                            sce_ecdsa_byte_data_t       * message_hash,
                                            sce_ecdsa_byte_data_t       * signature,
                                            sce_ecc_private_key_index_t * key_index);
fsp_err_t HW_SCE_EcdsaP256SignatureGenerate(uint32_t                    * indata_curvetype,
                                            sce_ecdsa_byte_data_t       * message_hash,
                                            sce_ecdsa_byte_data_t       * signature,
                                            sce_ecc_private_key_index_t * key_index);
fsp_err_t HW_SCE_EcdsaP384SignatureGenerate(uint32_t                    * indata_curvetype,
                                            sce_ecdsa_byte_data_t       * message_hash,
                                            sce_ecdsa_byte_data_t       * signature,
                                            sce_ecc_private_key_index_t * key_index);
fsp_err_t HW_SCE_EcdsaP192SignatureVerification(sce_ecdsa_byte_data_t      * signature,
                                                sce_ecdsa_byte_data_t      * message_hash,
                                                sce_ecc_public_key_index_t * key_index);
fsp_err_t HW_SCE_EcdsaP224SignatureVerification(uint32_t                   * indata_curvetype,
                                                sce_ecdsa_byte_data_t      * signature,
                                                sce_ecdsa_byte_data_t      * message_hash,
                                                sce_ecc_public_key_index_t * key_index);
fsp_err_t HW_SCE_EcdsaP256SignatureVerification(uint32_t                   * indata_curvetype,
                                                sce_ecdsa_byte_data_t      * signature,
                                                sce_ecdsa_byte_data_t      * message_hash,
                                                sce_ecc_public_key_index_t * key_index);
fsp_err_t HW_SCE_EcdsaP384SignatureVerification(uint32_t                   * indata_curvetype,
                                                sce_ecdsa_byte_data_t      * signature,
                                                sce_ecdsa_byte_data_t      * message_hash,
                                                sce_ecc_public_key_index_t * key_index);

fsp_err_t HW_SCE_RSA_IF_HASH(uint8_t * p_mes, uint8_t * p_hash, uint32_t mes_len, uint8_t hash_type);

fsp_err_t HW_SCE_EcdhInit(sce_ecdh_handle_t * handle, uint32_t key_type, uint32_t use_key_id);
fsp_err_t HW_SCE_EcdhReadPublicKey(sce_ecdh_handle_t          * handle,
                                   sce_ecc_public_key_index_t * public_key_index,
                                   uint8_t                    * public_key_data,
                                   sce_ecdsa_byte_data_t      * signature,
                                   sce_ecc_public_key_index_t * key_index);
fsp_err_t HW_SCE_EcdhMakePublicKey(sce_ecdh_handle_t           * handle,
                                   sce_ecc_public_key_index_t  * public_key_index,
                                   sce_ecc_private_key_index_t * private_key_index,
                                   uint8_t                     * public_key,
                                   sce_ecdsa_byte_data_t       * signature,
                                   sce_ecc_private_key_index_t * key_index);
fsp_err_t HW_SCE_EcdhCalculateSharedSecretIndex(sce_ecdh_handle_t           * handle,
                                                sce_ecc_public_key_index_t  * public_key_index,
                                                sce_ecc_private_key_index_t * private_key_index,
                                                sce_ecdh_key_index_t        * shared_secret_index);
fsp_err_t HW_SCE_EcdhKeyDerivation(sce_ecdh_handle_t    * handle,
                                   sce_ecdh_key_index_t * shared_secret_index,
                                   uint32_t               algorithm_id,
                                   uint8_t              * other_info,
                                   uint32_t               other_info_length,
                                   sce_aes_key_index_t  * key_index);

fsp_err_t HW_SCE_Aes128KeyWrap(sce_aes_key_index_t * wrap_key_index,
                               uint32_t              target_key_type,
                               sce_aes_key_index_t * target_key_index,
                               uint32_t            * wrapped_key);
fsp_err_t HW_SCE_Aes256KeyWrap(sce_aes_key_index_t * wrap_key_index,
                               uint32_t              target_key_type,
                               sce_aes_key_index_t * target_key_index,
                               uint32_t            * wrapped_key);
fsp_err_t HW_SCE_Aes128KeyUnwrap(sce_aes_key_index_t * wrap_key_index,
                                 uint32_t              target_key_type,
                                 uint32_t            * wrapped_key,
                                 sce_aes_key_index_t * target_key_index);
fsp_err_t HW_SCE_Aes256KeyUnwrap(sce_aes_key_index_t * wrap_key_index,
                                 uint32_t              target_key_type,
                                 uint32_t            * wrapped_key,
                                 sce_aes_key_index_t * target_key_index);

fsp_err_t HW_SCE_QSPIC_DOTFKeyLoad(uint32_t InData_KeyMode[], const uint32_t InData_KeyIndex[], const uint32_t InData_Key[]);

 #if (SCE_CFG_DTC_ENABLE) || (SCE_CFG_DMA_ENABLE)
fsp_err_t hw_sce_read_configure (volatile uint32_t * src, uint32_t * dest, uint16_t const word_num);
fsp_err_t hw_sce_write_configure(const uint32_t * src, volatile uint32_t * dest, uint16_t const word_num);
fsp_err_t hw_sce_read_start (void);
fsp_err_t hw_sce_write_start(void);
void hw_sce_read_wait  (void);
void hw_sce_write_wait (void);
 #endif

 #if (SCE_CFG_DTC_ENABLE) || (SCE_CFG_DMA_ENABLE)
void                    sce_chain_set_callback(sce_chain_callback_t p_callback);
fsp_err_t               sce_chain_start(sce_chain_mode_t mode, const uint32_t * src, volatile uint32_t * reg, uint32_t * dest, uint64_t total_words, uint16_t chunk_words);
void                    sce_chain_wait_transfer_end(void);
bool                    sce_chain_check_transfer_end(void);
 #else
static inline void      sce_chain_wait_transfer_end(void)  { /* do-nothing */ }
static inline bool      sce_chain_check_transfer_end(void) { return true;}
 #endif
#endif                                 /* R_SCE_IF_HEADER_FILE */
