/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/
#include "../private/inc/SCE_ProcCommon.h"
#include "hw_sce_ra_private.h"
#include "hw_sce_private.h"
#include "hw_sce_trng_private.h"
#include "r_sce_cfg.h"
#include "r_sce_if.h"

#if (SCE_CFG_DTC_ENABLE) || (SCE_CFG_DMA_ENABLE)
 #include "r_transfer_api.h"

 #if SCE_CFG_DTC_ENABLE
  #include "r_elc_api.h"

  #include "r_dtc_w.h"
  #include "r_elc_w.h"
 #elif SCE_CFG_DMA_ENABLE
  #include "r_dmac_w_b.h"
 #endif
#endif //(SCE_CFG_DTC_ENABLE) || (SCE_CFG_DMA_ENABLE)

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/
#if (SCE_CFG_DTC_ENABLE)
 #define DTC_PRV_OFFSET_IN_PROGRESS (15U) /* Offset of in_progress bit DTC_ACT in DTC_STS_REGISTER. */
 #define DTC_STS_REGISTER           DTC->DTC_STS_REG
 #define ELC_INSTANCE_CTRL_T        elc_w_instance_ctrl_t
 #define TRANSFER_INSTANCE_CTRL_T   dtc_w_instance_ctrl_t

 #define SCE_RX_TRANSFER_SETTINGS   ((TRANSFER_MODE_BLOCK              << TRANSFER_SETTINGS_MODE_BITS) |     \
                                     (TRANSFER_SIZE_4_BYTE             << TRANSFER_SETTINGS_SIZE_BITS) |     \
                                     (TRANSFER_ADDR_MODE_FIXED         << TRANSFER_SETTINGS_SRC_ADDR_BITS) | \
                                     (TRANSFER_IRQ_EACH                << TRANSFER_SETTINGS_IRQ_BITS) |      \
                                     (TRANSFER_REPEAT_AREA_SOURCE      << TRANSFER_SETTINGS_REPEAT_AREA_BITS) | \
                                     (TRANSFER_ADDR_MODE_INCREMENTED   << TRANSFER_SETTINGS_DEST_ADDR_BITS))
 #define SCE_TX_TRANSFER_SETTINGS   ((TRANSFER_MODE_BLOCK              << TRANSFER_SETTINGS_MODE_BITS) |     \
                                     (TRANSFER_SIZE_4_BYTE             << TRANSFER_SETTINGS_SIZE_BITS) |     \
                                     (TRANSFER_ADDR_MODE_INCREMENTED   << TRANSFER_SETTINGS_SRC_ADDR_BITS) | \
                                     (TRANSFER_IRQ_EACH                << TRANSFER_SETTINGS_IRQ_BITS) |      \
                                     (TRANSFER_REPEAT_AREA_DESTINATION << TRANSFER_SETTINGS_REPEAT_AREA_BITS) | \
                                     (TRANSFER_ADDR_MODE_FIXED         << TRANSFER_SETTINGS_DEST_ADDR_BITS))
#endif //(SCE_CFG_DTC_ENABLE)
#if (SCE_CFG_DMA_ENABLE)
 #define TRANSFER_INSTANCE_CTRL_T   dmac_w_b_instance_ctrl_t

 #define SCE_RX_TRANSFER_SETTINGS   ((TRANSFER_MODE_NORMAL           << TRANSFER_SETTINGS_MODE_BITS) |     \
                                     (TRANSFER_SIZE_4_BYTE           << TRANSFER_SETTINGS_SIZE_BITS) |     \
                                     (TRANSFER_ADDR_MODE_FIXED       << TRANSFER_SETTINGS_SRC_ADDR_BITS) | \
                                     (TRANSFER_IRQ_END               << TRANSFER_SETTINGS_IRQ_BITS) |      \
                                     (TRANSFER_ADDR_MODE_INCREMENTED << TRANSFER_SETTINGS_DEST_ADDR_BITS))
 #define SCE_TX_TRANSFER_SETTINGS   ((TRANSFER_MODE_NORMAL           << TRANSFER_SETTINGS_MODE_BITS) |     \
                                     (TRANSFER_SIZE_4_BYTE           << TRANSFER_SETTINGS_SIZE_BITS) |     \
                                     (TRANSFER_ADDR_MODE_INCREMENTED << TRANSFER_SETTINGS_SRC_ADDR_BITS) | \
                                     (TRANSFER_IRQ_END               << TRANSFER_SETTINGS_IRQ_BITS) |      \
                                     (TRANSFER_ADDR_MODE_FIXED       << TRANSFER_SETTINGS_DEST_ADDR_BITS))
#endif //(SCE_CFG_DMA_ENABLE)

#define SCE_RSIP_LITTLE_ENDIAN_MODE    (0x00010001)
#define OEM_KEY_MAX_SIZE_WORDS          SCE_OEM_KEY_SIZE_AES256_XTS_INST_DATA_WORD

#define TRN_BYTE_SIZE_MODE_256bit        (32U) // 8 words
#define TRN_BYTE_SIZE_MODE_FULLENTROPY  (352U) //88 words

/* FAULT FLOW CONTROL, Flow control step values (prime numbers) for FIA countermeasure.
 * Each step in the initialization process increments the counter by a unique prime, preventing separate paths from reaching identical counter values. */
#define SCE_INIT_FLOW_STEP_PARAM_CHECK                     (3U)
#define SCE_INIT_FLOW_STEP_BIST_DECISION                   (5U)
#define SCE_INIT_FLOW_STEP_IRQ_CONFIG                      (7U)
#define SCE_INIT_FLOW_STEP_POWER_ON                       (11U)
#define SCE_INIT_FLOW_STEP_SW_RESET                       (13U)
#define SCE_INIT_FLOW_STEP_SELF_CHECK1                    (17U)  /* SKIP/BLK path: SelfCheck1 completed */
#define SCE_INIT_FLOW_STEP_LBIST_PARAM                    (19U)
#define SCE_INIT_FLOW_STEP_LBIST_IRQ                      (23U)
#define SCE_INIT_FLOW_STEP_LBIST_SC1                      (29U)
#define SCE_INIT_FLOW_STEP_SC1_PARAM                      (31U)
#define SCE_INIT_FLOW_STEP_SC1_IRQ                        (37U)
#define SCE_INIT_FLOW_STEP_SC1_ENDIAN                     (41U)
#define SCE_INIT_FLOW_STEP_SC1_DRBG                       (43U)
#define SCE_INIT_FLOW_STEP_SC1_HUK                        (47U)
#define SCE_INIT_FLOW_STEP_LBIST_START                    (53U)  /* NON_BLK path:  LBIST started (not completed) */
#define SCE_INIT_FLOW_STEP_HANDLER_LBIST                  (59U)  /* ISR handler:   LBIST completed, state -> AFTER_LBIST */

/* FAULT FLOW CONTROL, Expected flow counter values at each checkpoint */

/* SKIP/BLK path after InitStart */
#define SCE_INIT_FLOW_CHECKPOINT_INIT_START_EXPECTED      \
    (SCE_INIT_FLOW_STEP_PARAM_CHECK + SCE_INIT_FLOW_STEP_BIST_DECISION + SCE_INIT_FLOW_STEP_IRQ_CONFIG + \
     SCE_INIT_FLOW_STEP_POWER_ON    + SCE_INIT_FLOW_STEP_SW_RESET      + SCE_INIT_FLOW_STEP_SELF_CHECK1)  /* = 56  */

/* NON_BLK path after InitStart */
#define SCE_INIT_FLOW_CHECKPOINT_LBIST_START_EXPECTED     \
    (SCE_INIT_FLOW_STEP_PARAM_CHECK + SCE_INIT_FLOW_STEP_BIST_DECISION + SCE_INIT_FLOW_STEP_IRQ_CONFIG + \
     SCE_INIT_FLOW_STEP_POWER_ON    + SCE_INIT_FLOW_STEP_SW_RESET      + SCE_INIT_FLOW_STEP_LBIST_START) /* = 92  */

/* NON_BLK path after ISR handler */
#define SCE_INIT_FLOW_CHECKPOINT_HANDLER_LBIST_EXPECTED  \
    (SCE_INIT_FLOW_CHECKPOINT_LBIST_START_EXPECTED + SCE_INIT_FLOW_STEP_HANDLER_LBIST)                   /* = 151 */

/* NON_BLK path after AfterLbist */
#define SCE_INIT_FLOW_CHECKPOINT_AFTER_LBIST_EXPECTED    \
    (SCE_INIT_FLOW_CHECKPOINT_HANDLER_LBIST_EXPECTED + SCE_INIT_FLOW_STEP_LBIST_PARAM + \
     SCE_INIT_FLOW_STEP_LBIST_IRQ  + SCE_INIT_FLOW_STEP_LBIST_SC1)                                      /* = 222 */

/* SKIP/BLK path final */
#define SCE_INIT_FLOW_CHECKPOINT_COMPLETE_EXPECTED       \
    (SCE_INIT_FLOW_CHECKPOINT_INIT_START_EXPECTED + SCE_INIT_FLOW_STEP_SC1_PARAM + \
     SCE_INIT_FLOW_STEP_SC1_IRQ    + SCE_INIT_FLOW_STEP_SC1_ENDIAN + \
     SCE_INIT_FLOW_STEP_SC1_DRBG   + SCE_INIT_FLOW_STEP_SC1_HUK)                                        /* = 255 */

/* NON_BLK path final */
#define SCE_INIT_FLOW_CHECKPOINT_COMPLETE_LBIST_EXPECTED \
    (SCE_INIT_FLOW_CHECKPOINT_AFTER_LBIST_EXPECTED + SCE_INIT_FLOW_STEP_SC1_PARAM + \
     SCE_INIT_FLOW_STEP_SC1_IRQ    + SCE_INIT_FLOW_STEP_SC1_ENDIAN + \
     SCE_INIT_FLOW_STEP_SC1_DRBG   + SCE_INIT_FLOW_STEP_SC1_HUK)                                        /* = 421 */

uint32_t S_RAM[HW_SCE_SRAM_WORD_SIZE];
uint32_t S_HEAP[HW_SCE_SHEAP_WORD_SIZE];
uint32_t S_INST[HW_SCE_SINST_WORD_SIZE];
uint32_t S_INST2[HW_SCE_SINST2_WORD_SIZE];

int32_t INST_DATA_SIZE;
int32_t KEY_INDEX_SIZE;

#if (SCE_CFG_DTC_ENABLE) || (SCE_CFG_DMA_ENABLE)
static sce_extended_cfg_t * s_p_extended_cfg = NULL;

 #if SCE_CFG_DMA_ENABLE
static volatile bool s_dma_rx_endflg          = false;
static volatile bool s_dma_tx_endflg          = false;
 #elif SCE_CFG_DTC_ENABLE
static volatile uint32_t s_elc_swevt_rx_cnt   = 0;
static volatile uint32_t s_elc_swevt_tx_cnt   = 0;
 #endif

typedef enum e_sce_chain_phase
{
    SCE_CHAIN_PHASE_WRITE = 0,
    SCE_CHAIN_PHASE_READ  = 1,
} sce_chain_phase_t;

typedef struct st_sce_chain_ctx
{
    volatile sce_chain_mode_t    mode;
    volatile sce_chain_phase_t   phase;
    const uint32_t * volatile    p_src;
    uint32_t * volatile          p_dest;
    volatile uint32_t * volatile p_reg;
    uint16_t                     chunk_words;
    sce_chain_callback_t         p_callback;
} sce_chain_ctx_t;

static sce_chain_ctx_t s_chain_ctx = { .mode = SCE_CHAIN_MODE_NONE };

static void sce_chain_complete(void);

#endif //(SCE_CFG_DTC_ENABLE) || (SCE_CFG_DMA_ENABLE)

/*******************************************************
 * The following are valid SCE lifecycle states:
 *
 * CM1(Lifecycle state)
 *
 * CM2(Lifecycle state)
 *
 * OEM(Lifecycle state)
 *
 * LCK_BOOT(Lifecycle state)
 *
 * RMA_REQ(Lifecycle state)
 *
 * RMA_ACK(Lifecycle state)
 *
 * RMA_RET(Lifecycle state)
 ****************************************************/

#define FSP_SCE_DLMMON_MASK    CRG_TOP_DLM_STATE_REG_DLM_STATE_Msk /* for lcs in stored in CRG_TOP->DLM_STATE_REG */

