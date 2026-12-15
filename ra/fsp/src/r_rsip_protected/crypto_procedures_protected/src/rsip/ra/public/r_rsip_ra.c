/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/
#include "r_rsip_public.h"
#include "r_rsip_primitive.h"
#include "r_rsip_wrapper.h"
#if RSIP_CFG_FW_UPDATE_ENABLE
 #include "r_sb_api.h"
#endif
#if BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED
#include "r_rsip_api.h"
#include "r_rsip.h"
#include "r_rsip_hal.h"
#endif

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Private function prototypes
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Private global variables
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Global variables
 **********************************************************************************************************************/

/*******************************************************************************************************************//**
 * @cond
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

/*******************************************************************************************************************//**
 * Verifies a Manifest signature and outputs the MAC of image and code certificate.
 * The hash algorithm only supports HMAC-SHA256.
 * The signature algorithm only supports ECDSA secp256r1.
 *
 * @par State transition
 * This API can only be executed in **STATE_MAIN**, and does not cause any state transitions.
 *
 * @note If this API returns FSP_ERR_SB_LOWER_IMAGE_VERSION or FSP_ERR_SB_CRYPTO_AUTH_FAIL, RSIP stops working.
 *       In this case, RSIP can be resumed by executing R_RSIP_Close() and R_RSIP_Open() in that order.
 *
 * @param[in,out] p_ctrl               Pointer to control block.
 * @param[in]     p_key_cert           Pointer to key certificate.
 * @param[in]     key_cert_max_length  Maximum length of key certificate.
 * @param[in]     p_code_cert          Pointer to key code certificate.
 * @param[in]     code_cert_max_length Maximum length of code certificate.
 * @param[out]    p_mac                Pointer to output MAC.
 *                                     It is output in TLV format and consists of a 4-byte Type-Length and a 32-byte Value.
 *
 * @retval FSP_SUCCESS                             Normal termination.
 * @retval FSP_ERR_ASSERTION                       A required parameter is NULL.
 * @retval FSP_ERR_NOT_OPEN                        Module is not open.
 * @retval FSP_ERR_INVALID_STATE                   Internal state is illegal.
 *
 * @retval FSP_ERR_SB_INTERNAL_FAIL                An internal failure.
 * @retval FSP_ERR_SB_INVALID_ARG                  An invalid argument was entered.
 * @retval FSP_ERR_SB_UNSUPPORTED_FUNCTION         Unsupported function executed.
 * @retval FSP_ERR_SB_INVALID_ALIGNMENT            Data entered with incorrect alignment.
 * @retval FSP_ERR_SB_SAME_IMAGE_VERSION           An image of the same version as the current version is input.
 *                                                 (verification completed successfully)
 * @retval FSP_ERR_SB_LOWER_IMAGE_VERSION          Image version lower than the current image version is installed.
 * @retval FSP_ERR_SB_MANI_INVALID_MAGIC           An invalid magic number is set.
 * @retval FSP_ERR_SB_MANI_UNSUPPORTED_VERSION     Unsupported version is set.
 * @retval FSP_ERR_SB_MANI_OUT_OF_RANGE_LEN        Out of range TLV Length is set.
 * @retval FSP_ERR_SB_MANI_TLV_FIELD_ERR           Missing required TLV field.
 * @retval FSP_ERR_SB_MANI_TLV_INVALID_LEN         The length exceeding the end of the manifest is specified
 *                                                 in length of the TLV field.
 * @retval FSP_ERR_SB_MANI_INVALID_IMAGE_LEN       An invalid image length is set.
 * @retval FSP_ERR_SB_MANI_MISMATCH_SIGN_ALGORITHM There is a wrong combination of signature algorithms.
 * @retval FSP_ERR_SB_MANI_UNSUPPORTED_ALGORITHM   An algorithm was specified that the manifest does not support.
 * @retval FSP_ERR_SB_CRYPTO_FAIL                  Cryptographic processing failure.
 * @retval FSP_ERR_SB_CRYPTO_AUTH_FAIL             Verification failed.
 * @retval FSP_ERR_SB_CRYPTO_PARAM_ERR             Parameter error.
 * @retval FSP_ERR_SB_CRYPTO_RESOURCE_CONFLICT     CryptoIP is in use.
 * @retval FSP_ERR_UNSUPPORTED                     This API is not supported on this device.
 **********************************************************************************************************************/
