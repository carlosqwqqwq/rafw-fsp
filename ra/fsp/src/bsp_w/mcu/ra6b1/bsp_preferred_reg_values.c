/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/***********************************************************************************************************************
 * Includes   <System Includes> , "Project Includes"
 **********************************************************************************************************************/
#include "bsp_preferred_reg_values.h"
#include "bsp_tcs.h"

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/
#define BSP_PREFERRED_TRIM_COUNT    (FSP_ARRAY_LENGTH(g_bsp_preferred_trims))

/***********************************************************************************************************************
 * Private global variables
 **********************************************************************************************************************/
static const bsp_preferred_trim_t g_bsp_preferred_trims[] =
{
    {
        .reg_address = (uint32_t) &CRG_AON->CLK_XTAL32K_REG,
        .mask        = CRG_AON_CLK_XTAL32K_REG_XTAL32K_FREQ_TRIM_Msk,
        .value       = (0x21UL << CRG_AON_CLK_XTAL32K_REG_XTAL32K_FREQ_TRIM_Pos),
    },
};

/*******************************************************************************************************************//**
 * @addtogroup BSP_MCU
 * @{
 **********************************************************************************************************************/
void bsp_set_preferred_reg_values (bsp_power_domain_t power_domain)
{
    switch (power_domain)
    {
        case BSP_PD_MEM:
        {
            XTAL32M->XTAL32M_CFG_REG_b.XTAL_NOISE_POWER       = 0x01;
            XTAL32M->XTAL32M_OSC_REG_b.XTAL_64MHZ_DUTY_ADJUST = 0xF;
            break;
        }

        case BSP_PD_SLP:
        {
            PMU_ANA->BIAS_VREF_SEL_REG_b.BIAS_VREF_RF2_SEL = 0x9;

            uint32_t tempsense_ctrl2 = PMU_ANA->TEMPSENSE_CTRL2_REG;
            FSP_REG_VAR_FIELD_SET(PMU_ANA, TEMPSENSE_CTRL2_REG, TEMPSENSE_SAMPLE, tempsense_ctrl2, 0x1);
            FSP_REG_VAR_FIELD_SET(PMU_ANA, TEMPSENSE_CTRL2_REG, TEMPSENSE_OVS, tempsense_ctrl2, 0x5);
            FSP_REG_VAR_FIELD_SET(PMU_ANA, TEMPSENSE_CTRL2_REG, TEMPSENSE_CHOP, tempsense_ctrl2, 0x0);
            FSP_REG_VAR_FIELD_SET(PMU_ANA, TEMPSENSE_CTRL2_REG, TEMPSENSE_SAR_LOWSPEED, tempsense_ctrl2, 0x1);
            FSP_REG_VAR_FIELD_SET(PMU_ANA, TEMPSENSE_CTRL2_REG, TEMPSENSE_LOWSPEED, tempsense_ctrl2, 0x1);
            PMU_ANA->TEMPSENSE_CTRL2_REG = tempsense_ctrl2;
            break;
        }

        case BSP_PD_PER:
        {
            FSP_REG_SET_MASKED(ADC, ADC_CTRL_REG, 0x0001FE00UL, 0x0001FE00UL);
            FSP_MEM_SET_MASKED(0x40400264UL, 0x00003801UL, 0x00003801UL);
            break;
        }

        default:
        {
            break;
        }
    }
}

/*******************************************************************************************************************//**
 * Determine which "Default Trim" preferred values are already trimmed by the Configuration Script and apply the
 * remaining ones. Must be called after the Configuration Script has been parsed (bsp_prv_tcs_init()) and before the
 * trimmed blocks are used.
 **********************************************************************************************************************/
void bsp_set_preferred_reg_values_not_in_cs (void)
{
    uint32_t reg_address[BSP_PREFERRED_TRIM_COUNT];
    bool     in_cs[BSP_PREFERRED_TRIM_COUNT] = {false};

    for (uint8_t i = 0; i < BSP_PREFERRED_TRIM_COUNT; i++)
    {
        reg_address[i] = g_bsp_preferred_trims[i].reg_address;
    }

    (void) bsp_tcs_reg_pairs_in_cs(reg_address, (uint8_t) BSP_PREFERRED_TRIM_COUNT, in_cs);

    for (uint8_t i = 0; i < BSP_PREFERRED_TRIM_COUNT; i++)
    {
        if (!in_cs[i])
        {
            FSP_MEM_SET_MASKED(g_bsp_preferred_trims[i].reg_address,
                               g_bsp_preferred_trims[i].mask,
                               g_bsp_preferred_trims[i].value);
        }
    }
}

/** @} (end addtogroup BSP_MCU) */