const uint32_t sce_oem_key_size[SCE_OEM_CMD_NUM] =
{
    SCE_OEM_KEY_SIZE_DUMMY_INST_DATA_WORD,
    SCE_OEM_KEY_SIZE_DUMMY_INST_DATA_WORD,
    SCE_OEM_KEY_SIZE_DUMMY_INST_DATA_WORD,
    SCE_OEM_KEY_SIZE_DUMMY_INST_DATA_WORD,
    SCE_OEM_KEY_SIZE_DUMMY_INST_DATA_WORD,
    SCE_OEM_KEY_SIZE_AES128_INST_DATA_WORD,
    SCE_OEM_KEY_SIZE_AES192_INST_DATA_WORD,
    SCE_OEM_KEY_SIZE_AES256_INST_DATA_WORD,
    SCE_OEM_KEY_SIZE_AES128_XTS_INST_DATA_WORD,
    SCE_OEM_KEY_SIZE_AES256_XTS_INST_DATA_WORD,
    SCE_OEM_KEY_SIZE_RSA1024_PUBLIC_KEY_INST_DATA_WORD,
    SCE_OEM_KEY_SIZE_RSA1024_PRIVATE_KEY_INST_DATA_WORD,
    SCE_OEM_KEY_SIZE_RSA2048_PUBLIC_KEY_INST_DATA_WORD,
    SCE_OEM_KEY_SIZE_RSA2048_PRIVATE_KEY_INST_DATA_WORD,
    SCE_OEM_KEY_SIZE_RSA3072_PUBLIC_KEY_INST_DATA_WORD,
    SCE_OEM_KEY_SIZE_RSA3072_PRIVATE_KEY_INST_DATA_WORD,
    SCE_OEM_KEY_SIZE_RSA4096_PUBLIC_KEY_INST_DATA_WORD,
    SCE_OEM_KEY_SIZE_RSA4096_PRIVATE_KEY_INST_DATA_WORD,
    SCE_OEM_KEY_SIZE_ECCP192_PUBLIC_KEY_INST_DATA_WORD,
    SCE_OEM_KEY_SIZE_ECCP192_PRIVATE_KEY_INST_DATA_WORD,
    SCE_OEM_KEY_SIZE_ECCP224_PUBLIC_KEY_INST_DATA_WORD,
    SCE_OEM_KEY_SIZE_ECCP224_PRIVATE_KEY_INST_DATA_WORD,
    SCE_OEM_KEY_SIZE_ECCP256_PUBLIC_KEY_INST_DATA_WORD,
    SCE_OEM_KEY_SIZE_ECCP256_PRIVATE_KEY_INST_DATA_WORD,
    SCE_OEM_KEY_SIZE_ECCP384_PUBLIC_KEY_INST_DATA_WORD,
    SCE_OEM_KEY_SIZE_ECCP384_PRIVATE_KEY_INST_DATA_WORD,
    SCE_OEM_KEY_SIZE_HMAC_SHA224_INST_DATA_WORD,
    SCE_OEM_KEY_SIZE_HMAC_SHA256_INST_DATA_WORD,
    SCE_OEM_KEY_SIZE_ECCP256R1_PUBLIC_KEY_INST_DATA_WORD,
    SCE_OEM_KEY_SIZE_ECCP256R1_PRIVATE_KEY_INST_DATA_WORD,
    SCE_OEM_KEY_SIZE_ECCP384R1_PUBLIC_KEY_INST_DATA_WORD,
    SCE_OEM_KEY_SIZE_ECCP384R1_PRIVATE_KEY_INST_DATA_WORD,
    SCE_OEM_KEY_SIZE_ECCP512R1_PUBLIC_KEY_INST_DATA_WORD,
    SCE_OEM_KEY_SIZE_ECCP512R1_PRIVATE_KEY_INST_DATA_WORD,
    SCE_OEM_KEY_SIZE_ECCSECP256K1_PUBLIC_KEY_INST_DATA_WORD,
    SCE_OEM_KEY_SIZE_ECCSECP256K1_PRIVATE_KEY_INST_DATA_WORD,
    SCE_OEM_KEY_SIZE_ECCP521_PUBLIC_KEY_INST_DATA_WORD,
    SCE_OEM_KEY_SIZE_ECCP521_PRIVATE_KEY_INST_DATA_WORD,
    SCE_OEM_KEY_SIZE_DUMMY_INST_DATA_WORD,
    SCE_OEM_KEY_SIZE_ECCED25519_PRIVATE_KEY_INST_DATA_WORD,
    SCE_OEM_KEY_SIZE_HMAC_SHA384_INST_DATA_WORD,
    SCE_OEM_KEY_SIZE_HMAC_SHA512_INST_DATA_WORD,
    SCE_OEM_KEY_SIZE_HMAC_SHA512_224_INST_DATA_WORD,
    SCE_OEM_KEY_SIZE_HMAC_SHA512_256_INST_DATA_WORD,
};

static trn_mode_t s_sce_adapt_pre_trn_mode = SCE_TRN_MODE_INVALID; //variable which reserve trn_mode.

/* FAULT FLOW CONTROL, Counter to track correctness of initialization execution path */
static volatile uint32_t s_sce_init_flow_counter = 0;
#if (SCE_CFG_DTC_ENABLE) || (SCE_CFG_DMA_ENABLE)
static fsp_err_t sce_transfer_open(sce_instance_ctrl_t * const p_ctrl);
static void sce_transfer_close(void);

 #if SCE_CFG_DTC_ENABLE
  void sce_elc_swevt_isr(void);
  void sce_dtc_wait_for_transfer_complete(void * p_ctrl);
 #elif SCE_CFG_DMA_ENABLE
  void sce_dma_rx_callback(dmac_callback_args_t * p_args);
  void sce_dma_tx_callback(dmac_callback_args_t * p_args);
 #endif
static fsp_err_t sce_transfer_configure (transfer_instance_t const * p_transfer, void * p_src, void * p_dest, uint16_t length);
#endif //(SCE_CFG_DTC_ENABLE) || (SCE_CFG_DMA_ENABLE)

static void r_sce_irq_cfg (sce_instance_ctrl_t * const p_ctrl, uint8_t const ipl, IRQn_Type const irq);
static void r_sce_irqs_cfg (sce_instance_ctrl_t * const p_ctrl, sce_cfg_t const * const p_cfg);
void sce_gen_isr (void);

static bool      pk_nb_busy         (void);
static void      pk_nb_clear        (void);
static void      pk_nb_arm_1out     (sce_pk_nb_kind_t kind, fsp_err_t (* p_wait_0)(void), fsp_err_t (* p_end)(uint32_t []), uint32_t * p_out);
static void      pk_nb_arm_3out     (fsp_err_t (* p_wait_0)(void), fsp_err_t (* p_end)(uint32_t [], uint32_t [], uint32_t []), uint32_t * p_out1, uint32_t * p_out2, uint32_t * p_out3);
static fsp_err_t pk_nb_call_end     (void);
static void      pk_nb_check_resume (void);

/* Find the lifecycle state load the hardware unique key */
/* returns fsp_err_t                                     */

fsp_err_t HW_SCE_HUK_Load_LCS (void)
{
    uint32_t lc_state = CRG_TOP->DLM_STATE_REG & FSP_SCE_DLMMON_MASK;
    uint32_t InData_SharedKeyIndex[1] = {0};
    InData_SharedKeyIndex[0] = R_BSP_SharedKeyIndexGet();

    return HW_SCE_LoadHukSub((const uint32_t *)&lc_state, (const uint32_t *) InData_SharedKeyIndex);
}

/* RSIP-E31B specific initialization functions */
/* returns fsp_err_t                      */

fsp_err_t HW_SCE_McuSpecificInitStart (sce_ctrl_t * const p_api_ctrl, sce_cfg_t const * const p_cfg)
{
    fsp_err_t iret = FSP_ERR_CRYPTO_SCE_FAIL;
    sce_instance_ctrl_t * p_ctrl = (sce_instance_ctrl_t *) p_api_ctrl;

    /* FAULT FLOW CONTROL, Reset flow counter at start of initialization sequence */
    s_sce_init_flow_counter = 0;
    if ((NULL != p_ctrl) && (NULL != p_cfg))
    {
        p_ctrl->p_cfg = p_cfg;

        HW_SCE_p_func088_lp_reset();
        HW_SCE_p_func089_lp_reset();
        pk_nb_clear();

        /* FAULT FLOW CONTROL, Parameter validation passed */
        s_sce_init_flow_counter += SCE_INIT_FLOW_STEP_PARAM_CHECK;
        bist_mode_t bist_mode_val = ((sce_extended_cfg_t *) p_ctrl->p_cfg->p_extend)->bist_mode;
        if(SCE_BIST_SKIP == bist_mode_val)
        {
            uint32_t bist_complement = ~((uint32_t)SCE_BIST_SKIP);
            FSP_ERROR_RETURN(~((uint32_t)bist_mode_val) == bist_complement, FSP_ERR_CRYPTO_SCE_FAIL);
            /* FAULT FLOW CONTROL, BIST decision verified */
            s_sce_init_flow_counter += SCE_INIT_FLOW_STEP_BIST_DECISION;
            /* Configure the interrupts. */
            RSIP_CTRL->RSIP_STATUS_REG   = 0x1ff; /* clear RSIP_CTRL->RSIP_STATUS_REG */
            RSIP_CTRL->RSIP_IRQ_MASK_REG = (uint32_t)SCE_IRQ_MASK_ALL;
            if((((sce_extended_cfg_t *) p_ctrl->p_cfg->p_extend)->gen_irq) >= 0)
            {
                R_BSP_IrqDisable(((sce_extended_cfg_t *) p_ctrl->p_cfg->p_extend)->gen_irq);
            }
            /* FAULT FLOW CONTROL, IRQ configuration done */
            s_sce_init_flow_counter += SCE_INIT_FLOW_STEP_IRQ_CONFIG;

            // power on the SCE module 
            HW_SCE_PowerOn();
            /* FAULT FLOW CONTROL, Power on done */
            s_sce_init_flow_counter += SCE_INIT_FLOW_STEP_POWER_ON;

            HW_SCE_SoftwareResetSub();
            /* FAULT FLOW CONTROL, Software reset done */
            s_sce_init_flow_counter += SCE_INIT_FLOW_STEP_SW_RESET;
            iret = HW_SCE_SelfCheck1WithoutLbistSub();
            /* FAULT FLOW CONTROL, Self-check 1 done */
            s_sce_init_flow_counter += SCE_INIT_FLOW_STEP_SELF_CHECK1;
            if (FSP_SUCCESS == iret)
            {
                p_ctrl->state = SCE_STATE_SELF_CHECK1_END;
            }
        }
        else if(SCE_BIST_EXE_NON_BLK == bist_mode_val)
        {
            uint32_t bist_complement = ~((uint32_t)SCE_BIST_EXE_NON_BLK);
            FSP_ERROR_RETURN(~((uint32_t)bist_mode_val) == bist_complement, FSP_ERR_CRYPTO_SCE_FAIL);
            /* FAULT FLOW CONTROL, BIST decision verified */
            s_sce_init_flow_counter += SCE_INIT_FLOW_STEP_BIST_DECISION;
            /* Configure the interrupts. */
            RSIP_CTRL->RSIP_STATUS_REG   = 0x1ff; /* clear RSIP_CTRL->RSIP_STATUS_REG */
            RSIP_CTRL->RSIP_IRQ_MASK_REG = (uint32_t)(SCE_IRQ_MASK_ALL & ~SCE_IRQ_MASK_LBIST_BUSY);
            FSP_ERROR_RETURN(((((sce_extended_cfg_t *) p_ctrl->p_cfg->p_extend)->gen_irq) >= 0), FSP_ERR_IRQ_BSP_DISABLED);
            r_sce_irqs_cfg(p_ctrl, p_cfg);
            R_BSP_IrqEnable(((sce_extended_cfg_t *) p_ctrl->p_cfg->p_extend)->gen_irq);
            /* FAULT FLOW CONTROL, IRQ configuration done */
            s_sce_init_flow_counter += SCE_INIT_FLOW_STEP_IRQ_CONFIG;

            // power on the SCE module 
            HW_SCE_PowerOn();
            /* FAULT FLOW CONTROL, Power on done */
            s_sce_init_flow_counter += SCE_INIT_FLOW_STEP_POWER_ON;

            HW_SCE_SoftwareResetSub();
            /* FAULT FLOW CONTROL, Software reset done */
            s_sce_init_flow_counter += SCE_INIT_FLOW_STEP_SW_RESET;
            iret = HW_SCE_SelfCheck1StartLbistSub();
            /* FAULT FLOW CONTROL, LBIST started (distinct from SELF_CHECK1 completion) */
            s_sce_init_flow_counter += SCE_INIT_FLOW_STEP_LBIST_START;
            p_ctrl->state = SCE_STATE_LBIST_BUSY;
        }
        else
        {
            uint32_t bist_complement = ~((uint32_t)SCE_BIST_EXE_BLK);
            FSP_ERROR_RETURN(~((uint32_t)bist_mode_val) == bist_complement, FSP_ERR_CRYPTO_SCE_FAIL);
            /* FAULT FLOW CONTROL, BIST decision verified */
            s_sce_init_flow_counter += SCE_INIT_FLOW_STEP_BIST_DECISION;
            /* Configure the interrupts. */
            RSIP_CTRL->RSIP_STATUS_REG   = 0x1ff; /* clear RSIP_CTRL->RSIP_STATUS_REG */
            RSIP_CTRL->RSIP_IRQ_MASK_REG = (uint32_t)SCE_IRQ_MASK_ALL;
            if((((sce_extended_cfg_t *) p_ctrl->p_cfg->p_extend)->gen_irq) >= 0)
            {
                R_BSP_IrqDisable(((sce_extended_cfg_t *) p_ctrl->p_cfg->p_extend)->gen_irq);
            }
            /* FAULT FLOW CONTROL, IRQ configuration done */
            s_sce_init_flow_counter += SCE_INIT_FLOW_STEP_IRQ_CONFIG;

            // power on the SCE module 
            HW_SCE_PowerOn();
            /* FAULT FLOW CONTROL, Power on done */
            s_sce_init_flow_counter += SCE_INIT_FLOW_STEP_POWER_ON;

            HW_SCE_SoftwareResetSub();
            /* FAULT FLOW CONTROL, Software reset done */
            s_sce_init_flow_counter += SCE_INIT_FLOW_STEP_SW_RESET;
            iret = HW_SCE_SelfCheck1Sub();
            /* FAULT FLOW CONTROL, Self-check 1 done */
            s_sce_init_flow_counter += SCE_INIT_FLOW_STEP_SELF_CHECK1;
            if (FSP_SUCCESS == iret)
            {
                p_ctrl->state = SCE_STATE_SELF_CHECK1_END;
            }
        }
    }

    /* FAULT FLOW CONTROL, Verify all initialization steps were executed.
     * SKIP/BLK path expects SCE_INIT_FLOW_CHECKPOINT_INIT_START_EXPECTED.
     * NON_BLK  path expects SCE_INIT_FLOW_CHECKPOINT_LBIST_START_EXPECTED. */
    if (FSP_SUCCESS == iret)
    {
        FSP_ERROR_RETURN((s_sce_init_flow_counter == SCE_INIT_FLOW_CHECKPOINT_INIT_START_EXPECTED) ||
                         (s_sce_init_flow_counter == SCE_INIT_FLOW_CHECKPOINT_LBIST_START_EXPECTED),
                         FSP_ERR_CRYPTO_SCE_FAIL);
    }

    return iret;
}