fsp_err_t R_RSIP_FSBL_OEM_BL_Digest_Generate (rsip_ctrl_t * const   p_ctrl,
                                              uint8_t const * const p_key_cert,
                                              uint32_t const        key_cert_max_length,
                                              uint8_t const * const p_code_cert,
                                              uint32_t const        code_cert_max_length,
                                              uint32_t * const      p_mac)
{
    fsp_err_t err = FSP_ERR_CRYPTO_RSIP_FATAL;

#if RSIP_CFG_FW_UPDATE_ENABLE
    rsip_instance_ctrl_t * p_instance_ctrl = (rsip_instance_ctrl_t *) p_ctrl;

 #if RSIP_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(p_instance_ctrl);
    FSP_ASSERT(p_mac);
    FSP_ERROR_RETURN(RSIP_OPEN == p_instance_ctrl->open, FSP_ERR_NOT_OPEN);
 #endif

    /* Check state */
    FSP_ERROR_RETURN(RSIP_STATE_MAIN == p_instance_ctrl->state, FSP_ERR_INVALID_STATE);

    /* Call SB-Lib function */
    sb_ret_t sb_ret = R_SB_CheckIntegrity(p_key_cert,
                                          key_cert_max_length,
                                          p_code_cert,
                                          code_cert_max_length,
                                          SB_MAC_TYPE_HMAC_SHA2_256,
                                          p_mac);

    /* Check error */
    switch (sb_ret)
    {
        case SB_RET_SUCCESS:
        {
            err = FSP_SUCCESS;
            break;
        }

        case SB_RET_ERR_INTERNAL_FAIL:
        {
            err = (fsp_err_t) FSP_ERR_SB_INTERNAL_FAIL;
            break;
        }

        case SB_RET_ERR_INVALID_ARG:
        {
            err = (fsp_err_t) FSP_ERR_SB_INVALID_ARG;
            break;
        }

        case SB_RET_ERR_UNSUPPORTED_FUNCTION:
        {
            err = (fsp_err_t) FSP_ERR_SB_UNSUPPORTED_FUNCTION;
            break;
        }

        case SB_RET_ERR_INVALID_ALIGNMENT:
        {
            err = (fsp_err_t) FSP_ERR_SB_INVALID_ALIGNMENT;
            break;
        }

        case SB_RET_SAME_IMAGE_VERSION:
        {
            err = (fsp_err_t) FSP_ERR_SB_SAME_IMAGE_VERSION;
            break;
        }

        case SB_RET_ERR_LOWER_IMAGE_VERSION:
        {
            err = (fsp_err_t) FSP_ERR_SB_LOWER_IMAGE_VERSION;
            break;
        }

        case SB_RET_ERR_MANI_INVALID_MAGIC:
        {
            err = (fsp_err_t) FSP_ERR_SB_MANI_INVALID_MAGIC;
            break;
        }

        case SB_RET_ERR_MANI_UNSUPPORTED_VERSION:
        {
            err = (fsp_err_t) FSP_ERR_SB_MANI_UNSUPPORTED_VERSION;
            break;
        }

        case SB_RET_ERR_MANI_OUT_OF_RANGE_LEN:
        {
            err = (fsp_err_t) FSP_ERR_SB_MANI_OUT_OF_RANGE_LEN;
            break;
        }

        case SB_RET_ERR_MANI_TLV_FIELD_ERR:
        {
            err = (fsp_err_t) FSP_ERR_SB_MANI_TLV_FIELD_ERR;
            break;
        }

        case SB_RET_ERR_MANI_TLV_INVALID_LEN:
        {
            err = (fsp_err_t) FSP_ERR_SB_MANI_TLV_INVALID_LEN;
            break;
        }

        case SB_RET_ERR_MANI_INVALID_IMAGE_LEN:
        {
            err = (fsp_err_t) FSP_ERR_SB_MANI_INVALID_IMAGE_LEN;
            break;
        }

        case SB_RET_ERR_MANI_MISMATCH_SIGN_ALGORITHM:
        {
            err = (fsp_err_t) FSP_ERR_SB_MANI_MISMATCH_SIGN_ALGORITHM;
            break;
        }

        case SB_RET_ERR_MANI_UNSUPPORTED_ALGORITHM:
        {
            err = (fsp_err_t) FSP_ERR_SB_MANI_UNSUPPORTED_ALGORITHM;
            break;
        }

        case SB_RET_ERR_CRYPTO_FAIL:
        {
            err = (fsp_err_t) FSP_ERR_SB_CRYPTO_FAIL;
            break;
        }

        case SB_RET_ERR_CRYPTO_AUTH_FAIL:
        {
            err = (fsp_err_t) FSP_ERR_SB_CRYPTO_AUTH_FAIL;
            break;
        }

        case SB_RET_ERR_CRYPTO_PARAM_ERR:
        {
            err = (fsp_err_t) FSP_ERR_SB_CRYPTO_PARAM_ERR;
            break;
        }

        case SB_RET_ERR_CRYPTO_RESOURCE_CONFLICT:
        {
            err = (fsp_err_t) FSP_ERR_SB_CRYPTO_RESOURCE_CONFLICT;
            break;
        }

        default:
        {
            err = (fsp_err_t) FSP_ERR_SB_INTERNAL_FAIL;
        }
    }

#else
    FSP_PARAMETER_NOT_USED(p_ctrl);
    FSP_PARAMETER_NOT_USED(p_key_cert);
    FSP_PARAMETER_NOT_USED(key_cert_max_length);
    FSP_PARAMETER_NOT_USED(p_code_cert);
    FSP_PARAMETER_NOT_USED(code_cert_max_length);
    FSP_PARAMETER_NOT_USED(p_mac);

    err = FSP_ERR_UNSUPPORTED;
#endif

    return err;
}


