/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/
#include "r_rsip_private.h"
#include "r_rsip_primitive.h"
#include "r_rsip_util.h"
#include "r_rsip_reg.h"
#include "r_rsip_wrapper.h"
#include "r_rsip_cfg.h"
#if (RSIP_CFG_DTC_ENABLE) || (RSIP_CFG_DMA_ENABLE) || (BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED)
#include "r_rsip_hal.h"
#endif //(RSIP_CFG_DTC_ENABLE) || (RSIP_CFG_DMA_ENABLE) || (BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED)

#if (RSIP_CFG_DTC_ENABLE) || (RSIP_CFG_DMA_ENABLE)
 #include "r_transfer_api.h"

 #if RSIP_CFG_DTC_ENABLE
  #include "r_elc_api.h"

  #if (BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
   #include "r_dtc_w.h"
   #include "r_elc_w.h"
  #else
   #include "r_dtc.h"
   #include "r_elc.h"
  #endif
 #elif RSIP_CFG_DMA_ENABLE
  #if (BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
   #include "r_dmac_w_b.h"
  #else
   #include "r_dmac.h"
  #endif
 #endif
#endif //(RSIP_CFG_DTC_ENABLE) || (RSIP_CFG_DMA_ENABLE)

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/
#if (RSIP_CFG_DTC_ENABLE)
  #define DTC_PRV_OFFSET_IN_PROGRESS (15U) /* Offset of in_progress bit DTC_ACT in DTC_STS_REGISTER. */
 #if (BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED)
  #define DTC_STS_REGISTER           DTC->DTC_STS_REG
  #define ELC_INSTANCE_CTRL_T        elc_w_instance_ctrl_t
  #define TRANSFER_INSTANCE_CTRL_T   dtc_w_instance_ctrl_t
 #else
  #define DTC_STS_REGISTER           FSP_STYPE3_REG16_READ(R_DTC->DTCSTS, !DTC_PRV_DTCSAR_DTCSTSA)
  #define ELC_INSTANCE_CTRL_T        elc_instance_ctrl_t
  #define TRANSFER_INSTANCE_CTRL_T   dtc_instance_ctrl_t
 #endif //(BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED)

 #define RSIP_RX_TRANSFER_SETTINGS  ((TRANSFER_MODE_BLOCK              << TRANSFER_SETTINGS_MODE_BITS) |     \
                                     (TRANSFER_SIZE_4_BYTE             << TRANSFER_SETTINGS_SIZE_BITS) |     \
                                     (TRANSFER_ADDR_MODE_FIXED         << TRANSFER_SETTINGS_SRC_ADDR_BITS) | \
                                     (TRANSFER_IRQ_EACH                << TRANSFER_SETTINGS_IRQ_BITS) |      \
                                     (TRANSFER_REPEAT_AREA_SOURCE      << TRANSFER_SETTINGS_REPEAT_AREA_BITS) | \
                                     (TRANSFER_ADDR_MODE_INCREMENTED   << TRANSFER_SETTINGS_DEST_ADDR_BITS))
 #define RSIP_TX_TRANSFER_SETTINGS  ((TRANSFER_MODE_BLOCK              << TRANSFER_SETTINGS_MODE_BITS) |     \
                                     (TRANSFER_SIZE_4_BYTE             << TRANSFER_SETTINGS_SIZE_BITS) |     \
                                     (TRANSFER_ADDR_MODE_INCREMENTED   << TRANSFER_SETTINGS_SRC_ADDR_BITS) | \
                                     (TRANSFER_IRQ_EACH                << TRANSFER_SETTINGS_IRQ_BITS) |      \
                                     (TRANSFER_REPEAT_AREA_DESTINATION << TRANSFER_SETTINGS_REPEAT_AREA_BITS) | \
                                     (TRANSFER_ADDR_MODE_FIXED         << TRANSFER_SETTINGS_DEST_ADDR_BITS))
#endif //(RSIP_CFG_DTC_ENABLE)
#if (RSIP_CFG_DMA_ENABLE)
 #if (BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED)
  #define TRANSFER_INSTANCE_CTRL_T   dmac_w_b_instance_ctrl_t
 #else
  #define TRANSFER_INSTANCE_CTRL_T   dmac_instance_ctrl_t
 #endif //(BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED)

 #define RSIP_RX_TRANSFER_SETTINGS  ((TRANSFER_MODE_NORMAL           << TRANSFER_SETTINGS_MODE_BITS) |     \
                                     (TRANSFER_SIZE_4_BYTE           << TRANSFER_SETTINGS_SIZE_BITS) |     \
                                     (TRANSFER_ADDR_MODE_FIXED       << TRANSFER_SETTINGS_SRC_ADDR_BITS) | \
                                     (TRANSFER_IRQ_END               << TRANSFER_SETTINGS_IRQ_BITS) |      \
                                     (TRANSFER_ADDR_MODE_INCREMENTED << TRANSFER_SETTINGS_DEST_ADDR_BITS))
 #define RSIP_TX_TRANSFER_SETTINGS  ((TRANSFER_MODE_NORMAL           << TRANSFER_SETTINGS_MODE_BITS) |     \
                                     (TRANSFER_SIZE_4_BYTE           << TRANSFER_SETTINGS_SIZE_BITS) |     \
                                     (TRANSFER_ADDR_MODE_INCREMENTED << TRANSFER_SETTINGS_SRC_ADDR_BITS) | \
                                     (TRANSFER_IRQ_END               << TRANSFER_SETTINGS_IRQ_BITS) |      \
                                     (TRANSFER_ADDR_MODE_FIXED       << TRANSFER_SETTINGS_DEST_ADDR_BITS))
#endif //(RSIP_CFG_DMA_ENABLE)

/***********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/

#if (BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
/*! lbist busy state */
typedef enum
{
    RSIP_LBIST_STATE_BUSY      = 0,   /*!< The LBIST has not yet been executed or is in progress */
    RSIP_LBIST_STATE_COMPLETED = 1,   /*!< The LBIST check completed successfully */
} rsip_lbist_busy_state_t;

#endif //(BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)

/***********************************************************************************************************************
 * Private function prototypes
 **********************************************************************************************************************/

#if (RSIP_CFG_DTC_ENABLE) || (RSIP_CFG_DMA_ENABLE)
 #if RSIP_CFG_DTC_ENABLE
  void rsip_elc_swevt_isr(void);
  void rsip_dtc_wait_for_transfer_complete(void * p_ctrl);
 #elif RSIP_CFG_DMA_ENABLE
  void rsip_dma_rx_callback(dmac_callback_args_t * p_args);
  void rsip_dma_tx_callback(dmac_callback_args_t * p_args);
 #endif
static fsp_err_t r_rsip_transfer_configure (transfer_instance_t const * p_transfer, void * p_src, void * p_dest, uint16_t length);
#endif //(RSIP_CFG_DTC_ENABLE) || (RSIP_CFG_DMA_ENABLE)

#if (BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
static void r_rsip_irq_cfg  (rsip_instance_ctrl_t * const p_ctrl, uint8_t const ipl, IRQn_Type const irq);
static void r_rsip_irqs_cfg (rsip_instance_ctrl_t * const p_ctrl);
void rsip_gen_isr (void);
static rsip_ret_t r_rsip_pk_nb_call   (void const * p_func, rsip_pk_nb_kind_t kind, rsip_pk_nb_phase_t phase, uint32_t * p_out1, uint32_t * p_out2);
static void       r_rsip_pk_nb_resume (rsip_instance_ctrl_t * const p_ctrl);
#endif //(BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)

