/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/***********************************************************************************************************************
 * Includes   <System Includes> , "Project Includes"
 **********************************************************************************************************************/
#include "bsp_api.h"

#if BSP_FEATURE_TZ_HAS_TRUSTZONE

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/
 #define BSP_PRV_AIRCR_VECTKEY    (0x05FA0000U)
 #define FSP_NOT_DEFINED          (0)

/* Branch T3 Instruction (IMM11=-2) */
 #define BSP_PRV_INFINITE_LOOP    (0xE7FE)

/* Non-secure regions defined by the IDAU. These regions must be defined as non-secure in the SAU. */

// TODO: Use BSP BASE Address macros instead of magic numbers to define the next addresses

 #if BSP_MCU_GROUP_RA6B1 || BSP_MCU_GROUP_RA6B2 || BSP_MCU_GROUP_RA6U1
  #define BSP_SAU_REGION_CODE_SRAM_NS_BASE_ADDRESS       (0x03000000U | BSP_FEATURE_TZ_NS_OFFSET)
  #define BSP_SAU_REGION_CODE_SRAM_NS_LIMIT_ADDRESS      ((BSP_SAU_REGION_CODE_SRAM_NS_BASE_ADDRESS) +0x00FFFFFFU)

  #define BSP_SAU_REGION_CODE_NVM_NS_BASE_ADDRESS        (0x04000000U | BSP_FEATURE_TZ_NS_OFFSET)
  #define BSP_SAU_REGION_CODE_NVM_NS_LIMIT_ADDRESS       ((BSP_SAU_REGION_CODE_NVM_NS_BASE_ADDRESS) +0x00FFFFFFU)

  #define BSP_SAU_REGION_CODE_QSPI_NS_BASE_ADDRESS       (0x06000000U | BSP_FEATURE_TZ_NS_OFFSET)
  #define BSP_SAU_REGION_CODE_QSPI_NS_LIMIT_ADDRESS      ((BSP_SAU_REGION_CODE_QSPI_NS_BASE_ADDRESS) +0x01FFFFFFU)

  #define BSP_SAU_REGION_DATA_PERIPH_NS_BASE_ADDRESS     (0x30000000U)
  #define BSP_SAU_REGION_DATA_PERIPH_NS_LIMIT_ADDRESS    (0x5FFFFFFFU)
 #endif

/* Macros to align to next memory region for TZ (mainly to "find" NS locations) */
 #if defined(BSP_PARTITION_FLASH_CPU0_S_START) && (0U == BSP_CFG_CPU_CORE)

/* Use partition macros for primary core */
  #define FLASH_NSC_START      ((uint32_t *) BSP_PARTITION_FLASH_CPU0_C_START)
  #define FLASH_NSC_LIMIT      ((uint32_t) BSP_PARTITION_FLASH_CPU0_C_START + \
                                BSP_PARTITION_FLASH_CPU0_C_SIZE - 1)
  #define FLASH_NS_START       ((uint32_t *) BSP_PARTITION_FLASH_CPU0_N_START)
  #define RAMCODE_NSC_START    ((uint32_t *) BSP_PARTITION_RAMCODE_CPU0_C_START)
  #define RAMCODE_NSC_LIMIT    ((uint32_t) BSP_PARTITION_RAMCODE_CPU0_C_START + \
                                BSP_PARTITION_RAMCODE_CPU0_C_SIZE - 1)
  #define RAMCODE_NS_START     ((uint32_t *) BSP_PARTITION_RAMCODE_CPU0_N_START)

 #else