#if BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED
/*******************************************************************************************************************//**
 * DRBG Reseeding.
 *
 * @par State transition
 * This API can only be executed in **STATE_MAIN**, and does not cause any state transitions.
 *
 * @retval FSP_SUCCESS                           Normal termination.
 * @retval FSP_ERR_ASSERTION                     A required parameter is NULL.
 * @retval FSP_ERR_NOT_OPEN                      Module is not open.
 * @retval FSP_ERR_INVALID_STATE                 Internal state is illegal.
 *
 * @retval FSP_ERR_CRYPTO_RSIP_RESOURCE_CONFLICT A resource conflict occurred because a hardware resource required
 *                                               by the processing is in use by other processing.
 * @retval FSP_ERR_CRYPTO_RSIP_FATAL             If trn_mode == MAC Verify for DRBG state and the Mac Verification fails.
 **********************************************************************************************************************/
fsp_err_t R_RSIP_DrbgReseed (rsip_ctrl_t * const p_ctrl, rsip_trn_mode_t const trn_mode, uint8_t const * const trn)
{
    rsip_instance_ctrl_t * p_instance_ctrl = (rsip_instance_ctrl_t *) p_ctrl;
#if RSIP_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(p_instance_ctrl);
    FSP_ERROR_RETURN(RSIP_OPEN == p_instance_ctrl->open, FSP_ERR_NOT_OPEN);
    FSP_ASSERT((RSIP_TRN_MODE_VERIFY == trn_mode) || trn);
#endif
    FSP_ERROR_RETURN(RSIP_STATE_MAIN == p_instance_ctrl->state, FSP_ERR_INVALID_STATE);

    rsip_ret_t rsip_ret = r_rsip_drbg_reseed(p_instance_ctrl, trn_mode, trn);

    /* Check error */
    fsp_err_t err = FSP_ERR_CRYPTO_RSIP_FATAL;
    switch (rsip_ret)
    {
        case RSIP_RET_PASS:
        {
            err = FSP_SUCCESS;
            break;
        }

        case RSIP_RET_RESOURCE_CONFLICT:
        {
            err = FSP_ERR_CRYPTO_RSIP_RESOURCE_CONFLICT;
            break;
        }

        case RSIP_RET_RETRY:
        {
            err = FSP_ERR_CRYPTO_RSIP_FATAL;
            break;
        }

        default:
        {
            err = FSP_ERR_CRYPTO_RSIP_FATAL;
        }
    }
    return err;
}

/*******************************************************************************************************************//**
 * Get the most recent TRN mode.
 *
 * @retval FSP_SUCCESS                           Normal termination.
 * @retval FSP_ERR_ASSERTION                     A required parameter is NULL.
 **********************************************************************************************************************/
fsp_err_t R_RSIP_DrbgTrnModeGet (rsip_trn_mode_t * const pre_trn_mode)
{
#if RSIP_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(pre_trn_mode);
#endif
    *pre_trn_mode = r_rsip_drbg_trn_mode_get();

    return FSP_SUCCESS;
}

/**
 ***********************************************************************************************************************
 * @brief Clear Verification Result. Path control0 signal is negated (Low).
 *
 * @par State transition
 * This API can only be executed in **STATE_MAIN**, and does not cause any state transitions.
 *
 * @retval FSP_SUCCESS                           Normal termination.
 * @retval FSP_ERR_ASSERTION                     A required parameter is NULL.
 * @retval FSP_ERR_NOT_OPEN                      Module is not open.
 * @retval FSP_ERR_INVALID_STATE                 Internal state is illegal.
 *
 * @retval FSP_ERR_CRYPTO_RSIP_RESOURCE_CONFLICT A resource conflict occurred because a hardware resource required
 *                                               by the processing is in use by other processing.
 ***********************************************************************************************************************
 */