/***********************************************************************************************************************
 * Private global variables
 **********************************************************************************************************************/

#if (BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
static volatile rsip_lbist_busy_state_t lbist_busy_state = RSIP_LBIST_STATE_BUSY;
static rsip_trn_mode_t         pre_trn_mode     = RSIP_TRN_MODE_INVALID; //variable which reserve trn_mode.
#endif //(BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)

#if (RSIP_CFG_DTC_ENABLE) || (RSIP_CFG_DMA_ENABLE)
static rsip_extended_cfg_t * s_p_extended_cfg = NULL;

 #if RSIP_CFG_DMA_ENABLE
static volatile bool s_dma_rx_endflg          = false;
static volatile bool s_dma_tx_endflg          = false;
 #elif RSIP_CFG_DTC_ENABLE
static volatile uint32_t s_elc_swevt_rx_cnt   = 0;
static volatile uint32_t s_elc_swevt_tx_cnt   = 0;
 #endif

typedef enum e_rsip_chain_phase
{
    RSIP_CHAIN_PHASE_WRITE = 0,
    RSIP_CHAIN_PHASE_READ  = 1,
} rsip_chain_phase_t;

typedef struct st_rsip_chain_ctx
{
    volatile rsip_chain_mode_t  mode;
    volatile rsip_chain_phase_t phase;
    const uint32_t * volatile   p_src;
    uint32_t * volatile         p_dest;
    volatile uint32_t * volatile p_reg;
    uint16_t                    chunk_words;
    rsip_chain_callback_t       p_callback;
} rsip_chain_ctx_t;

static rsip_chain_ctx_t s_chain_ctx = { .mode = RSIP_CHAIN_MODE_NONE };

static void rsip_chain_complete(void);

#endif //(RSIP_CFG_DTC_ENABLE) || (RSIP_CFG_DMA_ENABLE)

/***********************************************************************************************************************
 * Global variables
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/
#if (BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
rsip_ret_t r_rsip_open(rsip_instance_ctrl_t * const p_instance_ctrl)
{
    rsip_extended_cfg_t * p_extended_cfg = (rsip_extended_cfg_t *) (p_instance_ctrl->p_cfg->p_extend);
    rsip_trn_mode_t const trn_mode       = p_extended_cfg->trn_mode;
    uint8_t const       * trn            = p_extended_cfg->trn_cb ? p_extended_cfg->trn_cb() : NULL;
    bist_mode_t           bist_mode      = p_extended_cfg->bist_mode;
    IRQn_Type             gen_irq        = p_extended_cfg->gen_irq;
    rsip_irq_mask_t       irq_mask       = p_extended_cfg->irq_mask;
    uint32_t   LC[1]    = {0};
    rsip_ret_t rsip_ret = RSIP_RET_FAIL;

    if(RSIP_BIST_SKIP == bist_mode)
    {
        /* Configure the interrupts. */
        RSIP_CTRL->RSIP_STATUS_REG   = 0x1ff; /* clear RSIP_CTRL->RSIP_STATUS_REG */
        RSIP_CTRL->RSIP_IRQ_MASK_REG = 0x1ff;
		if(gen_irq >= 0)
		{
			R_BSP_IrqDisable(gen_irq);
		}

        RSIP_CTRL->RSIP_CTRL_REG |= RSIP_CTRL_RSIP_CTRL_REG_RSIP_ENABLE_Msk;

        r_rsip_p00();
        rsip_ret = r_rsip_p91();
    }
    else if(RSIP_BIST_EXE_NON_BLK == bist_mode)
    {
        if(RSIP_LBIST_STATE_COMPLETED == lbist_busy_state)
        {
            /* Configure the interrupts. */
            RSIP_CTRL->RSIP_STATUS_REG   = 0x1ff; /* clear RSIP_CTRL->RSIP_STATUS_REG */
            RSIP_CTRL->RSIP_IRQ_MASK_REG = RSIP_IRQ_MASK_ALL;
            FSP_ERROR_RETURN((gen_irq >= 0), RSIP_RET_IRQ_DISABLED);
            R_BSP_IrqDisable(gen_irq);

            rsip_ret = r_rsip_p81_after_lbist();

            lbist_busy_state = RSIP_LBIST_STATE_BUSY;
        }
        else
        {
            /* Configure the interrupts. */
            RSIP_CTRL->RSIP_STATUS_REG   = 0x1ff; /* clear RSIP_CTRL->RSIP_STATUS_REG */
            RSIP_CTRL->RSIP_IRQ_MASK_REG = RSIP_IRQ_MASK_ALL & ~RSIP_IRQ_MASK_LBIST_BUSY;
            FSP_ERROR_RETURN((gen_irq >= 0), RSIP_RET_IRQ_DISABLED);
            r_rsip_irqs_cfg(p_instance_ctrl);
            R_BSP_IrqEnable(gen_irq);

            RSIP_CTRL->RSIP_CTRL_REG |= RSIP_CTRL_RSIP_CTRL_REG_RSIP_ENABLE_Msk;

            r_rsip_p00();
            rsip_ret = r_rsip_p81_start_lbist();
        }
    }
    else
    {
        /* Configure the interrupts. */
        RSIP_CTRL->RSIP_STATUS_REG   = 0x1ff; /* clear RSIP_CTRL->RSIP_STATUS_REG */
        RSIP_CTRL->RSIP_IRQ_MASK_REG = RSIP_IRQ_MASK_ALL;
		if(gen_irq >= 0)
		{
			R_BSP_IrqDisable(gen_irq);
		}

        RSIP_CTRL->RSIP_CTRL_REG |= RSIP_CTRL_RSIP_CTRL_REG_RSIP_ENABLE_Msk;

        r_rsip_p00();
        rsip_ret = r_rsip_p81();
    }

    if (RSIP_RET_PASS == rsip_ret)
    {
        /* Configure the interrupts. */
        RSIP_CTRL->RSIP_STATUS_REG   = 0x1ff; /* clear RSIP_CTRL->RSIP_STATUS_REG */
		if(gen_irq >= 0)
		{
			RSIP_CTRL->RSIP_IRQ_MASK_REG = (uint32_t)irq_mask;
			r_rsip_irqs_cfg(p_instance_ctrl);
			R_BSP_IrqEnable(gen_irq);
		}
		else
		{
			RSIP_CTRL->RSIP_IRQ_MASK_REG = RSIP_IRQ_MASK_ALL;
		}

        WR1_PROG(REG_0018H, RSIP_PRV_CMD_REG_0018H);
        WR1_PROG(REG_001CH, RSIP_PRV_CMD_REG_001CH);

        const uint32_t InData_Mode[1]  = {bswap_32big((uint32_t) trn_mode)};
        uint32_t       OutData_Mode[1] = {bswap_32big((uint32_t) trn_mode)};
        rsip_ret = r_rsip_p82((const uint32_t *)InData_Mode, (const uint32_t *)trn, (uint32_t *)OutData_Mode);
        if (RSIP_RET_RETRY == rsip_ret)
        {
            rsip_ret = r_rsip_p82((const uint32_t *)InData_Mode, (const uint32_t *)trn, (uint32_t *)OutData_Mode);
            if (RSIP_RET_RETRY == rsip_ret)
            {
                rsip_ret = r_rsip_p82((const uint32_t *)InData_Mode, (const uint32_t *)trn, (uint32_t *)OutData_Mode);
            }
        }
        if (RSIP_RET_PASS == rsip_ret)
        {
            pre_trn_mode = (rsip_trn_mode_t)bswap_32big((uint32_t) OutData_Mode[0]);
        }
    }

    if (RSIP_RET_PASS == rsip_ret)
    {
        LC[0]    = (CRG_TOP->DLM_STATE_REG & CRG_TOP_DLM_STATE_REG_DLM_STATE_Msk);
	    uint32_t InData_SharedKeyIndex[1] = {0};
	    InData_SharedKeyIndex[0] = R_BSP_SharedKeyIndexGet();
        rsip_ret = r_rsip_p40(LC, InData_SharedKeyIndex);
    }

    return rsip_ret;
}

