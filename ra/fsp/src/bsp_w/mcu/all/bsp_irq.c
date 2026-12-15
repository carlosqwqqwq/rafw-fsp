/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/***********************************************************************************************************************
 * Includes   <System Includes> , "Project Includes"
 **********************************************************************************************************************/
#include "bsp_api.h"

/** ELC event definitions. */

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/
#define BSP_PRV_BITS_PER_WORD         (32)
#define BSP_PRV_SAIELSR_MSA2_MASK     (0x00000FFFU)
#define BSP_PRV_SAIELSR_MSA3_SHIFT    (12U)
#define BSP_PRV_SAIELSR_MSA3_MASK     (0x0000FFFFU)

/***********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Exported global variables (to be accessed by other files)
 **********************************************************************************************************************/

/* This table is used to store the context in the ISR. */
void * gp_renesas_isr_context[BSP_IRQ_VECTOR_MAX_ENTRIES];

/***********************************************************************************************************************
 * Private global variables and functions
 **********************************************************************************************************************/
#if BSP_FEATURE_BSP_HAS_ICU
const bsp_interrupt_event_t g_interrupt_event_link_select[BSP_ICU_VECTOR_MAX_ENTRIES] BSP_WEAK_REFERENCE =
{
    (bsp_interrupt_event_t) 0
};
#endif

/*******************************************************************************************************************//**
 * @addtogroup BSP_MCU
 *
 * @{
 **********************************************************************************************************************/

/** @} (end addtogroup BSP_MCU) */

/*******************************************************************************************************************//**
 *        Using the vector table information section that has been built by the linker and placed into ROM in the
 * .vector_info. section, this function will initialize the ICU so that configured ELC events will trigger interrupts
 * in the NVIC.
 *
 **********************************************************************************************************************/
void bsp_irq_cfg (void)
{
#if FSP_PRIV_TZ_USE_SECURE_REGS

    /* Secure and flat builds configure vector attribution; Non-secure builds leave it to Secure startup. */
    /* Place all vectors in non-secure state unless they are used in the secure project. */
    /* Round up so a partial final word is included when the vector count is not divisible by 32. */
    uint32_t interrupt_security_state[(BSP_ICU_VECTOR_MAX_ENTRIES + BSP_PRV_BITS_PER_WORD - 1U) /
                                      BSP_PRV_BITS_PER_WORD];
    memset(&interrupt_security_state, UINT8_MAX, sizeof(interrupt_security_state));

    for (uint32_t i = 0U; i < BSP_ICU_VECTOR_MAX_ENTRIES; i++)
    {
        if (0U != g_interrupt_event_link_select[i])
        {
            /* A configured event belongs to the Secure project: clear its bit (0 = Secure, 1 = Non-secure). */
            uint32_t index = i / BSP_PRV_BITS_PER_WORD;
            uint32_t bit   = i % BSP_PRV_BITS_PER_WORD;
            interrupt_security_state[index] &= ~(1U << bit);
        }
    }

    for (uint32_t i = 0U; i < (sizeof(interrupt_security_state) / sizeof(interrupt_security_state[0])); i++)
    {
        NVIC->ITNS[i] = interrupt_security_state[i];
    }

 #if BSP_TZ_SECURE_BUILD

    /* Mirror the NVIC attribution in SYSB MSA: MSA covers vectors 0-31, MSA2 32-43, and MSA3 44-59.
     * Bitmap word 1 contains vectors 32-59, so split it across the narrower MSA2 and MSA3 fields. */
    SYSB->TZ_SAIELSR_MSA_REG  = interrupt_security_state[0];
    SYSB->TZ_SAIELSR_MSA2_REG = interrupt_security_state[1] & BSP_PRV_SAIELSR_MSA2_MASK;
    SYSB->TZ_SAIELSR_MSA3_REG = (interrupt_security_state[1] >> BSP_PRV_SAIELSR_MSA3_SHIFT) &
                                BSP_PRV_SAIELSR_MSA3_MASK;
 #endif
#endif

#if BSP_FEATURE_BSP_HAS_ICU

    /* Initialize programmable IELSRs; fixed-event slots are not configured here. */
    for (uint32_t i = 0U; i < (BSP_ICU_VECTOR_MAX_ENTRIES - BSP_FEATURE_ICU_FIXED_IELSR_COUNT); i++)
    {
 #if BSP_TZ_NONSECURE_BUILD
        if (0U == g_interrupt_event_link_select[i])
        {
            continue;
        }
 #endif
        volatile uint32_t * ielsr_reg = (&(ICU->ICU_IELSR0_REG) + i);
        *ielsr_reg = (uint32_t) g_interrupt_event_link_select[i];
    }
#endif
}