fsp_err_t R_RSIP_ClearVerificationResult(rsip_ctrl_t * const p_ctrl)
{
    rsip_instance_ctrl_t * p_instance_ctrl = (rsip_instance_ctrl_t *) p_ctrl;
#if RSIP_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(p_instance_ctrl);
    FSP_ASSERT(p_instance_ctrl->p_cfg);
    FSP_ASSERT(p_instance_ctrl->p_cfg->p_extend);
    FSP_ERROR_RETURN(RSIP_OPEN == p_instance_ctrl->open, FSP_ERR_NOT_OPEN);
#endif
    FSP_ERROR_RETURN(RSIP_STATE_MAIN == p_instance_ctrl->state, FSP_ERR_INVALID_STATE);

    rsip_ret_t rsip_ret = r_rsip_clear_verification_result();
    rsip_extended_cfg_t * p_extended_cfg = (rsip_extended_cfg_t *) (p_instance_ctrl->p_cfg->p_extend);
    rsip_irq_mask_t       irq_mask       = p_extended_cfg->irq_mask;

    /* Check error */
    fsp_err_t err = FSP_ERR_CRYPTO_RSIP_FATAL;
    switch (rsip_ret)
    {
        case RSIP_RET_PASS:
        {
            RSIP_CTRL->RSIP_STATUS_REG |= RSIP_CTRL_RSIP_STATUS_REG_RSIP_PATHCTRL0_STATUS_Msk; /* Clear */
            RSIP_CTRL->RSIP_IRQ_MASK_REG = (uint32_t)irq_mask;                                 /* Restore the mask settings */
            err = FSP_SUCCESS;
            break;
        }

        case RSIP_RET_RESOURCE_CONFLICT:
        {
            err = FSP_ERR_CRYPTO_RSIP_RESOURCE_CONFLICT;
            break;
        }

        default:
        {
            err = FSP_ERR_CRYPTO_RSIP_FATAL;
        }
    }
    return err;
}

/*******************************************************************************************************************//**
 * Updates the user callback and has option of providing memory for callback structure.
 *
 * @retval  FSP_SUCCESS                  Callback updated successfully.
 * @retval  FSP_ERR_ASSERTION            A required pointer is NULL.
 * @retval  FSP_ERR_INVALID_POINTER      p_context is not in non-secure memory when p_callback is non-secure.
 * @retval  FSP_ERR_NOT_OPEN             The control block has not been opened.
 * @retval  FSP_ERR_NO_CALLBACK_MEMORY   p_callback is non-secure and p_callback_memory is either secure or NULL.
 **********************************************************************************************************************/
fsp_err_t R_RSIP_CallbackSet (rsip_ctrl_t * const          p_api_ctrl,
                              void (                    *  p_callback)(rsip_callback_args_t *),
                              void const * const           p_context,
                              rsip_callback_args_t * const p_callback_memory)
{
    rsip_instance_ctrl_t * p_ctrl = (rsip_instance_ctrl_t *) p_api_ctrl;

#if (RSIP_CFG_PARAM_CHECKING_ENABLE)
    FSP_ASSERT(p_ctrl);
    FSP_ASSERT(p_callback);
    FSP_ERROR_RETURN(RSIP_OPEN == p_ctrl->open, FSP_ERR_NOT_OPEN);
#endif

#if BSP_TZ_SECURE_BUILD

    /* Get security state of p_callback */
    bool callback_is_secure =
        (NULL == cmse_check_address_range((void *) p_callback, sizeof(void *), CMSE_AU_NONSECURE));

    /* In secure projects, p_callback_memory must be provided in non-secure space if p_callback is non-secure */
    rsip_callback_args_t * const p_callback_memory_checked = cmse_check_pointed_object(p_callback_memory,
                                                                                       CMSE_AU_NONSECURE);
    FSP_ERROR_RETURN(callback_is_secure || (NULL != p_callback_memory_checked), FSP_ERR_NO_CALLBACK_MEMORY);

    /* A non-secure callback can only access a non-secure p_context. */
    if ((!callback_is_secure) && (NULL != p_context))
    {
        FSP_ERROR_RETURN(NULL != cmse_check_address_range((void *) p_context, 1U, CMSE_AU_NONSECURE),
                         FSP_ERR_INVALID_POINTER);
    }
#endif

    /* Store callback and context */
#if BSP_TZ_SECURE_BUILD
    p_ctrl->p_callback        = callback_is_secure ? p_callback : (void (*)(rsip_callback_args_t *))cmse_nsfptr_create(p_callback);
#else
    p_ctrl->p_callback        = p_callback;
#endif
    p_ctrl->p_context         = p_context;
    p_ctrl->p_callback_memory = p_callback_memory;

    return FSP_SUCCESS;
}
#endif
/*******************************************************************************************************************//**
 * @endcond
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Private Functions
 **********************************************************************************************************************/