rsip_ret_t r_rsip_close (rsip_instance_ctrl_t * const p_instance_ctrl)
{
    rsip_extended_cfg_t * p_extended_cfg = (rsip_extended_cfg_t *) (p_instance_ctrl->p_cfg->p_extend);
    IRQn_Type             gen_irq        = p_extended_cfg->gen_irq;

    if(gen_irq >= 0)
    {
        R_BSP_IrqDisable(gen_irq);
    }

    r_rsip_p00();
    r_rsip_func088_reset();
    r_rsip_func089_reset();
    r_rsip_pk_nb_clear(p_instance_ctrl);

    RSIP_CTRL->RSIP_CTRL_REG &= ~RSIP_CTRL_RSIP_CTRL_REG_RSIP_ENABLE_Msk;

    return RSIP_RET_PASS;
}

bool r_rsip_pk_nb_enabled (rsip_instance_ctrl_t * const p_instance_ctrl)
{
    rsip_extended_cfg_t * p_extended_cfg = (rsip_extended_cfg_t *) (p_instance_ctrl->p_cfg->p_extend);
    return (RSIP_PK_MODE_NON_BLOCKING == p_extended_cfg->pk_mode);
}

void r_rsip_pk_nb_setting (rsip_instance_ctrl_t * const p_instance_ctrl,
                           rsip_pk_nb_kind_t            kind,
                           void const                 * p_func,
                           uint32_t                   * p_out1,
                           uint32_t                   * p_out2)
{
    /* Store the in-progress operation context. */
    p_instance_ctrl->pk_nb_kind   = kind;
    p_instance_ctrl->pk_nb_phase  = RSIP_PK_NB_PHASE_WAIT_0;
    p_instance_ctrl->p_pk_nb_func = p_func;
    p_instance_ctrl->p_pk_nb_out1 = p_out1;
    p_instance_ctrl->p_pk_nb_out2 = p_out2;
    p_instance_ctrl->pk_nb_result = FSP_ERR_CRYPTO_RSIP_LONG_POLLING_BUSY;
    p_instance_ctrl->state        = RSIP_STATE_PKCC_BUSY;

    RSIP_CTRL->RSIP_STATUS_REG    = 0x1ff; /* clear RSIP_CTRL->RSIP_STATUS_REG */
}

void r_rsip_pk_nb_clear (rsip_instance_ctrl_t * const p_instance_ctrl)
{
    p_instance_ctrl->pk_nb_phase  = RSIP_PK_NB_PHASE_NONE;
    p_instance_ctrl->pk_nb_kind   = RSIP_PK_NB_KIND_NONE;
    p_instance_ctrl->p_pk_nb_func = NULL;
    p_instance_ctrl->p_pk_nb_out1 = NULL;
    p_instance_ctrl->p_pk_nb_out2 = NULL;
    p_instance_ctrl->pk_nb_result = FSP_ERR_INVALID_STATE;
    p_instance_ctrl->state        = RSIP_STATE_MAIN;
}
#else //(BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
rsip_ret_t r_rsip_open (void)
{
    uint32_t   LC[1]    = {0};
    rsip_ret_t rsip_ret = RSIP_RET_FAIL;

    R_BSP_RegisterProtectDisable(BSP_REG_PROTECT_SAR);

    /* Casting structure pointer is used for address. */
    R_BSP_MODULE_START(FSP_IP_SCE, 0U);
    R_BSP_RegisterProtectEnable(BSP_REG_PROTECT_SAR);

    r_rsip_p00();

    rsip_ret = r_rsip_p81();

    if (RSIP_RET_PASS == rsip_ret)
    {
        WR1_PROG(REG_0018H, RSIP_PRV_CMD_REG_0018H);
        WR1_PROG(REG_001CH, RSIP_PRV_CMD_REG_001CH);
        rsip_ret = r_rsip_p82();
        if (RSIP_RET_RETRY == rsip_ret)
        {
            rsip_ret = r_rsip_p82();
            if (RSIP_RET_RETRY == rsip_ret)
            {
                rsip_ret = r_rsip_p82();
            }
        }
    }

    if (RSIP_RET_PASS == rsip_ret)
    {
        LC[0]    = (R_PSCU->DLMMON);
        rsip_ret = r_rsip_p40(LC);
    }

    return rsip_ret;
}

rsip_ret_t r_rsip_close (void)
{
    r_rsip_p00();

    R_BSP_RegisterProtectDisable(BSP_REG_PROTECT_SAR);

    /* Casting structure pointer is used for address. */
    R_BSP_MODULE_STOP(FSP_IP_SCE, 0U);
    R_BSP_RegisterProtectEnable(BSP_REG_PROTECT_SAR);

    return RSIP_RET_PASS;
}
#endif //(BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)

void r_rsip_kuk_set (const void * p_key_update_key)
{
    S_INST2 = (uint32_t *) p_key_update_key;
}

fsp_err_t r_rsip_get_rfc3394_key_wrap_param (rsip_key_type_t key_type, uint32_t * wrapped_key_type)
{
    fsp_err_t err = FSP_ERR_INVALID_ARGUMENT;

    switch (key_type)
    {
        case RSIP_KEY_TYPE_AES_128:
        {
            wrapped_key_type[0] = BSWAP_32BIG_C(0U);
            err                 = FSP_SUCCESS;
            break;
        }

        case RSIP_KEY_TYPE_AES_256:
        {
            wrapped_key_type[0] = BSWAP_32BIG_C(2U);
            err                 = FSP_SUCCESS;
            break;
        }

        default:
        {
            /* Do nothing */
        }
    }

    return err;
}

/***********************************************************************************************************************
 * Private Functions
 **********************************************************************************************************************/

#if (BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
rsip_ret_t r_rsip_drbg_reseed (rsip_instance_ctrl_t * const p_instance_ctrl, rsip_trn_mode_t const trn_mode, const uint8_t * const trn)
{
    FSP_PARAMETER_NOT_USED(p_instance_ctrl);
    const uint32_t InData_Mode[1]  = {bswap_32big((uint32_t) trn_mode)};
    uint32_t       OutData_Mode[1] = {bswap_32big((uint32_t) trn_mode)};

    /* Call primitive (cast to match the argument type with the primitive function) */
    rsip_ret_t rsip_ret = r_rsip_p03((const uint32_t *) InData_Mode, (const uint32_t *) trn, (uint32_t *) OutData_Mode);

    if (RSIP_RET_PASS == rsip_ret)
    {
        pre_trn_mode = (rsip_trn_mode_t)bswap_32big((uint32_t) OutData_Mode[0]);
    }

    // ! Clear data in temporary area on RAM.
    for (uint32_t i = 0; i < RSIP_PRV_WORD_SIZE_S_HEAP; i++)
    {
        S_HEAP[i] = 0U;
    }

    return rsip_ret;
}