/* Use legacy tail-chaining to find NS */
  #define FLASH_NS_START       ((uint32_t *) ((((uint32_t) gp_ddsc_FLASH_END + 0x2000 - 1) & \
                                               0xFFFFE000) | BSP_FEATURE_TZ_NS_OFFSET))
  #define FLASH_NSC_START      ((uint32_t *) gp_ddsc_FLASH_NSC)
  #define FLASH_NSC_LIMIT      (((uint32_t) FLASH_NS_START & ~BSP_FEATURE_TZ_NS_OFFSET) - 1U)
  #define RAMCODE_NS_START     ((uint32_t *) ((((uint32_t) gp_ddsc_RAM_END + 0x2000 - 1) & \
                                               0xFFFFE000) | BSP_FEATURE_TZ_NS_OFFSET))
  #define RAMCODE_NSC_START    ((uint32_t *) gp_ddsc_RAMCODE_NSC)
  #define RAMCODE_NSC_LIMIT    (((uint32_t) RAMCODE_NS_START & ~BSP_FEATURE_TZ_NS_OFFSET) - 1U)

 #endif

 #if defined(__ARMCC_VERSION)          /* AC6 compiler */
  #define __ddsc_FLASH_END     Image$$__ddsc_FLASH_END$$Base
 #endif

/***********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/
typedef struct st_bsp_sau_region
{
    uint32_t base;
    uint32_t limit;
    uint32_t nsc;
} bsp_sau_region_t;

/***********************************************************************************************************************
 * Exported global variables (to be accessed by other files)
 **********************************************************************************************************************/
void R_BSP_SecurityInit(void);
void R_BSP_TZFilters(void);
void R_BSP_SAUInit(void);
void R_BSP_CortexMSecurityInit(void);
void R_BSP_PinCfgSecurityInit(void);
void R_BSP_ElcCfgSecurityInit(void);

/***********************************************************************************************************************
 * External symbols
 **********************************************************************************************************************/
 #if defined(__ARMCC_VERSION) || defined(__ICCARM__)
typedef void (BSP_CMSE_NONSECURE_CALL * bsp_nonsecure_func_t)(void);
 #elif defined(__GNUC__)
typedef BSP_CMSE_NONSECURE_CALL void (*volatile bsp_nonsecure_func_t)(void);
 #endif

 #if BSP_TZ_SECURE_BUILD

/*******************************************************************************************************************//**
 * @addtogroup BSP_MCU
 * @{
 **********************************************************************************************************************/

/*******************************************************************************************************************//**
 * Enter the non-secure code environment.
 *
 * This function configures the non-secure MSP and vector table then jumps to the non-secure project's Reset_Handler.
 *
 * @note This function (and therefore the non-secure code) should not return.
 **********************************************************************************************************************/
void R_BSP_NonSecureEnter (void)
{
    /* The NS vector table is at the start of the NS section in flash */
  #if defined(BSP_PARTITION_FLASH_CPU0_S_START) && (0U == BSP_CFG_CPU_CORE)
    uint32_t const * p_ns_vector_table = (uint32_t *) ((uint32_t) FLASH_NS_START);
  #else
    extern uint32_t   __ddsc_FLASH_END;
    volatile uint32_t temp = (uint32_t) (&__ddsc_FLASH_END);
    temp  = (temp + 0x2000U - 1U) & 0xFFFFE000U;
    temp |= BSP_FEATURE_TZ_NS_OFFSET;
    uint32_t const * p_ns_vector_table = (uint32_t const *) temp;
  #endif

    /* Set up the NS Reset_Handler to be called */
    uint32_t const     * p_ns_reset_address = (uint32_t const *) ((uint32_t) p_ns_vector_table + sizeof(uint32_t));
    bsp_nonsecure_func_t p_ns_reset         = (bsp_nonsecure_func_t) (*p_ns_reset_address);

  #if BSP_TZ_CFG_NON_SECURE_APPLICATION_FALLBACK

    /* Check if the NS application exists. If the address of the Reset_Handler is all '1's, then assume that
     * the NS application has not been programmed.
     *
     * If the secure application attempts to jump to an invalid instruction, a HardFault will occur. If the
     * MCU is in NSECSD state, then the debugger will be unable to connect and program the NS Application. Jumping to
     * a valid instruction ensures that the debugger will be able to connect.
     */
    if (UINT32_MAX == *p_ns_reset_address)
    {
        p_ns_reset = (bsp_nonsecure_func_t) ((uint32_t) RAMCODE_NS_START);

        /* Write an infinite loop into start of NS RAM (Branch T3 Instruction (b.n <RAM_NS_START>)). */
        uint16_t * infinite_loop = (uint16_t *) ((uint32_t) RAMCODE_NS_START);
        *infinite_loop = BSP_PRV_INFINITE_LOOP;

        /* Set the NS stack pointer to a valid location in NS RAM. */
        __TZ_set_MSP_NS((uint32_t) RAMCODE_NS_START + 0x20U);

        /* Jump to the infinite loop. */
        p_ns_reset();
    }
  #endif

    /* Set the NS vector table address */
    SCB_NS->VTOR = (uint32_t) p_ns_vector_table;

    /* Set the NS stack pointer to the first entry in the NS vector table */
    __TZ_set_MSP_NS(p_ns_vector_table[0]);

    /* Jump to the NS Reset_Handler */
    p_ns_reset();
}

  #if __SAUREGION_PRESENT