fsp_err_t HW_SCE_McuSpecificInitAfterLbist (sce_ctrl_t * const p_api_ctrl)
{
    fsp_err_t iret = FSP_ERR_CRYPTO_SCE_FAIL;
    sce_instance_ctrl_t * p_ctrl = (sce_instance_ctrl_t *) p_api_ctrl;

    if ((NULL != p_ctrl) && (NULL != p_ctrl->p_cfg) && (NULL != p_ctrl->p_cfg->p_extend) && (SCE_STATE_AFTER_LBIST == p_ctrl->state))
    {
        /* FAULT FLOW CONTROL, Verify previous steps completed (InitStart NON_BLK + handler LBIST completion) */
        FSP_ERROR_RETURN(s_sce_init_flow_counter == SCE_INIT_FLOW_CHECKPOINT_HANDLER_LBIST_EXPECTED, FSP_ERR_CRYPTO_SCE_FAIL);

        /* FAULT FLOW CONTROL, LBIST parameter check passed */
        s_sce_init_flow_counter += SCE_INIT_FLOW_STEP_LBIST_PARAM;
        /* Configure the interrupts. */
        RSIP_CTRL->RSIP_STATUS_REG   = 0x1ff; /* clear RSIP_CTRL->RSIP_STATUS_REG */
        RSIP_CTRL->RSIP_IRQ_MASK_REG = (uint32_t)SCE_IRQ_MASK_ALL;
        if((((sce_extended_cfg_t *) p_ctrl->p_cfg->p_extend)->gen_irq) >= 0)
        {
            R_BSP_IrqDisable(((sce_extended_cfg_t *) p_ctrl->p_cfg->p_extend)->gen_irq);
        }
        /* FAULT FLOW CONTROL, Post-LBIST IRQ configuration done */
        s_sce_init_flow_counter += SCE_INIT_FLOW_STEP_LBIST_IRQ;

        iret = HW_SCE_SelfCheck1AfterLbistSub();
        if (FSP_SUCCESS == iret)
        {
            /* FAULT FLOW CONTROL, Post-LBIST self-check done */
            s_sce_init_flow_counter += SCE_INIT_FLOW_STEP_LBIST_SC1;
            p_ctrl->state = SCE_STATE_SELF_CHECK1_END;
        }
    }

    /* FAULT FLOW CONTROL, Verify all AfterLbist steps were executed */
    if (FSP_SUCCESS == iret)
    {
        FSP_ERROR_RETURN(s_sce_init_flow_counter == SCE_INIT_FLOW_CHECKPOINT_AFTER_LBIST_EXPECTED, FSP_ERR_CRYPTO_SCE_FAIL);
    }

    return iret;
}

fsp_err_t HW_SCE_McuSpecificInitAfterSelfCheck1 (sce_ctrl_t * const p_api_ctrl)
{
    fsp_err_t iret = FSP_ERR_CRYPTO_SCE_FAIL;
    sce_instance_ctrl_t * p_ctrl = (sce_instance_ctrl_t *) p_api_ctrl;

    if ((NULL != p_ctrl) && (NULL != p_ctrl->p_cfg) && (NULL != p_ctrl->p_cfg->p_extend) && (SCE_STATE_SELF_CHECK1_END == p_ctrl->state))
    {
        sce_extended_cfg_t  * p_ext  = (sce_extended_cfg_t  *) p_ctrl->p_cfg->p_extend;
        /* FAULT FLOW CONTROL, Verify previous initialization steps completed. Accept either the direct path (SKIP/BLK) or the LBIST path (NON_BLK). */
        FSP_ERROR_RETURN((s_sce_init_flow_counter == SCE_INIT_FLOW_CHECKPOINT_INIT_START_EXPECTED) ||
                         (s_sce_init_flow_counter == SCE_INIT_FLOW_CHECKPOINT_AFTER_LBIST_EXPECTED),
                         FSP_ERR_CRYPTO_SCE_FAIL);

        /* FAULT FLOW CONTROL, SelfCheck1 parameter validation passed */
        s_sce_init_flow_counter += SCE_INIT_FLOW_STEP_SC1_PARAM;
        /* Configure the interrupts. */
        RSIP_CTRL->RSIP_STATUS_REG   = 0x1ff; /* clear RSIP_CTRL->RSIP_STATUS_REG */
        if(p_ext->gen_irq >= 0)
        {
            RSIP_CTRL->RSIP_IRQ_MASK_REG = (uint32_t)(p_ext->irq_mask);
            r_sce_irqs_cfg(p_ctrl, p_ctrl->p_cfg);
            R_BSP_IrqEnable(p_ext->gen_irq);
        }
        else
        {
            RSIP_CTRL->RSIP_IRQ_MASK_REG = (uint32_t)SCE_IRQ_MASK_ALL;
        }
        /* FAULT FLOW CONTROL, IRQ configuration done */
        s_sce_init_flow_counter += SCE_INIT_FLOW_STEP_SC1_IRQ;

        /* Change SCE to little endian mode */
        SCE->REG_18H = SCE_RSIP_LITTLE_ENDIAN_MODE;
        SCE->REG_1CH = SCE_RSIP_LITTLE_ENDIAN_MODE;
        /* FAULT FLOW CONTROL, Endian configuration done */
        s_sce_init_flow_counter += SCE_INIT_FLOW_STEP_SC1_ENDIAN;

 #if (SCE_CFG_DTC_ENABLE) || (SCE_CFG_DMA_ENABLE)
        iret = sce_transfer_open(p_ctrl);
        FSP_ERROR_RETURN(FSP_SUCCESS == iret, iret);
 #endif

        /* This check is moved from before the endian setting for the updated fastboot procedures */
        const uint32_t InData_Mode[1]  = {change_endian_long((uint32_t) (p_ext->trn_mode))};
        uint32_t       OutData_Mode[1] = {change_endian_long((uint32_t) (p_ext->trn_mode))};
        uint8_t const            * trn   = p_ext->trn_cb ? p_ext->trn_cb() : NULL;
        if((SCE_TRN_MODE_VERIFY == p_ext->trn_mode) || trn)
        {
            iret = HW_SCE_DRBGInstantiateSub ((const uint32_t *)InData_Mode, (const uint32_t *)trn, (uint32_t *)OutData_Mode);
            s_sce_adapt_pre_trn_mode = (trn_mode_t)change_endian_long((uint32_t) OutData_Mode[0]);
        }
        else
        {
            iret = FSP_ERR_INVALID_POINTER;
        }
        if (FSP_SUCCESS == iret)
        {
            /* FAULT FLOW CONTROL, DRBG instantiation done */
            s_sce_init_flow_counter += SCE_INIT_FLOW_STEP_SC1_DRBG;
            p_ctrl->state = SCE_STATE_SELF_CHECK2_END;
        }
    }

    if (FSP_SUCCESS == iret)
    {
        iret = HW_SCE_HUK_Load_LCS();
        if (FSP_SUCCESS == iret)
        {
            /* FAULT FLOW CONTROL, HUK load done */
            s_sce_init_flow_counter += SCE_INIT_FLOW_STEP_SC1_HUK;

            /* FAULT FLOW CONTROL, Verify entire initialization sequence completed correctly. Two valid paths: direct (SKIP/BLK) or via LBIST (NON_BLK). */
            FSP_ERROR_RETURN((s_sce_init_flow_counter == SCE_INIT_FLOW_CHECKPOINT_COMPLETE_EXPECTED) ||
                             (s_sce_init_flow_counter == SCE_INIT_FLOW_CHECKPOINT_COMPLETE_LBIST_EXPECTED),
                             FSP_ERR_CRYPTO_SCE_FAIL);

            p_ctrl->state = SCE_STATE_OPEN;
        }
    }

    return iret;
}

 fsp_err_t HW_SCE_Close(sce_ctrl_t * const p_api_ctrl)
{
    if (pk_nb_busy())
    {
        return FSP_ERR_CRYPTO_SCE_PROHIBIT_FUNCTION;
    }

 #if (SCE_CFG_DTC_ENABLE) || (SCE_CFG_DMA_ENABLE)
    sce_transfer_close();
 #endif

    sce_instance_ctrl_t * p_ctrl = (sce_instance_ctrl_t *) p_api_ctrl;
    if ((NULL != p_ctrl) && (NULL != p_ctrl->p_cfg) && (NULL != p_ctrl->p_cfg->p_extend) && ((((sce_extended_cfg_t *) p_ctrl->p_cfg->p_extend)->gen_irq) >= 0))
    {
        R_BSP_IrqDisable(((sce_extended_cfg_t *) p_ctrl->p_cfg->p_extend)->gen_irq);
    }

    HW_SCE_p_func088_lp_reset();
    HW_SCE_p_func089_lp_reset();
    pk_nb_clear();
    HW_SCE_SoftwareResetSub();
	HW_SCE_PowerOff();
    return FSP_SUCCESS;
}

fsp_err_t HW_SCE_DrbgTrnModeGet(trn_mode_t * const pre_trn_mode)
{
    *pre_trn_mode = s_sce_adapt_pre_trn_mode;

    return FSP_SUCCESS;
}

fsp_err_t HW_SCE_RNG_Read (uint32_t * OutData_Text)
{
    if (FSP_SUCCESS != HW_SCE_GenerateRandomNumberSub(OutData_Text))
    {
        return FSP_ERR_CRYPTO_SCE_FAIL;
    }

    return FSP_SUCCESS;
}

fsp_err_t HW_SCE_GenerateOemKeyIndexPrivate (const sce_oem_key_type_t key_type,
                                             const sce_oem_cmd_t      cmd,
                                             const uint8_t          * encrypted_provisioning_key,
                                             const uint8_t          * iv,
                                             const uint8_t          * encrypted_oem_key,
                                             uint32_t               * key_index)
{
    uint32_t   indata_key_type[1]                     = {0};
    uint32_t   indata_cmd[1]                          = {0};
    uint32_t   install_key_ring_index[1]              = {0};

    indata_key_type[0]        = change_endian_long((uint32_t)key_type);
    indata_cmd[0]             = change_endian_long((uint32_t)cmd);
    install_key_ring_index[0] = R_BSP_InstallKeyRingIndexGet();

    if(cmd < SCE_OEM_CMD_NUM)
    {
        if((SCE_OEM_KEY_TYPE_PLAIN == key_type) && (SCE_OEM_KEY_SIZE_DUMMY_INST_DATA_WORD != sce_oem_key_size[cmd]))
        {
            INST_DATA_SIZE = (int32_t)(sce_oem_key_size[cmd] - 4U);
        }
        else
        {
            INST_DATA_SIZE = (int32_t)sce_oem_key_size[cmd];
        }
        KEY_INDEX_SIZE     = (int32_t)(sce_oem_key_size[cmd] + 1U);
    }
    else
    {
        return FSP_ERR_CRYPTO_SCE_FAIL;
    }

    /* Casting uint32_t pointer is used for address. */
    return HW_SCE_GenerateOemKeyIndexSub(indata_key_type,
                                         indata_cmd,
                                         install_key_ring_index,
                                         (uint32_t *) encrypted_provisioning_key,
                                         (uint32_t *) iv,
										 (uint32_t *) encrypted_oem_key,
                                         key_index);
}

fsp_err_t HW_SCE_Aes128EncryptDecryptInitSubAdaptor (const uint32_t InData_KeyMode[],
                                              const uint32_t InData_Cmd[],
                                              const uint32_t InData_KeyIndex[],
                                              const uint32_t InData_Key[],
                                              const uint32_t InData_IV[])
{
    return HW_SCE_Aes128EncryptDecryptInitSub(InData_KeyMode, InData_Cmd, InData_KeyIndex, InData_Key, InData_IV);
}

fsp_err_t HW_SCE_Aes256EncryptDecryptInitSubAdaptor (const uint32_t InData_KeyMode[],
                                              const uint32_t InData_Cmd[],
                                              const uint32_t InData_KeyIndex[],
                                              const uint32_t InData_Key[],
                                              const uint32_t InData_IV[])
{
    return HW_SCE_Aes256EncryptDecryptInitSub(InData_KeyMode, InData_Cmd, InData_KeyIndex, InData_Key, InData_IV);
}

fsp_err_t HW_SCE_Aes128CmacInit(const uint32_t InData_KeyType[], const uint32_t InData_KeyIndex[])
{
    return HW_SCE_Aes128CmacInitSub(InData_KeyType, InData_KeyIndex, InData_KeyIndex);
}

fsp_err_t HW_SCE_Aes192CmacInit(const uint32_t InData_KeyType[], const uint32_t InData_KeyIndex[])
{
    FSP_PARAMETER_NOT_USED (InData_KeyType);
    FSP_PARAMETER_NOT_USED (InData_KeyIndex);
    return FSP_ERR_UNSUPPORTED;
}

fsp_err_t HW_SCE_Aes256CmacInit(const uint32_t InData_KeyType[], const uint32_t InData_KeyIndex[])
{
    return HW_SCE_Aes256CmacInitSub(InData_KeyType, InData_KeyIndex, InData_KeyIndex);
}

void HW_SCE_Aes128CmacUpdate(const uint32_t InData_Text[], const uint32_t MAX_CNT)
{
    HW_SCE_Aes128CmacUpdateSub(InData_Text, MAX_CNT);
}

void HW_SCE_Aes192CmacUpdate(const uint32_t InData_Text[], const uint32_t MAX_CNT)
{
    FSP_PARAMETER_NOT_USED (InData_Text);
    FSP_PARAMETER_NOT_USED (MAX_CNT);
}

fsp_err_t HW_SCE_Aes192EncryptDecryptInitSub (const uint32_t * InData_Cmd,
                                              const uint32_t * InData_KeyIndex,
                                              const uint32_t * InData_IV)
{
    FSP_PARAMETER_NOT_USED(InData_Cmd);
    FSP_PARAMETER_NOT_USED(InData_KeyIndex);
    FSP_PARAMETER_NOT_USED(InData_IV);

    return FSP_ERR_UNSUPPORTED;
}

void HW_SCE_Aes192EncryptDecryptUpdateSub (const uint32_t * InData_Text, uint32_t * OutData_Text,
                                           const uint32_t MAX_CNT)
{
    FSP_PARAMETER_NOT_USED(InData_Text);
    FSP_PARAMETER_NOT_USED(OutData_Text);
    FSP_PARAMETER_NOT_USED(MAX_CNT);
}

fsp_err_t HW_SCE_Aes192EncryptDecryptFinalSub (void)
{
    return FSP_ERR_UNSUPPORTED;
}

void HW_SCE_Aes256CmacUpdate(const uint32_t InData_Text[], const uint32_t MAX_CNT)
{
    HW_SCE_Aes256CmacUpdateSub(InData_Text, MAX_CNT);
}