rsip_trn_mode_t r_rsip_drbg_trn_mode_get (void)
{
    return pre_trn_mode;
}

rsip_ret_t r_rsip_clear_verification_result (void)
{
    return r_rsip_pfa();
}

/*******************************************************************************************************************//**
 * Sets interrupt priority and initializes vector info.
 *
 * @param[in]  p_ctrl                    Pointer to driver control block
 * @param[in]  ipl                       Interrupt priority level
 * @param[in]  irq                       IRQ number for this interrupt
 **********************************************************************************************************************/
static void r_rsip_irq_cfg (rsip_instance_ctrl_t * const p_ctrl, uint8_t const ipl, IRQn_Type const irq)
{
    /* Disable interrupts, set priority, and store control block in the vector information so it can be accessed
     * from the callback. */
    R_BSP_IrqDisable(irq);
    R_BSP_IrqStatusClear(irq);
    R_BSP_IrqCfg(irq, ipl, p_ctrl);
}

/*******************************************************************************************************************//**
 * Sets interrupt priority and initializes vector info for all interrupts.
 *
 * @param[in]  p_ctrl                    Pointer to RSIP instance control block
 **********************************************************************************************************************/
static void r_rsip_irqs_cfg (rsip_instance_ctrl_t * const p_ctrl)
{
    rsip_extended_cfg_t * p_extended_cfg = (rsip_extended_cfg_t *) (p_ctrl->p_cfg->p_extend);
    uint8_t               gen_ipl        = p_extended_cfg->gen_ipl;
    IRQn_Type             gen_irq        = p_extended_cfg->gen_irq;

    r_rsip_irq_cfg(p_ctrl,
                 gen_ipl,
                 gen_irq);
}

#if defined(__ARMCC_VERSION) || defined(__ICCARM__)
typedef void (BSP_CMSE_NONSECURE_CALL * rsip_prv_ns_callback)(rsip_callback_args_t * p_args);
#elif defined(__GNUC__)
typedef BSP_CMSE_NONSECURE_CALL void (*volatile rsip_prv_ns_callback)(rsip_callback_args_t * p_args);
#endif

/*******************************************************************************************************************/ /**
 * Calls user callback.
 *
 * @param[in]     p_ctrl     Pointer to RSIP instance control block
 * @param[in]     event      Event code
 **********************************************************************************************************************/
static void r_rsip_call_callback (rsip_instance_ctrl_t * p_ctrl, rsip_event_t event)
{
    rsip_callback_args_t args;

    /* Store callback arguments in memory provided by user if available.
     * This allows callback arguments to be stored in non-secure memory so
     * they can be accessed by a non-secure callback function. */
    rsip_callback_args_t * p_args = p_ctrl->p_callback_memory;
    if (NULL == p_args)
    {
        /* Store on stack */
        p_args = &args;
    }
    else
    {
        /* Save current arguments on the stack in case this is a nested
         * interrupt. */
        args = *p_args;
    }

    p_args->event     = event;
    p_args->p_context = p_ctrl->p_context;

#if BSP_TZ_SECURE_BUILD

    /* p_callback can point to a secure function or a non-secure function. */
    if (!cmse_is_nsfptr(p_ctrl->p_callback))
    {
        /* If p_callback is secure, then the project does not need to change security state. */
        p_ctrl->p_callback(p_args);
    }
    else
    {
        /* If p_callback is Non-secure, then the project must change to Non-secure state in order to call the callback. */
        rsip_prv_ns_callback p_callback = (rsip_prv_ns_callback) (p_ctrl->p_callback);
        p_callback(p_args);
    }

#else

    /* If the project is not Trustzone Secure, then it will never need to change security state in order to call the callback. */
    p_ctrl->p_callback(p_args);
#endif
    if (NULL != p_ctrl->p_callback_memory)
    {
        /* Restore callback memory in case this is a nested interrupt. */
        *(p_ctrl->p_callback_memory) = args;
    }
}

/*******************************************************************************************************************//**
 * Calls the correct split-phase function (p_wait_0 / p_wait_1 / p_end) for a non-blocking public key operation,
 * selecting the function-pointer struct layout and output arguments by operation kind.
 *
 * @param[in] p_func Function-pointer struct in use.
 * @param[in] kind   Kind of r_rsip_pk_nb_call operation.
 * @param[in] phase  Phase to execute.
 * @param[in] p_out1 Output buffer 1 (used by p_end).
 * @param[in] p_out2 Output buffer 2 (key pair generation public key, used by p_end).
 * @return Return value of the called split-phase function.
 **********************************************************************************************************************/
static rsip_ret_t r_rsip_pk_nb_call (void const           * p_func,
                                      rsip_pk_nb_kind_t     kind,
                                      rsip_pk_nb_phase_t    phase,
                                      uint32_t            * p_out1,
                                      uint32_t            * p_out2)
{
    switch (kind)
    {
        case RSIP_PK_NB_KIND_KEY_PAIR_GENERATE:
        {
            const rsip_func_key_pair_generate_non_blk_t * p = (const rsip_func_key_pair_generate_non_blk_t *) p_func;
            if (RSIP_PK_NB_PHASE_WAIT_0 == phase)
            {
                return p->p_wait_0();
            }
            else if (RSIP_PK_NB_PHASE_WAIT_1 == phase)
            {
                return p->p_wait_1();
            }
            return p->p_end(p_out1, p_out2);
        }

        case RSIP_PK_NB_KIND_ECDSA_SIGN:
        {
            const rsip_func_ecdsa_sign_t * p = (const rsip_func_ecdsa_sign_t *) p_func;
            if (RSIP_PK_NB_PHASE_WAIT_0 == phase)
            {
                return p->p_wait_0();
            }
            else if (RSIP_PK_NB_PHASE_WAIT_1 == phase)
            {
                return p->p_wait_1();
            }
            return p->p_end(p_out1);
        }

        case RSIP_PK_NB_KIND_ECDH_KEY_AGREE:
        case RSIP_PK_NB_KIND_ECDH_PLAIN_KEY_AGREE:
        {
            const rsip_func_ecdh_t * p = (const rsip_func_ecdh_t *) p_func;
            if (RSIP_PK_NB_PHASE_WAIT_0 == phase)
            {
                return p->p_wait_0();
            }
            else if (RSIP_PK_NB_PHASE_WAIT_1 == phase)
            {
                return p->p_wait_1();
            }
            return p->p_end(p_out1);
        }

        default:
        {
            return RSIP_RET_FAIL;
        }
    }
}

/*******************************************************************************************************************//**
 * Advances a non-blocking public key operation.
 * Runs the next split-phase function(s). On the final phase, the result is recorded, and the driver returns to RSIP_STATE_MAIN.
 *
 * @param[in,out] p_ctrl Pointer to RSIP private control block.
 **********************************************************************************************************************/