/**
 * Configure a single SAU region
 */
__STATIC_FORCEINLINE void sau_configure_region (uint32_t region, uint32_t base, uint32_t limit, uint32_t nsc)
{
    SAU->RNR  = region;
    SAU->RBAR = base & SAU_RBAR_BADDR_Msk;
    SAU->RLAR = (limit & SAU_RLAR_LADDR_Msk) | (nsc ? SAU_RLAR_NSC_Msk : 0) | SAU_RLAR_ENABLE_Msk;
}

  #endif

/** @} (end addtogroup BSP_MCU) */

/*******************************************************************************************************************//**
 * Initialize SAU regions for TrustZone.
 *
 * This function initializes ARM SAU regions for secure projects.
 *
 * @note IDAU settings must be configured to match project settings with a separate configuration tool.
 **********************************************************************************************************************/
BSP_WEAK_REFERENCE void R_BSP_SAUInit (void)
{
  #if __SAUREGION_PRESENT
   #if BSP_MCU_GROUP_RA6B1 || BSP_MCU_GROUP_RA6B2 || BSP_MCU_GROUP_RA6U1
    const bsp_sau_region_t sau_regions[] =
    {
        {(uint32_t) RAMCODE_NSC_START,               RAMCODE_NSC_LIMIT,               1U                  },
        {(uint32_t) FLASH_NSC_START,                 FLASH_NSC_LIMIT,                 1U                  },
        {BSP_SAU_REGION_CODE_SRAM_NS_BASE_ADDRESS,
         BSP_SAU_REGION_CODE_SRAM_NS_LIMIT_ADDRESS, 0U},
        {BSP_SAU_REGION_CODE_NVM_NS_BASE_ADDRESS,
         BSP_SAU_REGION_CODE_NVM_NS_LIMIT_ADDRESS, 0U},
        {BSP_SAU_REGION_CODE_QSPI_NS_BASE_ADDRESS,
         BSP_SAU_REGION_CODE_QSPI_NS_LIMIT_ADDRESS, 0U},
        {BSP_SAU_REGION_DATA_PERIPH_NS_BASE_ADDRESS,
         BSP_SAU_REGION_DATA_PERIPH_NS_LIMIT_ADDRESS, 0U}
    };

    _Static_assert(sizeof(sau_regions) / sizeof(sau_regions[0]) <= 8U,
                   "SAU region table must not contain more than 8 entries");

    for (uint32_t index = 0U;
         index < sizeof(sau_regions) / sizeof(sau_regions[0]);
         index++)
    {
        sau_configure_region(index, sau_regions[index].base, sau_regions[index].limit, sau_regions[index].nsc);
    }

    /* Enable the SAU. */
    SAU->CTRL = SAU_CTRL_ENABLE_Msk;
   #else

    /* Setting SAU_CTRL.ALLNS to 1 allows the security attribution
     * of all addresses to be set by the IDAU in the system.
     */
    SAU->CTRL = SAU_CTRL_ALLNS_Msk;
   #endif                              /* MCU group */
  #endif                               /* __SAUREGION_PRESENT */
}