fsp_err_t HW_SCE_Aes128CmacFinal(const uint32_t InData_Cmd[],
                                 const uint32_t InData_Text[],
                                 const uint32_t InData_DataT[],
                                 const uint32_t InData_DataTLen[],
                                 uint32_t       OutData_DataT[])
{
    return HW_SCE_Aes128CmacFinalSub(InData_Cmd, InData_Text, InData_DataT, InData_DataTLen, OutData_DataT);
}

fsp_err_t HW_SCE_Aes192CmacFinal(const uint32_t InData_Cmd[],
                                 const uint32_t InData_Text[],
                                 const uint32_t InData_DataT[],
                                 const uint32_t InData_DataTLen[],
                                 uint32_t       OutData_DataT[])
{
    FSP_PARAMETER_NOT_USED (InData_Cmd);
    FSP_PARAMETER_NOT_USED (InData_Text);
    FSP_PARAMETER_NOT_USED (InData_DataT);
    FSP_PARAMETER_NOT_USED (InData_DataTLen);
    FSP_PARAMETER_NOT_USED (OutData_DataT);
    return FSP_ERR_UNSUPPORTED;
}

fsp_err_t HW_SCE_Aes256CmacFinal(const uint32_t InData_Cmd[],
                                 const uint32_t InData_Text[],
                                 const uint32_t InData_DataT[],
                                 const uint32_t InData_DataTLen[],
                                 uint32_t       OutData_DataT[])
{
    return HW_SCE_Aes256CmacFinalSub(InData_Cmd, InData_Text, InData_DataT, InData_DataTLen, OutData_DataT);
}

fsp_err_t HW_SCE_Aes128GcmEncryptInitSubGeneral (uint32_t * InData_KeyType,
                                                 uint32_t * InData_DataType, 
                                                 uint32_t * InData_Cmd, 
                                                 uint32_t * InData_KeyIndex, 
                                                 uint32_t * InData_IV, 
                                                 uint32_t * InData_SeqNum)
{
    FSP_PARAMETER_NOT_USED(InData_DataType);
    FSP_PARAMETER_NOT_USED(InData_Cmd);
    FSP_PARAMETER_NOT_USED(InData_SeqNum);
    return (HW_SCE_Aes128GcmEncryptInitSub (InData_KeyType, InData_KeyIndex, InData_KeyIndex, InData_IV));
}

fsp_err_t HW_SCE_Aes128GcmDecryptInitSubGeneral (uint32_t * InData_KeyType,
                                                 uint32_t * InData_DataType,
                                                 uint32_t * InData_Cmd,
                                                 uint32_t * InData_KeyIndex,
                                                 uint32_t * InData_IV,
                                                 uint32_t * InData_SeqNum)
{
    FSP_PARAMETER_NOT_USED(InData_DataType);
    FSP_PARAMETER_NOT_USED(InData_Cmd);
    FSP_PARAMETER_NOT_USED(InData_SeqNum);
    return (HW_SCE_Aes128GcmDecryptInitSub (InData_KeyType, InData_KeyIndex, InData_KeyIndex, InData_IV));
}

fsp_err_t HW_SCE_Aes192GcmEncryptInitSub (const uint32_t InData_KeyIndex[], const uint32_t InData_IV[])
{
    FSP_PARAMETER_NOT_USED(InData_KeyIndex);
    FSP_PARAMETER_NOT_USED(InData_IV);
    return FSP_ERR_UNSUPPORTED;
}

fsp_err_t HW_SCE_Aes192GcmEncryptFinalSub(const uint32_t *InData_Text, const uint32_t *InData_TextLen, 
        const uint32_t *InData_DataALen, uint32_t *OutData_Text, uint32_t *OutData_DataT)
{
    FSP_PARAMETER_NOT_USED(InData_Text);
    FSP_PARAMETER_NOT_USED(OutData_Text);
    FSP_PARAMETER_NOT_USED(InData_DataALen);
    FSP_PARAMETER_NOT_USED(InData_TextLen);
    FSP_PARAMETER_NOT_USED(OutData_DataT);
    return FSP_ERR_UNSUPPORTED;
}

void HW_SCE_Aes192GcmEncryptUpdateSub(const uint32_t *InData_Text, uint32_t *OutData_Text, const uint32_t MAX_CNT)
{
    FSP_PARAMETER_NOT_USED(InData_Text);
    FSP_PARAMETER_NOT_USED(OutData_Text);
    FSP_PARAMETER_NOT_USED(MAX_CNT);
}

fsp_err_t HW_SCE_Aes192GcmEncryptInitSubGeneral (uint32_t * InData_KeyType,
                                                 uint32_t * InData_DataType,
                                                 uint32_t * InData_Cmd,
                                                 uint32_t * InData_KeyIndex,
                                                 uint32_t * InData_IV,
                                                 uint32_t * InData_SeqNum)
{
    FSP_PARAMETER_NOT_USED(InData_KeyType);
    FSP_PARAMETER_NOT_USED(InData_DataType);
    FSP_PARAMETER_NOT_USED(InData_Cmd);
    FSP_PARAMETER_NOT_USED(InData_SeqNum);

    return HW_SCE_Aes192GcmEncryptInitSub(InData_KeyIndex, InData_IV);
}

fsp_err_t HW_SCE_Aes192GcmDecryptInitSubGeneral (uint32_t * InData_KeyType,
                                                 uint32_t * InData_DataType,
                                                 uint32_t * InData_Cmd,
                                                 uint32_t * InData_KeyIndex,
                                                 uint32_t * InData_IV,
                                                 uint32_t * InData_SeqNum)
{
    FSP_PARAMETER_NOT_USED(InData_KeyType);
    FSP_PARAMETER_NOT_USED(InData_DataType);
    FSP_PARAMETER_NOT_USED(InData_Cmd);
    FSP_PARAMETER_NOT_USED(InData_SeqNum);

    return HW_SCE_Aes192GcmDecryptInitSub(InData_KeyIndex, InData_IV);
}

void HW_SCE_Aes192GcmEncryptUpdateAADSub(const uint32_t *InData_DataA, const uint32_t MAX_CNT)
{
    FSP_PARAMETER_NOT_USED(InData_DataA);
    FSP_PARAMETER_NOT_USED(MAX_CNT);
}

void HW_SCE_Aes192GcmEncryptUpdateTransitionSub(void)
{

}

fsp_err_t HW_SCE_Aes256GcmEncryptInitSubGeneral (uint32_t * InData_KeyType,
                                                 uint32_t * InData_DataType,
                                                 uint32_t * InData_Cmd,
                                                 uint32_t * InData_KeyIndex,
                                                 uint32_t * InData_IV,
                                                 uint32_t * InData_SeqNum)
{
    FSP_PARAMETER_NOT_USED(InData_DataType);
    FSP_PARAMETER_NOT_USED(InData_Cmd);
    FSP_PARAMETER_NOT_USED(InData_SeqNum);
    return HW_SCE_Aes256GcmEncryptInitSub(InData_KeyType, InData_KeyIndex, InData_KeyIndex, InData_IV);
}

fsp_err_t HW_SCE_Aes256GcmDecryptInitSubGeneral (uint32_t * InData_KeyType,
                                                 uint32_t * InData_DataType,
                                                 uint32_t * InData_Cmd,
                                                 uint32_t * InData_KeyIndex,
                                                 uint32_t * InData_IV,
                                                 uint32_t * InData_SeqNum)
{
    FSP_PARAMETER_NOT_USED(InData_DataType);
    FSP_PARAMETER_NOT_USED(InData_Cmd);
    FSP_PARAMETER_NOT_USED(InData_SeqNum);
    return HW_SCE_Aes256GcmDecryptInitSub(InData_KeyType, InData_KeyIndex, InData_KeyIndex, InData_IV);
}

fsp_err_t HW_SCE_Aes128CcmEncryptInitSubGeneral (uint32_t InData_KeyType[],
                                                 uint32_t InData_DataType[],
                                                 uint32_t InData_Cmd[],
                                                 uint32_t InData_TextLen[],
                                                 uint32_t InData_KeyIndex[],
                                                 uint32_t InData_IV[],
                                                 uint32_t InData_Header[],
                                                 uint32_t InData_SeqNum[],
                                                 uint32_t Header_Len)
{
    FSP_PARAMETER_NOT_USED(InData_DataType);
    FSP_PARAMETER_NOT_USED(InData_Cmd);
    FSP_PARAMETER_NOT_USED(InData_SeqNum);
    FSP_PARAMETER_NOT_USED(InData_TextLen);
    return (HW_SCE_Aes128CcmEncryptInitSub(InData_KeyType, InData_KeyIndex, InData_KeyIndex, InData_IV, InData_Header, Header_Len));
}

fsp_err_t HW_SCE_Aes192GcmDecryptInitSub(uint32_t *InData_KeyIndex, uint32_t *InData_IV)
{
    FSP_PARAMETER_NOT_USED(InData_KeyIndex);
    FSP_PARAMETER_NOT_USED(InData_IV);
    return FSP_ERR_UNSUPPORTED;
}

 fsp_err_t HW_SCE_Aes192CcmEncryptInitSubGeneral (uint32_t InData_KeyType[],
                                                  uint32_t InData_DataType[],
                                                  uint32_t InData_Cmd[],
                                                  uint32_t InData_TextLen[],
                                                  uint32_t InData_KeyIndex[],
                                                  uint32_t InData_IV[],
                                                  uint32_t InData_Header[],
                                                  uint32_t InData_SeqNum[],
                                                  uint32_t Header_Len)
 {
    FSP_PARAMETER_NOT_USED(InData_KeyType);
    FSP_PARAMETER_NOT_USED(InData_DataType);
    FSP_PARAMETER_NOT_USED(InData_Cmd);
    FSP_PARAMETER_NOT_USED(InData_TextLen);
    FSP_PARAMETER_NOT_USED(InData_KeyIndex);
    FSP_PARAMETER_NOT_USED(InData_IV);
    FSP_PARAMETER_NOT_USED(InData_Header);
    FSP_PARAMETER_NOT_USED(InData_SeqNum);
    FSP_PARAMETER_NOT_USED(Header_Len);
    return FSP_ERR_UNSUPPORTED;
 }

 void HW_SCE_Aes192CcmEncryptUpdateSub(const uint32_t *InData_Text, uint32_t *OutData_Text, const uint32_t MAX_CNT)
 {
     FSP_PARAMETER_NOT_USED(InData_Text);
     FSP_PARAMETER_NOT_USED(OutData_Text);
     FSP_PARAMETER_NOT_USED(MAX_CNT);
 }

 void HW_SCE_Aes192CcmDecryptUpdateSub(const uint32_t *InData_Text, uint32_t *OutData_Text, const uint32_t MAX_CNT)
 {
     FSP_PARAMETER_NOT_USED(InData_Text);
     FSP_PARAMETER_NOT_USED(OutData_Text);
     FSP_PARAMETER_NOT_USED(MAX_CNT);
 }

 fsp_err_t HW_SCE_Aes192CcmEncryptFinalSub(const uint32_t *InData_Text, const uint32_t *InData_TextLen, uint32_t *OutData_Text, uint32_t *OutData_MAC)
 {
     FSP_PARAMETER_NOT_USED(InData_TextLen);
     FSP_PARAMETER_NOT_USED(InData_Text);
     FSP_PARAMETER_NOT_USED(OutData_Text);
     FSP_PARAMETER_NOT_USED(OutData_MAC);
     return FSP_ERR_UNSUPPORTED;
 }

 fsp_err_t HW_SCE_Aes192CcmDecryptFinalSub(const uint32_t *InData_Text, const uint32_t *InData_TextLen, const uint32_t *InData_MAC, const uint32_t *InData_MACLength, uint32_t *OutData_Text)
 {
     FSP_PARAMETER_NOT_USED(InData_Text);
     FSP_PARAMETER_NOT_USED(InData_TextLen);
     FSP_PARAMETER_NOT_USED(InData_MAC);
     FSP_PARAMETER_NOT_USED(InData_MACLength);
     FSP_PARAMETER_NOT_USED(OutData_Text);
     return FSP_ERR_UNSUPPORTED;
 }

fsp_err_t HW_SCE_Aes256CcmEncryptInitSubGeneral (uint32_t InData_KeyType[],
                                                 uint32_t InData_DataType[],
                                                 uint32_t InData_Cmd[],
                                                 uint32_t InData_TextLen[],
                                                 uint32_t InData_KeyIndex[],
                                                 uint32_t InData_IV[],
                                                 uint32_t InData_Header[],
                                                 uint32_t InData_SeqNum[],
                                                 uint32_t Header_Len)
{
    FSP_PARAMETER_NOT_USED(InData_DataType);
    FSP_PARAMETER_NOT_USED(InData_Cmd);
    FSP_PARAMETER_NOT_USED(InData_TextLen);
    FSP_PARAMETER_NOT_USED(InData_SeqNum);
    return (HW_SCE_Aes256CcmEncryptInitSub(InData_KeyType, InData_KeyIndex, InData_KeyIndex, InData_IV, InData_Header, Header_Len));
}

fsp_err_t HW_SCE_Aes128CcmDecryptInitSubGeneral (uint32_t InData_KeyType[],
                                                 uint32_t InData_DataType[],
                                                 uint32_t InData_Cmd[],
                                                 uint32_t InData_TextLen[],
                                                 uint32_t InData_MACLength[],
                                                 uint32_t InData_KeyIndex[],
                                                 uint32_t InData_IV[],
                                                 uint32_t InData_Header[],
                                                 uint32_t InData_SeqNum[],
                                                 uint32_t Header_Len)
{
    FSP_PARAMETER_NOT_USED(InData_DataType);
    FSP_PARAMETER_NOT_USED(InData_Cmd);
    FSP_PARAMETER_NOT_USED(InData_SeqNum);
    FSP_PARAMETER_NOT_USED(InData_TextLen);
    FSP_PARAMETER_NOT_USED(InData_MACLength);
    return (HW_SCE_Aes128CcmDecryptInitSub(InData_KeyType, InData_KeyIndex, InData_KeyIndex, InData_IV, InData_Header, Header_Len));
}

 fsp_err_t HW_SCE_Aes192CcmDecryptInitSubGeneral (uint32_t InData_KeyType[],
                                                  uint32_t InData_DataType[],
                                                  uint32_t InData_Cmd[],
                                                  uint32_t InData_TextLen[],
                                                  uint32_t InData_MACLength[],
                                                  uint32_t InData_KeyIndex[],
                                                  uint32_t InData_IV[],
                                                  uint32_t InData_Header[],
                                                  uint32_t InData_SeqNum[],
                                                  uint32_t Header_Len)
 {
    FSP_PARAMETER_NOT_USED(InData_KeyType);
    FSP_PARAMETER_NOT_USED(InData_DataType);
    FSP_PARAMETER_NOT_USED(InData_Cmd);
    FSP_PARAMETER_NOT_USED(InData_TextLen);
    FSP_PARAMETER_NOT_USED(InData_MACLength);
    FSP_PARAMETER_NOT_USED(InData_KeyIndex);
    FSP_PARAMETER_NOT_USED(InData_IV);
    FSP_PARAMETER_NOT_USED(InData_Header);
    FSP_PARAMETER_NOT_USED(InData_SeqNum);
    FSP_PARAMETER_NOT_USED(Header_Len);
    return FSP_ERR_UNSUPPORTED;
 }