static void r_rsip_pk_nb_resume (rsip_instance_ctrl_t * const p_ctrl)
{
    rsip_ret_t            rsip_ret       = RSIP_RET_PASS;
    bool                  finished       = false;

    while (!finished)
    {
        rsip_pk_nb_phase_t phase = p_ctrl->pk_nb_phase;

        rsip_ret = r_rsip_pk_nb_call(p_ctrl->p_pk_nb_func,
                                      p_ctrl->pk_nb_kind,
                                      phase,
                                      p_ctrl->p_pk_nb_out1,
                                      p_ctrl->p_pk_nb_out2);

        switch (phase)
        {
            case RSIP_PK_NB_PHASE_WAIT_0:
            {
                p_ctrl->pk_nb_phase = RSIP_PK_NB_PHASE_WAIT_1;
                break;
            }

            case RSIP_PK_NB_PHASE_WAIT_1:
            {
                p_ctrl->pk_nb_phase = RSIP_PK_NB_PHASE_END;
                break;
            }

            case RSIP_PK_NB_PHASE_END:
            default:
            {
                p_ctrl->pk_nb_phase = RSIP_PK_NB_PHASE_NONE;
                finished            = true;
                break;
            }
        }

        /* If another public key operation is in flight, return. */
        if (!finished && (RSIP_RET_LONG_POLLING_BUSY == rsip_ret))
        {
            return;
        }
    }

    fsp_err_t err;
    switch (rsip_ret)
    {
        case RSIP_RET_PASS:              err = FSP_SUCCESS;                            break;
        case RSIP_RET_RESOURCE_CONFLICT: err = FSP_ERR_CRYPTO_RSIP_RESOURCE_CONFLICT;  break;
        case RSIP_RET_KEY_FAIL:          err = FSP_ERR_CRYPTO_RSIP_KEY_SET_FAIL;       break;
        case RSIP_RET_FAIL:              err = FSP_ERR_CRYPTO_RSIP_FAIL;               break;
        default:                         err = FSP_ERR_CRYPTO_RSIP_FATAL;              break;
    }

    r_rsip_pk_nb_clear(p_ctrl);
    p_ctrl->pk_nb_result = err;
}

/*******************************************************************************************************************//**
 * helper for non-blocking public key operations.
 *
 * @param[in,out] p_instance_ctrl Pointer to RSIP private control block.
 **********************************************************************************************************************/
void r_rsip_pk_nb_check_resume (rsip_instance_ctrl_t * const p_instance_ctrl)
{
    if (RSIP_STATE_PKCC_BUSY != p_instance_ctrl->state)
    {
        return;
    }

    bool const long_plg_unmasked = (0U == (RSIP_CTRL->RSIP_IRQ_MASK_REG & (uint32_t) RSIP_IRQ_MASK_LONG_PLG));
    bool const in_isr            = (0U != __get_IPSR());

    if ((RSIP_PK_NB_PHASE_NONE != p_instance_ctrl->pk_nb_phase) && (in_isr == long_plg_unmasked))
    {
        if (!CHCK_STS(REG_0020H, 11, 1))
        {
            r_rsip_pk_nb_resume(p_instance_ctrl);
        }
    }

    if (!in_isr && RSIP_PK_NB_PHASE_NONE == p_instance_ctrl->pk_nb_phase)
    {
        p_instance_ctrl->state = RSIP_STATE_MAIN;
    }
}

/*******************************************************************************************************************//**
 * interrupt processing for RSIP. When an interrupt fires, the user callback function is called if it is
 * registered in R_RSIP_Open() with the event code that triggered the interrupt.
 **********************************************************************************************************************/
static void r_rsip_handler (rsip_instance_ctrl_t * const p_ctrl)
{
    /* Read RSIP_CTRL->RSIP_STATUS_REG to define interrupt source */
    volatile uint32_t mask;
    volatile uint32_t prestatus;
    volatile uint32_t status;
    rsip_event_t events = 0;
    uint32_t          changed;
    uint32_t          fall;

    mask                       = RSIP_CTRL->RSIP_IRQ_MASK_REG;
    prestatus                  = RSIP_CTRL->RSIP_STATUS_REG;
    RSIP_CTRL->RSIP_STATUS_REG = 0x1ff; /* clear RSIP_CTRL->RSIP_STATUS_REG */
    status                     = RSIP_CTRL->RSIP_STATUS_REG;
    prestatus                 &= ~mask;
    status                    &= ~mask;
    changed                    = prestatus ^ status;
    fall                       = prestatus & changed; // 1 -> 0

    if(fall & RSIP_CTRL_RSIP_STATUS_REG_RSIP_LBIST_BUSY_STATUS_Msk)
    {
        lbist_busy_state = RSIP_LBIST_STATE_COMPLETED;
        R_RSIP_Open(p_ctrl, p_ctrl->p_cfg);
    }
    if(prestatus & RSIP_CTRL_RSIP_STATUS_REG_RSIP_PATHCTRL0_STATUS_Msk)
    {
        RSIP_CTRL->RSIP_IRQ_MASK_REG |= RSIP_CTRL_RSIP_IRQ_MASK_REG_RSIP_SEC_DBG_MASK_Msk;
    }
    r_rsip_pk_nb_check_resume(p_ctrl);

    events |= (rsip_event_t)((fall & RSIP_CTRL_RSIP_STATUS_REG_RSIP_ROM_OK_STATUS_Msk)                 |
                            (prestatus & RSIP_CTRL_RSIP_STATUS_REG_RSIP_SEDERROUT_STATUS_Msk)          |
                            (prestatus & RSIP_CTRL_RSIP_STATUS_REG_RSIP_DEDERROUT_STATUS_Msk)          |
                            (prestatus & RSIP_CTRL_RSIP_STATUS_REG_RSIP_INTERNAL_BUS_ERROR_STATUS_Msk) |
                            (fall & RSIP_CTRL_RSIP_STATUS_REG_RSIP_LONG_PLG_STATUS_Msk)                |
                            (fall & RSIP_CTRL_RSIP_STATUS_REG_RSIP_PROC_BUSY_STATUS_Msk)               |
                            (fall & RSIP_CTRL_RSIP_STATUS_REG_RSIP_LBIST_BUSY_STATUS_Msk)              |
                            (prestatus & RSIP_CTRL_RSIP_STATUS_REG_RSIP_PATHCTRL0_STATUS_Msk)          |
                            (prestatus & RSIP_CTRL_RSIP_STATUS_REG_RSIP_PATHCTRL1_STATUS_Msk));

    /* If a callback was provided, call it with the argument */
    if (NULL != p_ctrl->p_callback)
    {
        /* Check for interrupt events */
        r_rsip_call_callback(p_ctrl, events);
    }
}

/*******************************************************************************************************************//**
 * Generic interrupt processing. When a generic interrupt fires, RSIP_CTRL->RSIP_STATUS_REG is
 * read to define the interrupt source to call respective isr
 **********************************************************************************************************************/
void rsip_gen_isr (void)
{
    /* Save context if RTOS is used */
    FSP_CONTEXT_SAVE;

    IRQn_Type irq = R_FSP_CurrentIrqGet();

    /* Recover ISR context saved in open. */
    rsip_instance_ctrl_t * p_ctrl = (rsip_instance_ctrl_t *) R_FSP_IsrContextGet(irq);

    /* Clear pending IRQ to make sure it doesn't fire again after exiting */
    R_BSP_IrqStatusClear(irq);

    r_rsip_handler(p_ctrl);

    /* Restore context if RTOS is used */
    FSP_CONTEXT_RESTORE;
}

 #if (RSIP_CFG_DTC_ENABLE) || (RSIP_CFG_DMA_ENABLE)