BSP_WEAK_REFERENCE void R_BSP_TZFilters (void)
{
  #if BSP_MCU_GROUP_RA6B1 || BSP_MCU_GROUP_RA6B2 || BSP_MCU_GROUP_RA6U1

    /* TrustZone boundaries follow the selected linker partitions. The eNVM boundary must also match device
     * provisioning; this runtime write cannot change an already locked boundary. */
    SYSB->TZ_NVMB_REG_b.TZ_NVMB = (uint32_t) FLASH_NS_START & SYSB_TZ_NVMB_REG_TZ_NVMB_Msk;
    SYSB->TZ_RAMB_REG_b.TZ_RAMB = (uint32_t) RAMCODE_NS_START & SYSB_TZ_RAMB_REG_TZ_RAMB_Msk;
  #endif
}

BSP_WEAK_REFERENCE void R_BSP_CortexMSecurityInit (void)
{
    /* The following section of code to configure SCB->AIRCR, SCB->NSACR, and FPU->FPCCR is taken from
     * system_ARMCM33.c in the CMSIS_6 repository. */
  #if defined(SCB_CSR_AIRCR_INIT) && (SCB_CSR_AIRCR_INIT == 1U)

    /* Match the CMSIS ARMCM33 secure-partition default: only Secure software may request deep sleep. */
    SCB->SCR |= SCB_SCR_SLEEPDEEPS_Msk;

    /* Configure whether non-secure projects have access to system reset, whether bus fault, hard fault, and NMI target
     * secure or non-secure, and whether non-secure interrupt priorities are reduced to the lowest 8 priority levels.
     *
     * Preserve unrelated fields. VECTKEY is required to write AIRCR; generated values configure:
     * SYSRESETREQS: whether Non-secure software may request system reset.
     * BFHFNMINS: the target security state for BusFault, HardFault, and NMI.
     * PRIS: Non-secure exceptions use lower priority than Secure exceptions.
     */
    SCB->AIRCR = (SCB->AIRCR & ~(SCB_AIRCR_VECTKEY_Msk | SCB_AIRCR_SYSRESETREQS_Msk |
                                 SCB_AIRCR_BFHFNMINS_Msk | SCB_AIRCR_PRIS_Msk)) |
                 BSP_PRV_AIRCR_VECTKEY |
                 ((SCB_AIRCR_SYSRESETREQS_VAL << SCB_AIRCR_SYSRESETREQS_Pos) & SCB_AIRCR_SYSRESETREQS_Msk) |
                 ((SCB_AIRCR_PRIS_VAL << SCB_AIRCR_PRIS_Pos) & SCB_AIRCR_PRIS_Msk) |
                 ((SCB_AIRCR_BFHFNMINS_VAL << SCB_AIRCR_BFHFNMINS_Pos) & SCB_AIRCR_BFHFNMINS_Msk);
  #endif

  #if defined(__FPU_USED) && (__FPU_USED == 1U) && \
    defined(TZ_FPU_NS_USAGE) && (TZ_FPU_NS_USAGE == 1U)

    /* This requires compiler FPU support and generated configuration for Non-secure FPU use. CP10/CP11 control
     * Non-secure access to the FPU; apply the generated permission value. */
    SCB->NSACR = (SCB->NSACR & ~(SCB_NSACR_CP10_Msk | SCB_NSACR_CP11_Msk)) |
                 ((SCB_NSACR_CP10_11_VAL << SCB_NSACR_CP10_Pos) & (SCB_NSACR_CP10_Msk | SCB_NSACR_CP11_Msk));

    /* TS selects whether the FP register bank is treated as Secure. CLRONRET and CLRONRETS clear FP registers on
     * exception return to Non-secure and Secure state, respectively. */
    FPU->FPCCR = (FPU->FPCCR & ~(FPU_FPCCR_TS_Msk | FPU_FPCCR_CLRONRETS_Msk | FPU_FPCCR_CLRONRET_Msk)) |
                 ((FPU_FPCCR_TS_VAL << FPU_FPCCR_TS_Pos) & FPU_FPCCR_TS_Msk) |
                 ((FPU_FPCCR_CLRONRETS_VAL << FPU_FPCCR_CLRONRETS_Pos) & FPU_FPCCR_CLRONRETS_Msk) |
                 ((FPU_FPCCR_CLRONRET_VAL << FPU_FPCCR_CLRONRET_Pos) & FPU_FPCCR_CLRONRET_Msk);
  #endif

    uint32_t const fault_enable_mask = SCB_SHCSR_SECUREFAULTENA_Msk | SCB_SHCSR_USGFAULTENA_Msk |
                                       SCB_SHCSR_BUSFAULTENA_Msk | SCB_SHCSR_MEMFAULTENA_Msk;

    SCB->SHCSR = (SCB->SHCSR & ~fault_enable_mask) | (BSP_TZ_CFG_SHCSR_FAULTS & fault_enable_mask);
}