fsp_err_t HW_SCE_Aes256CcmDecryptInitSubGeneral (uint32_t InData_KeyType[],
                                                 uint32_t InData_DataType[],
                                                 uint32_t InData_Cmd[],
                                                 uint32_t InData_TextLen[],
                                                 uint32_t InData_MACLength[],
                                                 uint32_t InData_KeyIndex[],
                                                 uint32_t InData_IV[],
                                                 uint32_t InData_Header[],
                                                 uint32_t InData_SeqNum[],
                                                 uint32_t Header_Len)
{
    FSP_PARAMETER_NOT_USED(InData_DataType);
    FSP_PARAMETER_NOT_USED(InData_Cmd);
    FSP_PARAMETER_NOT_USED(InData_TextLen);
    FSP_PARAMETER_NOT_USED(InData_MACLength);
    FSP_PARAMETER_NOT_USED(InData_SeqNum);
    return (HW_SCE_Aes256CcmDecryptInitSub(InData_KeyType, InData_KeyIndex, InData_KeyIndex, InData_IV, InData_Header, Header_Len));
}

fsp_err_t HW_SCE_Aes128CcmEncryptFinalSubGeneral (const uint32_t *InData_Text, const uint32_t *InData_TextLen, uint32_t *OutData_Text, uint32_t *OutData_MAC)
{
    return (HW_SCE_Aes128CcmEncryptFinalSub(InData_Text, InData_TextLen, OutData_Text, OutData_MAC));
}

fsp_err_t HW_SCE_Aes192EncryptDecryptInitSubAdaptor (const uint32_t InData_KeyMode[],
		                                             const uint32_t InData_Cmd[],
		                                             const uint32_t InData_KeyIndex[],
		                                             const uint32_t InData_Key[],
		                                             const uint32_t InData_IV[])
{
    FSP_PARAMETER_NOT_USED(InData_KeyMode);
    FSP_PARAMETER_NOT_USED(InData_Cmd);
    FSP_PARAMETER_NOT_USED(InData_KeyIndex);
    FSP_PARAMETER_NOT_USED(InData_Key);
    FSP_PARAMETER_NOT_USED(InData_IV);
    return FSP_ERR_UNSUPPORTED;
}

fsp_err_t HW_SCE_Aes128CcmDecryptFinalSubGeneral(const uint32_t *InData_Text, 
                                                 const uint32_t *InData_TextLen, 
                                                 const uint32_t *InData_MAC, 
                                                 const uint32_t *InData_MACLength, 
                                                 uint32_t *OutData_Text)
{
    return (HW_SCE_Aes128CcmDecryptFinalSub(InData_Text, InData_TextLen, InData_MAC, InData_MACLength, OutData_Text));
}

fsp_err_t HW_SCE_Aes128XtsEncryptInitSubGeneral (const uint32_t InData_KeyMode[],
                                                 const uint32_t InData_KeyIndex[],
                                                 const uint32_t InData_Key[],
                                                 const uint32_t InData_IV[])
{
    return HW_SCE_Aes128XtsEncryptInitSub(InData_KeyMode, InData_KeyIndex, InData_Key, InData_IV);
}

fsp_err_t HW_SCE_Aes128XtsDecryptInitSubGeneral (const uint32_t InData_KeyMode[],
                                                 const uint32_t InData_KeyIndex[],
                                                 const uint32_t InData_Key[],
                                                 const uint32_t InData_IV[])
{
    return HW_SCE_Aes128XtsDecryptInitSub(InData_KeyMode, InData_KeyIndex, InData_Key, InData_IV);
}

fsp_err_t HW_SCE_Aes256XtsEncryptInitSubGeneral (const uint32_t InData_KeyMode[],
                                                 const uint32_t InData_KeyIndex[],
                                                 const uint32_t InData_Key[],
                                                 const uint32_t InData_IV[])
{
    return HW_SCE_Aes256XtsEncryptInitSub(InData_KeyMode, InData_KeyIndex, InData_Key, InData_IV);
}

fsp_err_t HW_SCE_Aes256XtsDecryptInitSubGeneral (const uint32_t InData_KeyMode[],
                                                 const uint32_t InData_KeyIndex[],
                                                 const uint32_t InData_Key[],
                                                 const uint32_t InData_IV[])
{
    return HW_SCE_Aes256XtsDecryptInitSub(InData_KeyMode, InData_KeyIndex, InData_Key, InData_IV);
}

fsp_err_t HW_SCE_Ecc256ScalarMultiplicationSubAdaptor(const uint32_t InData_CurveType[],
                                                      const uint32_t InData_Cmd[],
                                                      const uint32_t InData_KeyIndex[],
                                                      const uint32_t InData_PubKey[],
                                                      const uint32_t InData_DomainParam[],
                                                      uint32_t OutData_R[])
{
    return (HW_SCE_Ecc256ScalarMultiplicationSub(InData_CurveType, InData_Cmd, InData_KeyIndex, InData_KeyIndex, InData_PubKey, InData_DomainParam, OutData_R));
}

fsp_err_t HW_SCE_Ecc384ScalarMultiplicationSubAdaptor(const uint32_t InData_CurveType[],
                                                      const uint32_t InData_Cmd[],
                                                      const uint32_t InData_KeyIndex[],
                                                      const uint32_t InData_PubKey[],
                                                      const uint32_t InData_DomainParam[],
                                                      uint32_t OutData_R[])
{
    return (HW_SCE_Ecc384ScalarMultiplicationSub(InData_CurveType, InData_Cmd, InData_KeyIndex, InData_KeyIndex, InData_PubKey, InData_DomainParam, OutData_R));
}

fsp_err_t HW_SCE_Ecc521ScalarMultiplicationSubAdaptor(const uint32_t InData_CurveType[],
                                                      const uint32_t InData_Cmd[],
                                                      const uint32_t InData_KeyIndex[],
                                                      const uint32_t InData_PubKey[],
                                                      const uint32_t InData_DomainParam[],
                                                      uint32_t OutData_R[])
{
    FSP_PARAMETER_NOT_USED(InData_CurveType);
    FSP_PARAMETER_NOT_USED(InData_Cmd);
    FSP_PARAMETER_NOT_USED(InData_KeyIndex);
    FSP_PARAMETER_NOT_USED(InData_PubKey);
    FSP_PARAMETER_NOT_USED(InData_DomainParam);
    FSP_PARAMETER_NOT_USED(OutData_R);
    return FSP_ERR_UNSUPPORTED;
}

fsp_err_t HW_SCE_EcdsaSignatureGenerateSubAdaptor(const uint32_t InData_CurveType[],
                                                  const uint32_t InData_Cmd[],
                                                  const uint32_t InData_KeyIndex[],
                                                  const uint32_t InData_MsgDgst[],
                                                  const uint32_t InData_DomainParam[],
                                                  uint32_t OutData_Signature[])
{
    return (HW_SCE_EcdsaSignatureGenerateSub(InData_CurveType, InData_Cmd, InData_KeyIndex, InData_KeyIndex, InData_MsgDgst, InData_DomainParam, OutData_Signature));
}

fsp_err_t HW_SCE_EcdsaP384SignatureGenerateSubAdaptor(const uint32_t InData_CurveType[],
                                                      const uint32_t InData_KeyIndex[],
                                                      const uint32_t InData_MsgDgst[],
                                                      const uint32_t InData_DomainParam[],
                                                      uint32_t OutData_Signature[])
{
    uint32_t indata_key_mode[1] = {0};
    indata_key_mode[0] = SCE_OEM_KEY_TYPE_ENCRYPTED;
    return HW_SCE_EcdsaP384SignatureGenerateSub(InData_CurveType,
                                                indata_key_mode,
                                                InData_KeyIndex,
                                                InData_KeyIndex,
                                                InData_MsgDgst,
                                                InData_DomainParam,
                                                OutData_Signature);
}

fsp_err_t HW_SCE_EcdsaP521SignatureGenerateSubAdaptor(const uint32_t InData_CurveType[],
                                                      const uint32_t InData_KeyIndex[],
                                                      const uint32_t InData_MsgDgst[],
                                                      const uint32_t InData_DomainParam[],
                                                      uint32_t OutData_Signature[])
{
    FSP_PARAMETER_NOT_USED(InData_CurveType);
    FSP_PARAMETER_NOT_USED(InData_KeyIndex);
    FSP_PARAMETER_NOT_USED(InData_MsgDgst);
    FSP_PARAMETER_NOT_USED(InData_DomainParam);
    FSP_PARAMETER_NOT_USED(OutData_Signature);
    return FSP_ERR_UNSUPPORTED;
}

fsp_err_t HW_SCE_EcdsaSignatureVerificationSubAdaptor(const uint32_t InData_CurveType[],
                                                  const uint32_t InData_Cmd[],
                                                  const uint32_t InData_KeyIndex[],
                                                  const uint32_t InData_MsgDgst[],
                                                  const uint32_t InData_Signature[],
                                                  const uint32_t InData_DomainParam[])
{
    FSP_PARAMETER_NOT_USED(InData_Cmd);

    return (HW_SCE_EcdsaSignatureVerificationSub(InData_CurveType, InData_KeyIndex, InData_MsgDgst, InData_Signature, InData_DomainParam));
}

fsp_err_t HW_SCE_EcdsaP384SignatureVerificationSubAdaptor(const uint32_t InData_CurveType[],
                                                          const uint32_t InData_KeyIndex[],
                                                          const uint32_t InData_MsgDgst[],
                                                          const uint32_t InData_Signature[],
                                                          const uint32_t InData_DomainParam[])
{
    return HW_SCE_EcdsaP384SignatureVerificationSub(InData_CurveType,
                                                    InData_KeyIndex,
                                                    InData_MsgDgst,
                                                    InData_Signature,
                                                    InData_DomainParam);
}

fsp_err_t HW_SCE_EcdsaP521SignatureVerificationSubAdaptor(const uint32_t InData_CurveType[],
                                                          const uint32_t InData_KeyIndex[],
                                                          const uint32_t InData_MsgDgst[],
                                                          const uint32_t InData_Signature[],
                                                          const uint32_t InData_DomainParam[])
{
    FSP_PARAMETER_NOT_USED(InData_CurveType);
    FSP_PARAMETER_NOT_USED(InData_KeyIndex);
    FSP_PARAMETER_NOT_USED(InData_MsgDgst);
    FSP_PARAMETER_NOT_USED(InData_Signature);
    FSP_PARAMETER_NOT_USED(InData_DomainParam);
    return FSP_ERR_UNSUPPORTED;
}

fsp_err_t HW_SCE_GenerateEccRandomKeyIndexSubAdaptor(const uint32_t *InData_CurveType,
                                                     const uint32_t *InData_Cmd,
                                                     const uint32_t *InData_KeyType,
                                                     const uint32_t InData_DomainParam[],
                                                     uint32_t *OutData_PubKeyIndex,
                                                     uint32_t *OutData_PubKey,
                                                     uint32_t *OutData_PrivKeyIndex,
                                                     uint32_t *OutData_PrivKey)
{
    FSP_PARAMETER_NOT_USED (InData_Cmd);
    FSP_PARAMETER_NOT_USED(OutData_PubKeyIndex);
    return (HW_SCE_GenerateEccRandomKeyIndexSub(InData_KeyType, InData_CurveType, InData_DomainParam, OutData_PubKey, OutData_PrivKeyIndex, OutData_PrivKey));
}

fsp_err_t HW_SCE_GenerateEccP384RandomKeyIndexSubAdaptor(const uint32_t *InData_CurveType,
                                                         const uint32_t *InData_KeyType,
                                                         const uint32_t InData_DomainParam[],
                                                         uint32_t *OutData_PubKeyIndex,
                                                         uint32_t *OutData_PubKey,
                                                         uint32_t *OutData_PrivKeyIndex,
                                                         uint32_t *OutData_PrivKey)
{
    FSP_PARAMETER_NOT_USED(OutData_PubKeyIndex);

    return HW_SCE_GenerateEccP384RandomKeyIndexSub(InData_KeyType,
                                                   InData_CurveType,
                                                   InData_DomainParam,
                                                   OutData_PubKey,
                                                   OutData_PrivKeyIndex,
                                                   OutData_PrivKey);
}

fsp_err_t HW_SCE_GenerateRsa2048RandomKeyIndexSub(uint32_t MAX_CNT, 
                                                  uint32_t *InData_KeyType,
                                                  uint32_t *OutData_PubKeyIndex,
                                                  uint32_t *OutData_PubKey,
                                                  uint32_t *OutData_PrivKeyIndex,
                                                  uint32_t *OutData_PrivKey)
{
    FSP_PARAMETER_NOT_USED(MAX_CNT);
    FSP_PARAMETER_NOT_USED(InData_KeyType);
    FSP_PARAMETER_NOT_USED(OutData_PubKeyIndex);
    FSP_PARAMETER_NOT_USED(OutData_PubKey);
    FSP_PARAMETER_NOT_USED(OutData_PrivKeyIndex);
    FSP_PARAMETER_NOT_USED(OutData_PrivKey);
    return FSP_ERR_UNSUPPORTED;
}