/*******************************************************************************************************************//**
 * RSIP related transfer drivers
 **********************************************************************************************************************/
fsp_err_t r_rsip_read_configure  (volatile uint32_t * src, uint32_t * dest, uint16_t const word_num)
{
    fsp_err_t err;
  #if RSIP_CFG_DMA_ENABLE
    s_dma_rx_endflg = false;
  #elif RSIP_CFG_DTC_ENABLE
    s_elc_swevt_rx_cnt = word_num;
  #endif
    s_p_extended_cfg->p_transfer_rx->p_cfg->p_info->transfer_settings_word = (uint32_t)RSIP_RX_TRANSFER_SETTINGS;
    err = r_rsip_transfer_configure (s_p_extended_cfg->p_transfer_rx, (void *)src, (void *)dest, word_num);
    return err;
}

fsp_err_t r_rsip_write_configure (const uint32_t * src, volatile uint32_t * dest, uint16_t const word_num)
{
    fsp_err_t err;
  #if RSIP_CFG_DMA_ENABLE
    s_dma_tx_endflg = false;
  #elif RSIP_CFG_DTC_ENABLE
    s_elc_swevt_tx_cnt = word_num;
  #endif
    s_p_extended_cfg->p_transfer_tx->p_cfg->p_info->transfer_settings_word = (uint32_t)RSIP_TX_TRANSFER_SETTINGS;
    err = r_rsip_transfer_configure (s_p_extended_cfg->p_transfer_tx, (void *)src, (void *)dest, word_num);
    return err;
}

fsp_err_t r_rsip_read_start(void)
{
    fsp_err_t err;
    err = s_p_extended_cfg->p_transfer_rx->p_api->enable(s_p_extended_cfg->p_transfer_rx->p_ctrl);
    FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
  #if RSIP_CFG_DTC_ENABLE
    err = s_p_extended_cfg->p_elc->p_api->enable(s_p_extended_cfg->p_elc->p_ctrl);
    FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
    err = s_p_extended_cfg->p_elc->p_api->softwareEventGenerate(s_p_extended_cfg->p_elc->p_ctrl, s_p_extended_cfg->elc_swevt_rx_num);
    FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
  #endif
    return err;
}

fsp_err_t r_rsip_write_start(void)
{
    fsp_err_t err;
    err = s_p_extended_cfg->p_transfer_tx->p_api->enable(s_p_extended_cfg->p_transfer_tx->p_ctrl);
    FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
#if RSIP_CFG_DTC_ENABLE
    err = s_p_extended_cfg->p_elc->p_api->enable(s_p_extended_cfg->p_elc->p_ctrl);
    FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
    err = s_p_extended_cfg->p_elc->p_api->softwareEventGenerate(s_p_extended_cfg->p_elc->p_ctrl, s_p_extended_cfg->elc_swevt_tx_num);
    FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
#endif
    return err;
}

void r_rsip_read_wait(void)
{
  #if RSIP_CFG_DMA_ENABLE
    while(!s_dma_rx_endflg);
  #elif RSIP_CFG_DTC_ENABLE
    while(s_elc_swevt_rx_cnt);
    /* Wait for current transfer to finish. */
    rsip_dtc_wait_for_transfer_complete(s_p_extended_cfg->p_transfer_rx->p_ctrl);
  #endif
}

void r_rsip_write_wait(void)
{
  #if RSIP_CFG_DMA_ENABLE
    while(!s_dma_tx_endflg);
  #elif RSIP_CFG_DTC_ENABLE
    while(s_elc_swevt_tx_cnt);
    /* Wait for current transfer to finish. */
    rsip_dtc_wait_for_transfer_complete(s_p_extended_cfg->p_transfer_tx->p_ctrl);
  #endif
}

fsp_err_t r_rsip_transfer_open(rsip_instance_ctrl_t * const p_ctrl)
{
    s_p_extended_cfg = (rsip_extended_cfg_t *) (p_ctrl->p_cfg->p_extend);
    fsp_err_t err = FSP_ERR_INVALID_ADDRESS;
    if (NULL != s_p_extended_cfg)
    {
        /* Open the handles for the transfer interfaces. */
        if (NULL != s_p_extended_cfg->p_transfer_rx)
        {
            if(0 == ((TRANSFER_INSTANCE_CTRL_T *)(s_p_extended_cfg->p_transfer_rx->p_ctrl))->open)
            {
  #if RSIP_CFG_DMA_ENABLE
                s_p_extended_cfg->p_transfer_rx->p_cfg->p_info->transfer_settings_word = (uint32_t)RSIP_RX_TRANSFER_SETTINGS;
  #elif RSIP_CFG_DTC_ENABLE
                s_p_extended_cfg->p_transfer_rx->p_cfg->p_info->length = 1;
  #endif
                err = s_p_extended_cfg->p_transfer_rx->p_api->open(s_p_extended_cfg->p_transfer_rx->p_ctrl, s_p_extended_cfg->p_transfer_rx->p_cfg);
                FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
            }
            else
            {
                err = FSP_SUCCESS;
            }
  #if RSIP_CFG_DMA_ENABLE
            err = s_p_extended_cfg->p_transfer_rx->p_api->callbackSet(s_p_extended_cfg->p_transfer_rx->p_ctrl, rsip_dma_rx_callback, NULL, NULL);
            FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
  #endif
        }

        if (NULL != s_p_extended_cfg->p_transfer_tx)
        {
            if(0 == ((TRANSFER_INSTANCE_CTRL_T *)(s_p_extended_cfg->p_transfer_tx->p_ctrl))->open)
            {
  #if RSIP_CFG_DMA_ENABLE
                s_p_extended_cfg->p_transfer_tx->p_cfg->p_info->transfer_settings_word = (uint32_t)RSIP_TX_TRANSFER_SETTINGS;
  #elif RSIP_CFG_DTC_ENABLE
                s_p_extended_cfg->p_transfer_tx->p_cfg->p_info->length = 1;
  #endif
                err = s_p_extended_cfg->p_transfer_tx->p_api->open(s_p_extended_cfg->p_transfer_tx->p_ctrl, s_p_extended_cfg->p_transfer_tx->p_cfg);
                FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
            }
            else
            {
                err = FSP_SUCCESS;
            }
  #if RSIP_CFG_DMA_ENABLE
            err = s_p_extended_cfg->p_transfer_tx->p_api->callbackSet(s_p_extended_cfg->p_transfer_tx->p_ctrl, rsip_dma_tx_callback, NULL, NULL);
            FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
  #endif
        }

  #if RSIP_CFG_DTC_ENABLE
        if (NULL != s_p_extended_cfg->p_elc)
        {
            if(0 == ((ELC_INSTANCE_CTRL_T *)(s_p_extended_cfg->p_elc->p_ctrl))->open)
            {
                err = s_p_extended_cfg->p_elc->p_api->open(s_p_extended_cfg->p_elc->p_ctrl, s_p_extended_cfg->p_elc->p_cfg);
                FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
            }
            else
            {
                err = FSP_SUCCESS;
            }

            IRQn_Type elc_rx_irq = s_p_extended_cfg->elc_swevt_rx_irq;
            R_BSP_IrqCfgEnable(elc_rx_irq, s_p_extended_cfg->elc_swevt_rx_ipl, p_ctrl);

            IRQn_Type elc_tx_irq = s_p_extended_cfg->elc_swevt_tx_irq;
            R_BSP_IrqCfgEnable(elc_tx_irq, s_p_extended_cfg->elc_swevt_tx_ipl, p_ctrl);
        }
  #endif
    }
    return err;
}