/*******************************************************************************************************************//**
 * Initialize security features for TrustZone.
 *
 * This function initializes ARM security register and Renesas SAR registers for secure projects.
 *
 * @note IDAU settings must be configured to match project settings with a separate configuration tool.
 **********************************************************************************************************************/
void R_BSP_SecurityInit (void)
{
    /* Set TrustZone filter exception response. */
    CRG_TOP->TZ_CFG_REG_b.TZ_EN            = 0x1; // Enable TZ
    CRG_TOP->TZ_ERR_STAT_REG_b.TZ_ERR_STAT = 0x1; // Enable TZ error
    ICU->ICU_NMIER_REG_b.ICU_TZ_EN         = 0x1; // Enable TZ NMI
    CRG_TOP->TZ_CFG_REG_b.TZ_ERR_RESP      = BSP_TZ_CFG_EXCEPTION_RESPONSE;

    R_BSP_TZFilters();
    R_BSP_SAUInit();
    R_BSP_CortexMSecurityInit();

    /* Initialize SSA Registers. */
    SYSB->TZ_SSA_REG  = BSP_TZ_CFG_SSA_REG;
    SYSB->TZ_SSA2_REG = BSP_TZ_CFG_SSA2_REG;

    /* Initialize configurable MSA registers on devices with generated MSA settings. */
  #if defined(BSP_TZ_CFG_MSA_REG)
    CRG_TOP->TZ_MSA_REG = (uint32_t) BSP_TZ_CFG_MSA_REG;
  #endif
  #if defined(BSP_TZ_CFG_DTC_MSA_REG)
    SYSB->TZ_DTC_MSA_REG = (uint32_t) BSP_TZ_CFG_DTC_MSA_REG;

   #if BSP_TZ_CFG_DTC_MSA_REG == 0U

    /* Only Secure software can enable Secure-attributed DTC control. */
    DTC->DTC_ST_REG = 1U;
   #endif
  #endif

    /* Initialize security attribution registers for Pins. */
    R_BSP_PinCfgSecurityInit();

    /* Initialize security attribution registers for ELC. */
    R_BSP_ElcCfgSecurityInit();
}

/* This function is overridden by tooling. */
BSP_WEAK_REFERENCE void R_BSP_PinCfgSecurityInit (void)
{
}

/* This function is overridden by tooling. */
BSP_WEAK_REFERENCE void R_BSP_ElcCfgSecurityInit (void)
{
}

 #endif
#endif