fsp_err_t HW_SCE_Aes192GcmDecryptFinalSub (const uint32_t InData_Text[],
                                           const uint32_t InData_TextLen[],
                                           const uint32_t InData_DataALen[],
                                           const uint32_t InData_DataT[],
                                           const uint32_t InData_DataTLen[],
                                           uint32_t       OutData_Text[])
{
	FSP_PARAMETER_NOT_USED (InData_Text);
	FSP_PARAMETER_NOT_USED (InData_TextLen);
	FSP_PARAMETER_NOT_USED (InData_DataALen);
	FSP_PARAMETER_NOT_USED (InData_DataT);
	FSP_PARAMETER_NOT_USED (InData_DataTLen);
	FSP_PARAMETER_NOT_USED (OutData_Text);

	return FSP_ERR_UNSUPPORTED;
}

void HW_SCE_Aes192GcmDecryptUpdateAADSub (const uint32_t InData_DataA[], const uint32_t MAX_CNT)
{
	FSP_PARAMETER_NOT_USED(InData_DataA);
	FSP_PARAMETER_NOT_USED(MAX_CNT);
}

void HW_SCE_Aes192GcmDecryptUpdateSub (const uint32_t InData_Text[], uint32_t OutData_Text[], const uint32_t MAX_CNT)
{
	FSP_PARAMETER_NOT_USED (InData_Text);
	FSP_PARAMETER_NOT_USED (OutData_Text);
	FSP_PARAMETER_NOT_USED (MAX_CNT);
}

void HW_SCE_Aes192GcmDecryptUpdateTransitionSub (void)
{
}

fsp_err_t HW_SCE_EccEd25519ScalarMultiplicationSubAdaptor(const uint32_t InData_CurveType[],
                                                      const uint32_t InData_Cmd[],
                                                      const uint32_t InData_KeyIndex[],
                                                      const uint32_t InData_PubKey[],
                                                      const uint32_t InData_DomainParam[],
                                                      uint32_t OutData_R[])
{
    FSP_PARAMETER_NOT_USED(InData_CurveType);
    return (HW_SCE_Ed25519ScalarMultiplicationSub(InData_Cmd, InData_KeyIndex, InData_KeyIndex, InData_PubKey, InData_DomainParam, OutData_R));
}
fsp_err_t HW_SCE_ShaGenerateMessageDigestSub (const uint32_t InData_HashType[],
                                                     const uint32_t InData_Cmd[],
                                                     const uint32_t InData_Msg[],
                                                     const uint32_t InData_MsgLen[],
                                                     const uint32_t InData_State[],
                                                     uint32_t OutData_MsgDigest[],
                                                     uint32_t OutData_State[],
                                                     const uint32_t MAX_CNT)
{
    switch (InData_Cmd[0])
    {
    case SCE_OEM_CMD_HASH_ONESHOT:
        if (FSP_SUCCESS != HW_SCE_ShaGenerateMessageDigestInitSub(InData_HashType, InData_MsgLen))
        {
            return FSP_ERR_CRYPTO_RSIP_FAIL;
        }
        return (HW_SCE_ShaGenerateMessageDigestFinalSub(InData_Msg, OutData_MsgDigest, MAX_CNT));
        break;
    case SCE_OEM_CMD_HASH_INIT_TO_SUSPEND:
        if (FSP_SUCCESS != HW_SCE_ShaGenerateMessageDigestInitSub(InData_HashType, InData_MsgLen))
        {
            return FSP_ERR_CRYPTO_RSIP_FAIL;
        }
        if (FSP_SUCCESS != HW_SCE_ShaGenerateMessageDigestUpdateSub(InData_Msg, MAX_CNT))
        {
            return FSP_ERR_CRYPTO_RSIP_FAIL;
        }
        return (HW_SCE_ShaGenerateMessageDigestSuspendSub(OutData_State));
        break;
    case SCE_OEM_CMD_HASH_RESUME_TO_SUSPEND:
        if (FSP_SUCCESS != HW_SCE_ShaGenerateMessageDigestResumeSub(InData_HashType, InData_State))
        {
            return FSP_ERR_CRYPTO_RSIP_FAIL;
        }
        if (FSP_SUCCESS != HW_SCE_ShaGenerateMessageDigestUpdateSub(InData_Msg, MAX_CNT))
        {
            return FSP_ERR_CRYPTO_RSIP_FAIL;
        }
        return (HW_SCE_ShaGenerateMessageDigestSuspendSub(OutData_State));
        break;
    case SCE_OEM_CMD_HASH_RESUME_TO_FINAL:
        if (FSP_SUCCESS != HW_SCE_ShaGenerateMessageDigestResumeSub(InData_HashType, InData_State))
        {
            return FSP_ERR_CRYPTO_RSIP_FAIL;
        }
        return (HW_SCE_ShaGenerateMessageDigestFinalSub(InData_Msg, OutData_MsgDigest, MAX_CNT));
        break;

    case SCE_OEM_CMD_HASH_INIT:
        return HW_SCE_ShaGenerateMessageDigestInitSub(InData_HashType, InData_MsgLen);
        break;
    case SCE_OEM_CMD_HASH_UPDATE:
        return HW_SCE_ShaGenerateMessageDigestUpdateSub(InData_Msg, MAX_CNT);
        break;
    case SCE_OEM_CMD_HASH_SUSPEND:
        return HW_SCE_ShaGenerateMessageDigestSuspendSub(OutData_State);
        break;
    case SCE_OEM_CMD_HASH_RESUME:
        return HW_SCE_ShaGenerateMessageDigestResumeSub(InData_HashType, InData_State);
    case SCE_OEM_CMD_HASH_FINAL:
        return HW_SCE_ShaGenerateMessageDigestFinalSub(InData_Msg, OutData_MsgDigest, MAX_CNT);
        break;

    default:
        return FSP_ERR_CRYPTO_RSIP_FAIL;
        break;
    }
}

fsp_err_t HW_SCE_QSPIC_DOTFKeyLoad(uint32_t InData_KeyMode[], const uint32_t InData_KeyIndex[], const uint32_t InData_Key[])
{
    InData_KeyMode[0] = change_endian_long(InData_KeyMode[0]);
    return (HW_SCE_Aes256OutputKeyForDotfSub((const uint32_t *)InData_KeyMode, InData_KeyIndex, InData_Key));
}

#if defined(__ARMCC_VERSION) || defined(__ICCARM__)
typedef void (BSP_CMSE_NONSECURE_CALL * sce_prv_ns_callback)(sce_callback_args_t * p_args);
#elif defined(__GNUC__)
typedef BSP_CMSE_NONSECURE_CALL void (*volatile sce_prv_ns_callback)(sce_callback_args_t * p_args);
#endif

/*******************************************************************************************************************//**
 * Updates the user callback and has option of providing memory for callback structure.
 *
 * @retval  FSP_SUCCESS                  Callback updated successfully.
 * @retval  FSP_ERR_ASSERTION            A required pointer is NULL.
 * @retval  FSP_ERR_NOT_OPEN             The control block has not been opened.
 * @retval  FSP_ERR_NO_CALLBACK_MEMORY   p_callback is non-secure and p_callback_memory is either secure or NULL.
 **********************************************************************************************************************/