void r_rsip_transfer_close(void)
{
    if (NULL != s_p_extended_cfg)
    {
        /* Close the handles for the transfer interfaces. */
  #if RSIP_CFG_DTC_ENABLE
        if (NULL != s_p_extended_cfg->p_elc)
        {
            IRQn_Type elc_rx_irq = s_p_extended_cfg->elc_swevt_rx_irq;
            R_BSP_IrqClearPending(elc_rx_irq);
            R_BSP_IrqDisable(elc_rx_irq);
            R_FSP_IsrContextSet(elc_rx_irq, NULL);

            IRQn_Type elc_tx_irq = s_p_extended_cfg->elc_swevt_tx_irq;
            R_BSP_IrqClearPending(elc_tx_irq);
            R_BSP_IrqDisable(elc_tx_irq);
            R_FSP_IsrContextSet(elc_tx_irq, NULL);

            if (0 != ((ELC_INSTANCE_CTRL_T *)(s_p_extended_cfg->p_elc->p_ctrl))->open)
            {
                s_p_extended_cfg->p_elc->p_api->close(s_p_extended_cfg->p_elc->p_ctrl);
            }
        }
  #endif
        if (NULL != s_p_extended_cfg->p_transfer_rx)
        {
            if (0 != ((TRANSFER_INSTANCE_CTRL_T *)(s_p_extended_cfg->p_transfer_rx->p_ctrl))->open)
            {
                s_p_extended_cfg->p_transfer_rx->p_api->close(s_p_extended_cfg->p_transfer_rx->p_ctrl);
            }
        }
        if (NULL != s_p_extended_cfg->p_transfer_tx)
        {
            if (0 != ((TRANSFER_INSTANCE_CTRL_T *)(s_p_extended_cfg->p_transfer_tx->p_ctrl))->open)
            {
                s_p_extended_cfg->p_transfer_tx->p_api->close(s_p_extended_cfg->p_transfer_tx->p_ctrl);
            }
        }

        s_p_extended_cfg = NULL;
    }
}

#if RSIP_CFG_DTC_ENABLE
void rsip_elc_swevt_isr(void)
{
    /* Save context if RTOS is used */
    FSP_CONTEXT_SAVE;

    IRQn_Type irq = R_FSP_CurrentIrqGet();

    /* Clear pending IRQ to make sure it doesn't fire again after exiting */
    R_BSP_IrqStatusClear(irq);

    rsip_chain_ctx_t * p = &s_chain_ctx;
    IRQn_Type elc_rx_irq = s_p_extended_cfg->elc_swevt_rx_irq;
    if(irq == elc_rx_irq && s_elc_swevt_rx_cnt)
    {
        --s_elc_swevt_rx_cnt;
        p->p_dest += p->chunk_words;
        if (s_elc_swevt_tx_cnt > 0U)
        {
            fsp_err_t err;
            s_p_extended_cfg->p_elc->p_api->enable(s_p_extended_cfg->p_elc->p_ctrl);
            err = s_p_extended_cfg->p_elc->p_api->softwareEventGenerate(s_p_extended_cfg->p_elc->p_ctrl, s_p_extended_cfg->elc_swevt_tx_num);
            FSP_PARAMETER_NOT_USED(err);
            FSP_ERROR_LOG(err);
        }
        else
        {
            /* Disable ELC interrupt for DTC RX. */
            R_BSP_IrqClearPending(irq);
            if (NULL != s_p_extended_cfg->p_elc)
            {
                s_p_extended_cfg->p_elc->p_api->disable(s_p_extended_cfg->p_elc->p_ctrl);
            }
            rsip_chain_complete();
        }
    }

    IRQn_Type elc_tx_irq = s_p_extended_cfg->elc_swevt_tx_irq;
    if(irq == elc_tx_irq && s_elc_swevt_tx_cnt)
    {
        --s_elc_swevt_tx_cnt;
        if (RSIP_CHAIN_MODE_WRITEREAD == p->mode)
        {
            transfer_info_t * p_rx_info = s_p_extended_cfg->p_transfer_rx->p_cfg->p_info;
            p_rx_info->transfer_settings_word = (uint32_t)RSIP_RX_TRANSFER_SETTINGS;
            p_rx_info->p_src      = (void *)p->p_reg;
            p_rx_info->p_dest     = (void *)p->p_dest;
            p_rx_info->length     = p->chunk_words;
            p_rx_info->num_blocks = 1U;
            s_p_extended_cfg->p_transfer_rx->p_api->reconfigure(s_p_extended_cfg->p_transfer_rx->p_ctrl, p_rx_info);
            s_p_extended_cfg->p_transfer_rx->p_api->enable(s_p_extended_cfg->p_transfer_rx->p_ctrl);
            s_p_extended_cfg->p_elc->p_api->enable(s_p_extended_cfg->p_elc->p_ctrl);
            s_p_extended_cfg->p_elc->p_api->softwareEventGenerate(s_p_extended_cfg->p_elc->p_ctrl, s_p_extended_cfg->elc_swevt_rx_num);
        }
        else
        {
            if (s_elc_swevt_tx_cnt > 0U)
            {
                fsp_err_t err;
                err = s_p_extended_cfg->p_elc->p_api->softwareEventGenerate(s_p_extended_cfg->p_elc->p_ctrl, s_p_extended_cfg->elc_swevt_tx_num);
                FSP_PARAMETER_NOT_USED(err);
                FSP_ERROR_LOG(err);
            }
            else
            {
                R_BSP_IrqClearPending(irq);
                if (NULL != s_p_extended_cfg->p_elc)
                {
                    s_p_extended_cfg->p_elc->p_api->disable(s_p_extended_cfg->p_elc->p_ctrl);
                }
                rsip_chain_complete();
            }
        }
    }

    /* Restore context if RTOS is used */
    FSP_CONTEXT_RESTORE;
}

/*******************************************************************************************************************//**
 * Wait for the current DTC transfer to complete.
 **********************************************************************************************************************/
void rsip_dtc_wait_for_transfer_complete(void * p_ctrl)
{
    uint32_t in_progress = (1U << DTC_PRV_OFFSET_IN_PROGRESS) | (uint32_t) ((TRANSFER_INSTANCE_CTRL_T *)p_ctrl)->irq;
    /* Wait for the DTC_ACT flag in DTC_STS_REGISTER to be clear if the current vector is the activation source.*/
    FSP_HARDWARE_REGISTER_WAIT((DTC_STS_REGISTER == in_progress), 0);
}

#elif RSIP_CFG_DMA_ENABLE
void rsip_dma_rx_callback(dmac_callback_args_t * p_args)
{
    FSP_PARAMETER_NOT_USED(p_args);
    s_dma_rx_endflg = true;
    s_p_extended_cfg->p_transfer_rx->p_api->disable(s_p_extended_cfg->p_transfer_rx->p_ctrl);
    s_p_extended_cfg->p_transfer_tx->p_api->disable(s_p_extended_cfg->p_transfer_tx->p_ctrl);
    rsip_chain_complete();
}

void rsip_dma_tx_callback(dmac_callback_args_t * p_args)
{
    FSP_PARAMETER_NOT_USED(p_args);
    s_dma_tx_endflg = true;
    if (RSIP_CHAIN_MODE_WRITE == s_chain_ctx.mode)
    {
        s_p_extended_cfg->p_transfer_tx->p_api->disable(s_p_extended_cfg->p_transfer_tx->p_ctrl);
        rsip_chain_complete();
    }
    else
    {
        s_p_extended_cfg->p_transfer_tx->p_api->disable(s_p_extended_cfg->p_transfer_tx->p_ctrl);
    }
}
#endif

static fsp_err_t r_rsip_transfer_configure (transfer_instance_t const * p_transfer, void * p_src, void * p_dest, uint16_t length)
{
    fsp_err_t err = FSP_ERR_INVALID_ARGUMENT;
    if ((NULL != p_transfer) && (length > 0U))
    {
        p_transfer->p_cfg->p_info->p_src  = p_src;
        p_transfer->p_cfg->p_info->p_dest = p_dest;
  #if RSIP_CFG_DTC_ENABLE
        p_transfer->p_cfg->p_info->length = 1;
        p_transfer->p_cfg->p_info->num_blocks = length;
  #elif RSIP_CFG_DMA_ENABLE
        p_transfer->p_cfg->p_info->length = length;
  #endif
        err = p_transfer->p_api->reconfigure(p_transfer->p_ctrl, p_transfer->p_cfg->p_info);
    }
    return err;
}

static void rsip_chain_complete (void)
{
    rsip_chain_ctx_t * p     = &s_chain_ctx;
    rsip_chain_callback_t cb = p->p_callback;

    p->p_callback = NULL;

    if (NULL != cb)
    {
        cb();
    }

    p->mode = RSIP_CHAIN_MODE_NONE;
}

void r_rsip_chain_set_callback (rsip_chain_callback_t p_callback)
{
    s_chain_ctx.p_callback = p_callback;
}

fsp_err_t r_rsip_chain_start (rsip_chain_mode_t mode, const uint32_t * src, volatile uint32_t * reg, uint32_t * dest, uint64_t total_words, uint16_t chunk_words)
{
    if (RSIP_CHAIN_MODE_NONE == mode)
    {
        return FSP_ERR_INVALID_MODE;
    }

    if (0U == total_words)
    {
        return FSP_ERR_INVALID_SIZE;
    }

    rsip_chain_ctx_t * p = &s_chain_ctx;

    p->mode        = mode;
    p->phase       = RSIP_CHAIN_PHASE_WRITE;
    p->p_src       = src;
    p->p_dest      = dest;
    p->p_reg       = reg;
    p->chunk_words = chunk_words;

#if RSIP_CFG_DMA_ENABLE
    if (RSIP_CHAIN_MODE_WRITEREAD == mode)
    {
        transfer_info_t * p_tx_info = s_p_extended_cfg->p_transfer_tx->p_cfg->p_info;
        transfer_info_t * p_rx_info = s_p_extended_cfg->p_transfer_rx->p_cfg->p_info;

        s_dma_tx_endflg = false;
        p_tx_info->transfer_settings_word = (uint32_t)RSIP_TX_TRANSFER_SETTINGS;
        p_tx_info->p_src      = (void *)src;
        p_tx_info->p_dest     = (void *)reg;
        p_tx_info->length     = (uint16_t)total_words;
        p_tx_info->num_blocks = 0;
        s_p_extended_cfg->p_transfer_tx->p_api->reconfigure(s_p_extended_cfg->p_transfer_tx->p_ctrl, p_tx_info);

        s_dma_rx_endflg = false;
        p_rx_info->transfer_settings_word = (uint32_t)RSIP_RX_TRANSFER_SETTINGS;
        p_rx_info->p_src      = (void *)reg;
        p_rx_info->p_dest     = (void *)dest;
        p_rx_info->length     = (uint16_t)total_words;
        p_rx_info->num_blocks = 0;
        s_p_extended_cfg->p_transfer_rx->p_api->reconfigure(s_p_extended_cfg->p_transfer_rx->p_ctrl, p_rx_info);

        s_p_extended_cfg->p_transfer_rx->p_api->enable(s_p_extended_cfg->p_transfer_rx->p_ctrl);
        s_p_extended_cfg->p_transfer_tx->p_api->enable(s_p_extended_cfg->p_transfer_tx->p_ctrl);
    }
    else
    {
        transfer_info_t * p_tx_info = s_p_extended_cfg->p_transfer_tx->p_cfg->p_info;

        s_dma_tx_endflg = false;
        p_tx_info->transfer_settings_word = (uint32_t)RSIP_TX_TRANSFER_SETTINGS;
        p_tx_info->p_src      = (void *)src;
        p_tx_info->p_dest     = (void *)reg;
        p_tx_info->length     = (uint16_t)total_words;
        p_tx_info->num_blocks = 0;
        s_p_extended_cfg->p_transfer_tx->p_api->reconfigure(s_p_extended_cfg->p_transfer_tx->p_ctrl, p_tx_info);

        s_p_extended_cfg->p_transfer_tx->p_api->enable(s_p_extended_cfg->p_transfer_tx->p_ctrl);
    }
#elif RSIP_CFG_DTC_ENABLE
    {
        uint16_t num_blocks = (uint16_t)(total_words / (uint64_t)chunk_words);
        transfer_info_t * p_tx_info = s_p_extended_cfg->p_transfer_tx->p_cfg->p_info;

        p_tx_info->transfer_settings_word = (uint32_t)RSIP_TX_TRANSFER_SETTINGS;
        p_tx_info->p_src      = (void *)src;
        p_tx_info->p_dest     = (void *)reg;
        p_tx_info->length     = chunk_words;
        p_tx_info->num_blocks = num_blocks;
        s_p_extended_cfg->p_transfer_tx->p_api->reconfigure(s_p_extended_cfg->p_transfer_tx->p_ctrl, p_tx_info);

        s_elc_swevt_tx_cnt = num_blocks;
        s_elc_swevt_rx_cnt = (RSIP_CHAIN_MODE_WRITEREAD == mode) ? (uint32_t)num_blocks : 0U;

        s_p_extended_cfg->p_transfer_tx->p_api->enable(s_p_extended_cfg->p_transfer_tx->p_ctrl);
        s_p_extended_cfg->p_elc->p_api->enable(s_p_extended_cfg->p_elc->p_ctrl);
        s_p_extended_cfg->p_elc->p_api->softwareEventGenerate(s_p_extended_cfg->p_elc->p_ctrl, s_p_extended_cfg->elc_swevt_tx_num);
    }
#endif
    return FSP_SUCCESS;
}

void r_rsip_chain_wait_transfer_end (void)
{
    while (RSIP_CHAIN_MODE_NONE != s_chain_ctx.mode)
    {
        /* do-nothing */
    }
}

bool r_rsip_chain_check_transfer_end(void)
{
    return (RSIP_CHAIN_MODE_NONE == s_chain_ctx.mode);
}
 #endif
#endif //(BSP_FEATURE_RSIP_RSIP_E31B_SUPPORTED == 1)