fsp_err_t HW_SCE_CallbackSet (sce_ctrl_t * const          p_api_ctrl,
                             void (                    * p_callback)(sce_callback_args_t *),
                             void const * const          p_context,
                             sce_callback_args_t * const p_callback_memory)
{
    sce_instance_ctrl_t * p_ctrl = (sce_instance_ctrl_t *) p_api_ctrl;

    if (!(p_ctrl))
    {
        return FSP_ERR_ASSERTION;
    }
    if (!(p_callback))
    {
        return FSP_ERR_ASSERTION;
    }
    if (!(SCE_STATE_OPEN == p_ctrl->state))
    {
        return FSP_ERR_NOT_OPEN;
    }

#if BSP_TZ_SECURE_BUILD

    /* Get security state of p_callback */
    bool callback_is_secure =
        (NULL == cmse_check_address_range((void *) p_callback, sizeof(void *), CMSE_AU_NONSECURE));

    /* In secure projects, p_callback_memory must be provided in non-secure space if p_callback is non-secure */
    sce_callback_args_t * const p_callback_memory_checked = cmse_check_pointed_object(p_callback_memory,
                                                                                       CMSE_AU_NONSECURE);
    if (!(callback_is_secure || (NULL != p_callback_memory_checked)))
    {
        return FSP_ERR_NO_CALLBACK_MEMORY;
    }
#endif

    /* Store callback and context */
#if BSP_TZ_SECURE_BUILD
    p_ctrl->p_callback        = callback_is_secure ? p_callback : (void (*)(sce_callback_args_t *))cmse_nsfptr_create(p_callback);
#else
    p_ctrl->p_callback        = p_callback;
#endif
    p_ctrl->p_context         = p_context;
    p_ctrl->p_callback_memory = p_callback_memory;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************/ /**
 * Calls user callback.
 *
 * @param[in]     p_ctrl     Pointer to SCE instance control block
 * @param[in]     event      Event code
 **********************************************************************************************************************/
static void r_sce_call_callback (sce_instance_ctrl_t * p_ctrl, sce_event_t event)
{
    sce_callback_args_t args;

    /* Store callback arguments in memory provided by user if available.
     * This allows callback arguments to be stored in non-secure memory so
     * they can be accessed by a non-secure callback function. */
    sce_callback_args_t * p_args = p_ctrl->p_callback_memory;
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
        sce_prv_ns_callback p_callback = (sce_prv_ns_callback) (p_ctrl->p_callback);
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

typedef struct st_sce_pk_nb_ctx
{
    volatile sce_pk_nb_kind_t  kind;
    volatile sce_pk_nb_phase_t phase;
    fsp_err_t (* p_wait_0)(void);
    union
    {
        fsp_err_t (* p_end_1out)(uint32_t []);
        fsp_err_t (* p_end_3out)(uint32_t [], uint32_t [], uint32_t []);
    } p_end;
    uint32_t          * p_out1;
    uint32_t          * p_out2;
    uint32_t          * p_out3;
    volatile fsp_err_t  result;
} sce_pk_nb_ctx_t;

static sce_pk_nb_ctx_t gs_pk_nb_ctx =
{
    .kind   = SCE_PK_NB_KIND_NONE,
    .phase  = SCE_PK_NB_PHASE_NONE,
    .result = FSP_ERR_CRYPTO_SCE_PROHIBIT_FUNCTION,
};

static bool pk_nb_busy (void)
{
    return SCE_PK_NB_KIND_NONE != gs_pk_nb_ctx.kind;
}

static void pk_nb_clear (void)
{
    gs_pk_nb_ctx.phase            = SCE_PK_NB_PHASE_NONE;
    gs_pk_nb_ctx.kind             = SCE_PK_NB_KIND_NONE;
    gs_pk_nb_ctx.p_wait_0         = NULL;
    gs_pk_nb_ctx.p_end.p_end_3out = NULL;
    gs_pk_nb_ctx.p_out1           = NULL;
    gs_pk_nb_ctx.p_out2           = NULL;
    gs_pk_nb_ctx.p_out3           = NULL;
    gs_pk_nb_ctx.result           = FSP_ERR_CRYPTO_SCE_PROHIBIT_FUNCTION;
}

static void pk_nb_arm_1out (sce_pk_nb_kind_t kind,
                            fsp_err_t (* p_wait_0)(void),
                            fsp_err_t (* p_end)(uint32_t []),
                            uint32_t * p_out)
{
    gs_pk_nb_ctx.p_wait_0          = p_wait_0;
    gs_pk_nb_ctx.p_end.p_end_1out  = p_end;
    gs_pk_nb_ctx.p_out1            = p_out;
    gs_pk_nb_ctx.result            = FSP_ERR_CRYPTO_SCE_LONG_POLLING_BUSY;
    gs_pk_nb_ctx.kind              = kind;

    gs_pk_nb_ctx.phase = SCE_PK_NB_PHASE_WAIT_0;
}

static void pk_nb_arm_3out (fsp_err_t (* p_wait_0)(void),
                            fsp_err_t (* p_end)(uint32_t [], uint32_t [], uint32_t []),
                            uint32_t * p_out1,
                            uint32_t * p_out2,
                            uint32_t * p_out3)
{
    gs_pk_nb_ctx.p_wait_0         = p_wait_0;
    gs_pk_nb_ctx.p_end.p_end_3out = p_end;
    gs_pk_nb_ctx.p_out1           = p_out1;
    gs_pk_nb_ctx.p_out2           = p_out2;
    gs_pk_nb_ctx.p_out3           = p_out3;
    gs_pk_nb_ctx.result           = FSP_ERR_CRYPTO_SCE_LONG_POLLING_BUSY;
    gs_pk_nb_ctx.kind             = SCE_PK_NB_KIND_KEY_PAIR_GENERATE;

    gs_pk_nb_ctx.phase = SCE_PK_NB_PHASE_WAIT_0;
}

static fsp_err_t pk_nb_call_end (void)
{
    switch (gs_pk_nb_ctx.kind)
    {
        case SCE_PK_NB_KIND_SCALAR_MULT:
        case SCE_PK_NB_KIND_ECDSA_SIGN:
        {
            return gs_pk_nb_ctx.p_end.p_end_1out(gs_pk_nb_ctx.p_out1);
        }

        case SCE_PK_NB_KIND_KEY_PAIR_GENERATE:
        {
            return gs_pk_nb_ctx.p_end.p_end_3out(gs_pk_nb_ctx.p_out1, gs_pk_nb_ctx.p_out2, gs_pk_nb_ctx.p_out3);
        }

        default:
        {
            return FSP_ERR_CRYPTO_SCE_FAIL;
        }
    }
}

static void pk_nb_check_resume (void)
{
    if (SCE_PK_NB_PHASE_NONE == gs_pk_nb_ctx.phase)
    {
        return;
    }

    bool const long_plg_unmasked = (0U == (RSIP_CTRL->RSIP_IRQ_MASK_REG & (uint32_t) SCE_IRQ_MASK_LONG_PLG));
    bool const in_isr            = (0U != __get_IPSR());

    if (in_isr != long_plg_unmasked)
    {
        return;
    }

    fsp_err_t err = gs_pk_nb_ctx.p_wait_0();

    if ((FSP_ERR_CRYPTO_SCE_LONG_POLLING_BUSY == err) || (FSP_ERR_CRYPTO_SCE_PROHIBIT_FUNCTION == err))
    {
        return;
    }

    if (FSP_SUCCESS == err)
    {
        err = pk_nb_call_end();
    }

    pk_nb_clear();
    gs_pk_nb_ctx.result = err;
}

fsp_err_t HW_SCE_PkNbKindPhaseResultGet (sce_pk_nb_kind_t * p_kind, sce_pk_nb_phase_t * p_phase, fsp_err_t * p_result)
{
    if ((NULL == p_kind) || (NULL == p_phase) || (NULL == p_result))
    {
        return FSP_ERR_INVALID_POINTER;
    }

    *p_kind   = gs_pk_nb_ctx.kind;
    *p_phase  = gs_pk_nb_ctx.phase;
    *p_result = gs_pk_nb_ctx.result;
    return FSP_SUCCESS;
}

fsp_err_t HW_SCE_PkNbCheckResume (fsp_err_t * p_result)
{
    if (NULL == p_result)
    {
        return FSP_ERR_INVALID_POINTER;
    }

    if (!pk_nb_busy())
    {
        return FSP_ERR_CRYPTO_SCE_PROHIBIT_FUNCTION;
    }

    pk_nb_check_resume();

    if (SCE_PK_NB_PHASE_NONE != gs_pk_nb_ctx.phase)
    {
        return FSP_ERR_CRYPTO_SCE_LONG_POLLING_BUSY;
    }

    *p_result = gs_pk_nb_ctx.result;

    return FSP_SUCCESS;
}

fsp_err_t HW_SCE_Ecc256ScalarMultiplicationSubNonBlocking (const uint32_t InData_CurveType[],
                                                           const uint32_t InData_KeyMode[],
                                                           const uint32_t InData_KeyIndex[],
                                                           const uint32_t InData_Key[],
                                                           const uint32_t InData_PubKey[],
                                                           const uint32_t InData_DomainParam[],
                                                           uint32_t       OutData_R[])
{
    if (pk_nb_busy())
    {
        return FSP_ERR_CRYPTO_SCE_PROHIBIT_FUNCTION;
    }

    pk_nb_arm_1out(SCE_PK_NB_KIND_SCALAR_MULT,
                   HW_SCE_Ecc256ScalarMultiplicationSubWait0,
                   HW_SCE_Ecc256ScalarMultiplicationSubEnd,
                   OutData_R);

    fsp_err_t err = HW_SCE_Ecc256ScalarMultiplicationSubStart(InData_CurveType,
                                                              InData_KeyMode,
                                                              InData_KeyIndex,
                                                              InData_Key,
                                                              InData_PubKey,
                                                              InData_DomainParam);

    if (FSP_ERR_CRYPTO_SCE_LONG_POLLING_BUSY != err)
    {
        pk_nb_clear();
    }

    return err;
}

fsp_err_t HW_SCE_Ecc384ScalarMultiplicationSubNonBlocking (const uint32_t InData_CurveType[],
                                                           const uint32_t InData_KeyMode[],
                                                           const uint32_t InData_KeyIndex[],
                                                           const uint32_t InData_Key[],
                                                           const uint32_t InData_PubKey[],
                                                           const uint32_t InData_DomainParam[],
                                                           uint32_t       OutData_R[])
{
    if (pk_nb_busy())
    {
        return FSP_ERR_CRYPTO_SCE_PROHIBIT_FUNCTION;
    }

    pk_nb_arm_1out(SCE_PK_NB_KIND_SCALAR_MULT,
                   HW_SCE_Ecc384ScalarMultiplicationSubWait0,
                   HW_SCE_Ecc384ScalarMultiplicationSubEnd,
                   OutData_R);

    fsp_err_t err = HW_SCE_Ecc384ScalarMultiplicationSubStart(InData_CurveType,
                                                              InData_KeyMode,
                                                              InData_KeyIndex,
                                                              InData_Key,
                                                              InData_PubKey,
                                                              InData_DomainParam);

    if (FSP_ERR_CRYPTO_SCE_LONG_POLLING_BUSY != err)
    {
        pk_nb_clear();
    }

    return err;
}

fsp_err_t HW_SCE_EcdsaSignatureGenerateSubNonBlocking (const uint32_t InData_CurveType[],
                                                       const uint32_t InData_KeyMode[],
                                                       const uint32_t InData_KeyIndex[],
                                                       const uint32_t InData_Key[],
                                                       const uint32_t InData_MsgDgst[],
                                                       const uint32_t InData_DomainParam[],
                                                       uint32_t       OutData_Signature[])
{
    if (pk_nb_busy())
    {
        return FSP_ERR_CRYPTO_SCE_PROHIBIT_FUNCTION;
    }

    pk_nb_arm_1out(SCE_PK_NB_KIND_ECDSA_SIGN,
                   HW_SCE_EcdsaSignatureGenerateSubWait0,
                   HW_SCE_EcdsaSignatureGenerateSubEnd,
                   OutData_Signature);

    fsp_err_t err = HW_SCE_EcdsaSignatureGenerateSubStart(InData_CurveType,
                                                          InData_KeyMode,
                                                          InData_KeyIndex,
                                                          InData_Key,
                                                          InData_MsgDgst,
                                                          InData_DomainParam);

    if (FSP_ERR_CRYPTO_SCE_LONG_POLLING_BUSY != err)
    {
        pk_nb_clear();
    }

    return err;
}

fsp_err_t HW_SCE_EcdsaP384SignatureGenerateSubNonBlocking (const uint32_t InData_CurveType[],
                                                           const uint32_t InData_KeyMode[],
                                                           const uint32_t InData_KeyIndex[],
                                                           const uint32_t InData_Key[],
                                                           const uint32_t InData_MsgDgst[],
                                                           const uint32_t InData_DomainParam[],
                                                           uint32_t       OutData_Signature[])
{
    if (pk_nb_busy())
    {
        return FSP_ERR_CRYPTO_SCE_PROHIBIT_FUNCTION;
    }

    pk_nb_arm_1out(SCE_PK_NB_KIND_ECDSA_SIGN,
                   HW_SCE_EcdsaP384SignatureGenerateSubWait0,
                   HW_SCE_EcdsaP384SignatureGenerateSubEnd,
                   OutData_Signature);

    fsp_err_t err = HW_SCE_EcdsaP384SignatureGenerateSubStart(InData_CurveType,
                                                              InData_KeyMode,
                                                              InData_KeyIndex,
                                                              InData_Key,
                                                              InData_MsgDgst,
                                                              InData_DomainParam);

    if (FSP_ERR_CRYPTO_SCE_LONG_POLLING_BUSY != err)
    {
        pk_nb_clear();
    }

    return err;
}

fsp_err_t HW_SCE_GenerateEccRandomKeyIndexSubNonBlocking (const uint32_t InData_KeyMode[],
                                                          const uint32_t InData_CurveType[],
                                                          const uint32_t InData_DomainParam[],
                                                          uint32_t       OutData_PubKey[],
                                                          uint32_t       OutData_PrivKeyIndex[],
                                                          uint32_t       OutData_PrivKey[])
{
    if (pk_nb_busy())
    {
        return FSP_ERR_CRYPTO_SCE_PROHIBIT_FUNCTION;
    }

    pk_nb_arm_3out(HW_SCE_GenerateEccRandomKeyIndexSubWait0,
                   HW_SCE_GenerateEccRandomKeyIndexSubEnd,
                   OutData_PubKey,
                   OutData_PrivKeyIndex,
                   OutData_PrivKey);

    fsp_err_t err = HW_SCE_GenerateEccRandomKeyIndexSubStart(InData_KeyMode, InData_CurveType, InData_DomainParam);

    if (FSP_ERR_CRYPTO_SCE_LONG_POLLING_BUSY != err)
    {
        pk_nb_clear();
    }

    return err;
}

fsp_err_t HW_SCE_GenerateEccP384RandomKeyIndexSubNonBlocking (const uint32_t InData_KeyMode[],
                                                              const uint32_t InData_CurveType[],
                                                              const uint32_t InData_DomainParam[],
                                                              uint32_t       OutData_PubKey[],
                                                              uint32_t       OutData_PrivKeyIndex[],
                                                              uint32_t       OutData_PrivKey[])
{
    if (pk_nb_busy())
    {
        return FSP_ERR_CRYPTO_SCE_PROHIBIT_FUNCTION;
    }

    pk_nb_arm_3out(HW_SCE_GenerateEccP384RandomKeyIndexSubWait0,
                   HW_SCE_GenerateEccP384RandomKeyIndexSubEnd,
                   OutData_PubKey,
                   OutData_PrivKeyIndex,
                   OutData_PrivKey);

    fsp_err_t err = HW_SCE_GenerateEccP384RandomKeyIndexSubStart(InData_KeyMode, InData_CurveType, InData_DomainParam);

    if (FSP_ERR_CRYPTO_SCE_LONG_POLLING_BUSY != err)
    {
        pk_nb_clear();
    }

    return err;
}

/*******************************************************************************************************************//**
 * interrupt processing for SCE. When an interrupt fires, the user callback function is called if it is
 * registered in R_SCE_CallbackSet() with the event code that triggered the interrupt.
 **********************************************************************************************************************/
static void r_sce_handler (sce_instance_ctrl_t * const p_ctrl)
{
    /* Read RSIP_CTRL->RSIP_STATUS_REG to define interrupt source */
    volatile uint32_t mask;
    volatile uint32_t prestatus;
    volatile uint32_t status;
    sce_event_t events = 0;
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
        p_ctrl->state = SCE_STATE_AFTER_LBIST;

        /* FAULT FLOW CONTROL, LBIST completed in ISR, increment counter */
        s_sce_init_flow_counter += SCE_INIT_FLOW_STEP_HANDLER_LBIST;

        HW_SCE_McuSpecificInitAfterLbist((sce_ctrl_t * const)p_ctrl);
    }
    if(prestatus & RSIP_CTRL_RSIP_STATUS_REG_RSIP_PATHCTRL0_STATUS_Msk)
    {
        RSIP_CTRL->RSIP_IRQ_MASK_REG |= RSIP_CTRL_RSIP_IRQ_MASK_REG_RSIP_SEC_DBG_MASK_Msk;
    }
    pk_nb_check_resume();

    events |= (sce_event_t)((fall & RSIP_CTRL_RSIP_STATUS_REG_RSIP_ROM_OK_STATUS_Msk)                  |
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
        r_sce_call_callback(p_ctrl, events);
    }
}

/*******************************************************************************************************************//**
 * Sets interrupt priority and initializes vector info.
 *
 * @param[in]  p_ctrl                    Pointer to driver control block
 * @param[in]  ipl                       Interrupt priority level
 * @param[in]  irq                       IRQ number for this interrupt
 **********************************************************************************************************************/
static void r_sce_irq_cfg (sce_instance_ctrl_t * const p_ctrl, uint8_t const ipl, IRQn_Type const irq)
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
 * @param[in]  p_ctrl                    Pointer to SCE instance control block
 * @param[in]  p_cfg                     Pointer to SCE specific configuration structure
 **********************************************************************************************************************/
static void r_sce_irqs_cfg (sce_instance_ctrl_t * const p_ctrl, sce_cfg_t const * const p_cfg)
{
    r_sce_irq_cfg(p_ctrl,
                 ((sce_extended_cfg_t *) p_cfg->p_extend)->gen_ipl,
                 ((sce_extended_cfg_t *) p_cfg->p_extend)->gen_irq);
}

/*******************************************************************************************************************//**
 * Generic interrupt processing. When a generic interrupt fires, RSIP_CTRL->RSIP_STATUS_REG is
 * read to define the interrupt source to call respective isr
 **********************************************************************************************************************/
void sce_gen_isr (void)
{
    /* Save context if RTOS is used */
    FSP_CONTEXT_SAVE;

    IRQn_Type irq = R_FSP_CurrentIrqGet();

    /* Recover ISR context saved in open. */
    sce_instance_ctrl_t * p_ctrl = (sce_instance_ctrl_t *) R_FSP_IsrContextGet(irq);

    /* Clear pending IRQ to make sure it doesn't fire again after exiting */
    R_BSP_IrqStatusClear(irq);

    r_sce_handler(p_ctrl);

    /* Restore context if RTOS is used */
    FSP_CONTEXT_RESTORE;
}

#if (SCE_CFG_DTC_ENABLE) || (SCE_CFG_DMA_ENABLE)
/*******************************************************************************************************************//**
 * RSIP related transfer drivers
 **********************************************************************************************************************/
fsp_err_t hw_sce_read_configure  (volatile uint32_t * src, uint32_t * dest, uint16_t const word_num)
{
    fsp_err_t err;
  #if SCE_CFG_DMA_ENABLE
    s_dma_rx_endflg = false;
  #elif SCE_CFG_DTC_ENABLE
    s_elc_swevt_rx_cnt = word_num;
  #endif
    s_p_extended_cfg->p_transfer_rx->p_cfg->p_info->transfer_settings_word = (uint32_t)SCE_RX_TRANSFER_SETTINGS;
    err = sce_transfer_configure (s_p_extended_cfg->p_transfer_rx, (void *)src, (void *)dest, word_num);
    return err;
}

fsp_err_t hw_sce_write_configure (const uint32_t * src, volatile uint32_t * dest, uint16_t const word_num)
{
    fsp_err_t err;
  #if SCE_CFG_DMA_ENABLE
    s_dma_tx_endflg = false;
  #elif SCE_CFG_DTC_ENABLE
    s_elc_swevt_tx_cnt = word_num;
  #endif
    s_p_extended_cfg->p_transfer_tx->p_cfg->p_info->transfer_settings_word = (uint32_t)SCE_TX_TRANSFER_SETTINGS;
    err = sce_transfer_configure (s_p_extended_cfg->p_transfer_tx, (void *)src, (void *)dest, word_num);
    return err;
}

fsp_err_t hw_sce_read_start(void)
{
    fsp_err_t err;
    err = s_p_extended_cfg->p_transfer_rx->p_api->enable(s_p_extended_cfg->p_transfer_rx->p_ctrl);
    FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
  #if SCE_CFG_DTC_ENABLE
    err = s_p_extended_cfg->p_elc->p_api->enable(s_p_extended_cfg->p_elc->p_ctrl);
    FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
    err = s_p_extended_cfg->p_elc->p_api->softwareEventGenerate(s_p_extended_cfg->p_elc->p_ctrl, s_p_extended_cfg->elc_swevt_rx_num);
    FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
  #endif
    return err;
}

fsp_err_t hw_sce_write_start(void)
{
    fsp_err_t err;
    err = s_p_extended_cfg->p_transfer_tx->p_api->enable(s_p_extended_cfg->p_transfer_tx->p_ctrl);
    FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
#if SCE_CFG_DTC_ENABLE
    err = s_p_extended_cfg->p_elc->p_api->enable(s_p_extended_cfg->p_elc->p_ctrl);
    FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
    err = s_p_extended_cfg->p_elc->p_api->softwareEventGenerate(s_p_extended_cfg->p_elc->p_ctrl, s_p_extended_cfg->elc_swevt_tx_num);
    FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
#endif
    return err;
}

void hw_sce_read_wait(void)
{
  #if SCE_CFG_DMA_ENABLE
    while(!s_dma_rx_endflg);
  #elif SCE_CFG_DTC_ENABLE
    while(s_elc_swevt_rx_cnt);
    /* Wait for current transfer to finish. */
    sce_dtc_wait_for_transfer_complete(s_p_extended_cfg->p_transfer_rx->p_ctrl);
  #endif
}

void hw_sce_write_wait(void)
{
  #if SCE_CFG_DMA_ENABLE
    while(!s_dma_tx_endflg);
  #elif SCE_CFG_DTC_ENABLE
    while(s_elc_swevt_tx_cnt);
    /* Wait for current transfer to finish. */
    sce_dtc_wait_for_transfer_complete(s_p_extended_cfg->p_transfer_tx->p_ctrl);
  #endif
}

static fsp_err_t sce_transfer_open(sce_instance_ctrl_t * const p_ctrl)
{
	s_p_extended_cfg = (sce_extended_cfg_t *) (p_ctrl->p_cfg->p_extend);
    fsp_err_t err = FSP_ERR_INVALID_ADDRESS;
    if (NULL != s_p_extended_cfg)
    {
        /* Open the handles for the transfer interfaces. */
        if (NULL != s_p_extended_cfg->p_transfer_rx)
        {
            if(0 == ((TRANSFER_INSTANCE_CTRL_T *)(s_p_extended_cfg->p_transfer_rx->p_ctrl))->open)
            {
  #if SCE_CFG_DMA_ENABLE
                s_p_extended_cfg->p_transfer_rx->p_cfg->p_info->transfer_settings_word = (uint32_t)SCE_RX_TRANSFER_SETTINGS;
  #elif SCE_CFG_DTC_ENABLE
                s_p_extended_cfg->p_transfer_rx->p_cfg->p_info->length = 1;
  #endif
                err = s_p_extended_cfg->p_transfer_rx->p_api->open(s_p_extended_cfg->p_transfer_rx->p_ctrl, s_p_extended_cfg->p_transfer_rx->p_cfg);
                FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
            }
            else
            {
                err = FSP_SUCCESS;
            }
  #if SCE_CFG_DMA_ENABLE
            err = s_p_extended_cfg->p_transfer_rx->p_api->callbackSet(s_p_extended_cfg->p_transfer_rx->p_ctrl, sce_dma_rx_callback, NULL, NULL);
            FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
  #endif
        }

        if (NULL != s_p_extended_cfg->p_transfer_tx)
        {
            if(0 == ((TRANSFER_INSTANCE_CTRL_T *)(s_p_extended_cfg->p_transfer_tx->p_ctrl))->open)
            {
  #if SCE_CFG_DMA_ENABLE
                s_p_extended_cfg->p_transfer_tx->p_cfg->p_info->transfer_settings_word = (uint32_t)SCE_TX_TRANSFER_SETTINGS;
  #elif SCE_CFG_DTC_ENABLE
                s_p_extended_cfg->p_transfer_tx->p_cfg->p_info->length = 1;
  #endif
                err = s_p_extended_cfg->p_transfer_tx->p_api->open(s_p_extended_cfg->p_transfer_tx->p_ctrl, s_p_extended_cfg->p_transfer_tx->p_cfg);
                FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
            }
            else
            {
                err = FSP_SUCCESS;
            }
  #if SCE_CFG_DMA_ENABLE
            err = s_p_extended_cfg->p_transfer_tx->p_api->callbackSet(s_p_extended_cfg->p_transfer_tx->p_ctrl, sce_dma_tx_callback, NULL, NULL);
            FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
  #endif
        }

  #if SCE_CFG_DTC_ENABLE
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

static void sce_transfer_close(void)
{
    if (NULL != s_p_extended_cfg)
    {
        /* Close the handles for the transfer interfaces. */
  #if SCE_CFG_DTC_ENABLE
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

#if SCE_CFG_DTC_ENABLE
void sce_elc_swevt_isr(void)
{
    /* Save context if RTOS is used */
    FSP_CONTEXT_SAVE;

    IRQn_Type irq = R_FSP_CurrentIrqGet();

    /* Clear pending IRQ to make sure it doesn't fire again after exiting */
    R_BSP_IrqStatusClear(irq);

    sce_chain_ctx_t * p = &s_chain_ctx;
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
            sce_chain_complete();
        }
    }

    IRQn_Type elc_tx_irq = s_p_extended_cfg->elc_swevt_tx_irq;
    if(irq == elc_tx_irq && s_elc_swevt_tx_cnt)
    {
        --s_elc_swevt_tx_cnt;
        if (SCE_CHAIN_MODE_WRITEREAD == p->mode)
        {
            transfer_info_t * p_rx_info = s_p_extended_cfg->p_transfer_rx->p_cfg->p_info;
            p_rx_info->transfer_settings_word = (uint32_t)SCE_RX_TRANSFER_SETTINGS;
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
            	/* Disable ELC interrupt for DTC TX. */
                R_BSP_IrqClearPending(irq);
                if (NULL != s_p_extended_cfg->p_elc)
                {
                    s_p_extended_cfg->p_elc->p_api->disable(s_p_extended_cfg->p_elc->p_ctrl);
                }
                sce_chain_complete();
            }
        }
    }

    /* Restore context if RTOS is used */
    FSP_CONTEXT_RESTORE;
}

/*******************************************************************************************************************//**
 * Wait for the current DTC transfer to complete.
 **********************************************************************************************************************/
void sce_dtc_wait_for_transfer_complete(void * p_ctrl)
{
    uint32_t in_progress = (1U << DTC_PRV_OFFSET_IN_PROGRESS) | (uint32_t) ((TRANSFER_INSTANCE_CTRL_T *)p_ctrl)->irq;
    /* Wait for the DTC_ACT flag in DTC_STS_REGISTER to be clear if the current vector is the activation source.*/
    FSP_HARDWARE_REGISTER_WAIT((DTC_STS_REGISTER == in_progress), 0);
}

#elif SCE_CFG_DMA_ENABLE
void sce_dma_rx_callback(dmac_callback_args_t * p_args)
{
    FSP_PARAMETER_NOT_USED(p_args);
    s_dma_rx_endflg = true;
    s_p_extended_cfg->p_transfer_rx->p_api->disable(s_p_extended_cfg->p_transfer_rx->p_ctrl);
    s_p_extended_cfg->p_transfer_tx->p_api->disable(s_p_extended_cfg->p_transfer_tx->p_ctrl);
    sce_chain_complete();
}

void sce_dma_tx_callback(dmac_callback_args_t * p_args)
{
    FSP_PARAMETER_NOT_USED(p_args);
    s_dma_tx_endflg = true;
    if (SCE_CHAIN_MODE_WRITE == s_chain_ctx.mode)
    {
        s_p_extended_cfg->p_transfer_tx->p_api->disable(s_p_extended_cfg->p_transfer_tx->p_ctrl);
        sce_chain_complete();
    }
    else
    {
        s_p_extended_cfg->p_transfer_tx->p_api->disable(s_p_extended_cfg->p_transfer_tx->p_ctrl);
    }
}
#endif

static fsp_err_t sce_transfer_configure (transfer_instance_t const * p_transfer, void * p_src, void * p_dest, uint16_t length)
{
    fsp_err_t err = FSP_ERR_INVALID_ARGUMENT;
    if ((NULL != p_transfer) && (length > 0U))
    {
        p_transfer->p_cfg->p_info->p_src  = p_src;
        p_transfer->p_cfg->p_info->p_dest = p_dest;
  #if SCE_CFG_DTC_ENABLE
        p_transfer->p_cfg->p_info->length = 1;
        p_transfer->p_cfg->p_info->num_blocks = length;
  #elif SCE_CFG_DMA_ENABLE
        p_transfer->p_cfg->p_info->length = length;
  #endif
        err = p_transfer->p_api->reconfigure(p_transfer->p_ctrl, p_transfer->p_cfg->p_info);
    }
    return err;
}

static void sce_chain_complete (void)
{
    sce_chain_ctx_t * p     = &s_chain_ctx;
    sce_chain_callback_t cb = p->p_callback;

    p->p_callback = NULL;

    if (NULL != cb)
    {
        cb();
    }

    p->mode = SCE_CHAIN_MODE_NONE;
}

void sce_chain_set_callback (sce_chain_callback_t p_callback)
{
    s_chain_ctx.p_callback = p_callback;
}

fsp_err_t sce_chain_start (sce_chain_mode_t mode, const uint32_t * src, volatile uint32_t * reg, uint32_t * dest, uint64_t total_words, uint16_t chunk_words)
{
    if (SCE_CHAIN_MODE_NONE == mode)
    {
        return FSP_ERR_INVALID_MODE;
    }

    if (0U == total_words)
    {
        return FSP_ERR_INVALID_SIZE;
    }

    sce_chain_ctx_t * p = &s_chain_ctx;

    p->mode        = mode;
    p->phase       = SCE_CHAIN_PHASE_WRITE;
    p->p_src       = src;
    p->p_dest      = dest;
    p->p_reg       = reg;
    p->chunk_words = chunk_words;

#if SCE_CFG_DMA_ENABLE
    if (SCE_CHAIN_MODE_WRITEREAD == mode)
    {
        transfer_info_t * p_tx_info = s_p_extended_cfg->p_transfer_tx->p_cfg->p_info;
        transfer_info_t * p_rx_info = s_p_extended_cfg->p_transfer_rx->p_cfg->p_info;

        s_dma_tx_endflg = false;
        p_tx_info->transfer_settings_word = (uint32_t)SCE_TX_TRANSFER_SETTINGS;
        p_tx_info->p_src      = (void *)src;
        p_tx_info->p_dest     = (void *)reg;
        p_tx_info->length     = (uint16_t)total_words;
        p_tx_info->num_blocks = 0;
        s_p_extended_cfg->p_transfer_tx->p_api->reconfigure(s_p_extended_cfg->p_transfer_tx->p_ctrl, p_tx_info);

        s_dma_rx_endflg = false;
        p_rx_info->transfer_settings_word = (uint32_t)SCE_RX_TRANSFER_SETTINGS;
        p_rx_info->p_src      = (void *)reg;
        p_rx_info->p_dest     = (void *)dest;
        p_rx_info->length     = (uint16_t)total_words;
        p_rx_info->num_blocks = 0;
        s_p_extended_cfg->p_transfer_rx->p_api->reconfigure(s_p_extended_cfg->p_transfer_rx->p_ctrl, p_rx_info);

        /* Enable RX first so it is armed when the first output block is ready */
        s_p_extended_cfg->p_transfer_rx->p_api->enable(s_p_extended_cfg->p_transfer_rx->p_ctrl);
        s_p_extended_cfg->p_transfer_tx->p_api->enable(s_p_extended_cfg->p_transfer_tx->p_ctrl);
    }
    else
    {
        transfer_info_t * p_tx_info = s_p_extended_cfg->p_transfer_tx->p_cfg->p_info;

        s_dma_tx_endflg = false;
        p_tx_info->transfer_settings_word = (uint32_t)SCE_TX_TRANSFER_SETTINGS;
        p_tx_info->p_src      = (void *)src;
        p_tx_info->p_dest     = (void *)reg;
        p_tx_info->length     = (uint16_t)total_words;
        p_tx_info->num_blocks = 0;
        s_p_extended_cfg->p_transfer_tx->p_api->reconfigure(s_p_extended_cfg->p_transfer_tx->p_ctrl, p_tx_info);

        s_p_extended_cfg->p_transfer_tx->p_api->enable(s_p_extended_cfg->p_transfer_tx->p_ctrl);
    }
#elif SCE_CFG_DTC_ENABLE
    {
        uint16_t num_blocks = (uint16_t)(total_words / (uint64_t)chunk_words);
        transfer_info_t * p_tx_info = s_p_extended_cfg->p_transfer_tx->p_cfg->p_info;

        p_tx_info->transfer_settings_word = (uint32_t)SCE_TX_TRANSFER_SETTINGS;
        p_tx_info->p_src      = (void *)src;
        p_tx_info->p_dest     = (void *)reg;
        p_tx_info->length     = chunk_words;
        p_tx_info->num_blocks = num_blocks;
        s_p_extended_cfg->p_transfer_tx->p_api->reconfigure(s_p_extended_cfg->p_transfer_tx->p_ctrl, p_tx_info);

        s_elc_swevt_tx_cnt = num_blocks;
        s_elc_swevt_rx_cnt = (SCE_CHAIN_MODE_WRITEREAD == mode) ? (uint32_t)num_blocks : 0U;

        s_p_extended_cfg->p_transfer_tx->p_api->enable(s_p_extended_cfg->p_transfer_tx->p_ctrl);
        s_p_extended_cfg->p_elc->p_api->enable(s_p_extended_cfg->p_elc->p_ctrl);
        s_p_extended_cfg->p_elc->p_api->softwareEventGenerate(s_p_extended_cfg->p_elc->p_ctrl, s_p_extended_cfg->elc_swevt_tx_num);
    }
#endif
    return FSP_SUCCESS;
}

void sce_chain_wait_transfer_end (void)
{
    while (SCE_CHAIN_MODE_NONE != s_chain_ctx.mode)
    {
        /* do-nothing */
    }
}

bool sce_chain_check_transfer_end(void)
{
    return (SCE_CHAIN_MODE_NONE == s_chain_ctx.mode);
}

#endif
