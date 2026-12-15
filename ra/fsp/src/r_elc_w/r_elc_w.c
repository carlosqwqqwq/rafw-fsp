/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/
#include "r_elc_w.h"

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/

/* "ELC" in ASCII, used to determine if the module is open */
#define ELC_W_OPEN                  (0x00454C43U)
#define ELC_W_CLOSED                (0x00000000U)

#define ELC_W_ELCR_ELCON_DISABLE    (0x00U)
#define ELC_W_ELCR_ELCON_ENABLE     (0x80U)

/* Steps necessary to unlock and write software event generation bits */
#define ELC_W_ELSEGRN_STEP1         (0x00U) /* WI = 0, WE = 0, SEG = 0 */
#define ELC_W_ELSEGRN_STEP2         (0x40U) /* WI = 0, WE = 1, SEG = 0 */
#define ELC_W_ELSEGRN_STEP3         (0x41U) /* WI = 0, WE = 1, SEG = 1 */

#if BSP_TZ_SECURE_BUILD
static ELC_Type * r_elc_w_prv_sara_base (uint32_t attribution_mask)
{
    return (ELC->ELC_ELCSARA_REG & attribution_mask) ? ELC_NS : ELC;
}

static ELC_Type * r_elc_w_prv_sarb_base (uint32_t link)
{
    return (ELC->ELC_ELCSARB_REG & (1UL << link)) ? ELC_NS : ELC;
}

static ELC_Type * r_elc_w_prv_sarc_base (uint32_t group)
{
    return (ELC->ELC_ELCSARC_REG & (1UL << group)) ? ELC_NS : ELC;
}

 #define ELC_W_PRV_SARA_BASE(mask)         r_elc_w_prv_sara_base(mask)
 #define ELC_W_PRV_ELSR_ADDR(index) \
    ((&r_elc_w_prv_sarb_base(index)->ELC_ELSR0_REG) + (uintptr_t) (index))
 #define ELC_W_PRV_ELGRP_AB_ADDR(index) \
    ((&r_elc_w_prv_sarc_base(index)->ELC_ELGRP1_AB_REG) + ((uintptr_t) (index) * 2U))
 #define ELC_W_PRV_ELGRP_CD_ADDR(index) \
    ((&r_elc_w_prv_sarc_base(index)->ELC_ELGRP1_CD_REG) + ((uintptr_t) (index) * 2U))
#else
 #define ELC_W_PRV_SARA_BASE(mask)         ELC
 #define ELC_W_PRV_ELSR_ADDR(index)        ELC_W_ELSR_ADDR(index)
 #define ELC_W_PRV_ELGRP_AB_ADDR(index)    ((&ELC->ELC_ELGRP1_AB_REG) + ((uintptr_t) (index) * 2U))
 #define ELC_W_PRV_ELGRP_CD_ADDR(index)    ((&ELC->ELC_ELGRP1_CD_REG) + ((uintptr_t) (index) * 2U))
#endif

/***********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Private function prototypes
 **********************************************************************************************************************/

#if ELC_W_CFG_PARAM_CHECKING_ENABLE
static fsp_err_t r_elc_w_common_parameter_checking(elc_w_instance_ctrl_t * p_instance_ctrl);

#endif

/***********************************************************************************************************************
 * Private global variables
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Global Variables
 **********************************************************************************************************************/

/** ELC API structure.  */
const elc_api_t g_elc_on_elc_w =
{
    .open                  = R_ELC_W_Open,
    .close                 = R_ELC_W_Close,
    .softwareEventGenerate = R_ELC_W_SoftwareEventGenerate,
    .linkSet               = R_ELC_W_LinkSet,
    .linkBreak             = R_ELC_W_LinkBreak,
    .enable                = R_ELC_W_Enable,
    .disable               = R_ELC_W_Disable,
};

/*******************************************************************************************************************//**
 * @addtogroup ELC_W
 * @{
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

/*******************************************************************************************************************//**
 * Initialize all the links in the Event Link Controller. Implements @ref elc_api_t::open
 *
 * The configuration structure passed in to this function includes links for every event source included in the ELC
 * and sets them all at once. To set or clear an individual link use R_ELC_W_LinkSet and R_ELC_W_LinkBreak respectively.
 *
 * Example:
 * @snippet r_elc_w_example.c R_ELC_W_Open
 *
 * @retval FSP_SUCCESS             Initialization was successful
 * @retval FSP_ERR_ASSERTION       p_ctrl or p_cfg was NULL
 * @retval FSP_ERR_ALREADY_OPEN    The module is currently open
 *
 **********************************************************************************************************************/
fsp_err_t R_ELC_W_Open (elc_ctrl_t * const p_ctrl, elc_cfg_t const * const p_cfg)
{
    uint32_t i;
    uint32_t i_shift = 1;

    elc_w_instance_ctrl_t * p_instance_ctrl = (elc_w_instance_ctrl_t *) p_ctrl;

#if ELC_W_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_ctrl);
    FSP_ASSERT(NULL != p_cfg);
    FSP_ERROR_RETURN(ELC_W_OPEN != p_instance_ctrl->open, FSP_ERR_ALREADY_OPEN);
#endif

    /* Loop through all links and set or clear them in the ELC block */
    for (i = 0; i < ELC_PERIPHERAL_NUM; i++)
    {
        /* Check to ensure the MCU we are using actually has this event link option */
        if (BSP_FEATURE_ELC_PERIPHERAL_MASK & i_shift)
        {
            *(ELC_W_PRV_ELSR_ADDR(i)) = p_cfg->link[i];
        }

        i_shift <<= 1;
    }

    // Configure groups
    elc_w_extended_cfg_t const * p_extend = p_cfg->p_extend;
    i = 0;
    while (i < ELC_W_ELGRP_NUM)
    {
        if (p_extend)
        {
            *(ELC_W_PRV_ELGRP_AB_ADDR(i)) = p_extend->group[i].elc_elgrp_ab;
            *(ELC_W_PRV_ELGRP_CD_ADDR(i)) = p_extend->group[i].elc_elgrp_cd;
        }
        else
        {
            *(ELC_W_PRV_ELGRP_AB_ADDR(i)) = 0;
            *(ELC_W_PRV_ELGRP_CD_ADDR(i)) = 0;
        }

        i++;
    }

    /* Set driver status to open */
    p_instance_ctrl->open = ELC_W_OPEN;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Globally disable ELC linking. Implements @ref elc_api_t::close
 *
 * @retval FSP_SUCCESS             The ELC was successfully disabled
 * @retval FSP_ERR_ASSERTION       p_ctrl was NULL
 * @retval FSP_ERR_NOT_OPEN        The module has not been opened
 *
 **********************************************************************************************************************/
fsp_err_t R_ELC_W_Close (elc_ctrl_t * const p_ctrl)
{
    elc_w_instance_ctrl_t * p_instance_ctrl = (elc_w_instance_ctrl_t *) p_ctrl;

#if ELC_W_CFG_PARAM_CHECKING_ENABLE
    fsp_err_t err = r_elc_w_common_parameter_checking(p_instance_ctrl);
    FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
#endif

    /* Set state to closed */
    p_instance_ctrl->open = ELC_W_CLOSED;

    /* Globally disable the operation of the Event Link Controller */
    ELC_W_PRV_SARA_BASE(ELC_ELC_ELCSARA_REG_ELC_ELCR_SA_Msk)->ELC_ELCR_REG = ELC_W_ELCR_ELCON_DISABLE;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Generate a software event in the Event Link Controller. Implements @ref elc_api_t::softwareEventGenerate
 *
 * Example:
 * @snippet r_elc_w_example.c R_ELC_W_SoftwareEventGenerate
 *
 * @retval FSP_SUCCESS             Initialization was successful
 * @retval FSP_ERR_ASSERTION       Invalid event number or p_ctrl was NULL
 * @retval FSP_ERR_NOT_OPEN        The module has not been opened
 **********************************************************************************************************************/
fsp_err_t R_ELC_W_SoftwareEventGenerate (elc_ctrl_t * const p_ctrl, elc_software_event_t event_number)
{
#if ELC_W_CFG_PARAM_CHECKING_ENABLE
    elc_w_instance_ctrl_t * p_instance_ctrl = (elc_w_instance_ctrl_t *) p_ctrl;
    fsp_err_t               err             = r_elc_w_common_parameter_checking(p_instance_ctrl);
    FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
#else
    FSP_PARAMETER_NOT_USED(p_ctrl);
#endif

    volatile uint32_t * p_elsegrn;
    if (event_number == 0)
    {
        p_elsegrn = &ELC_W_PRV_SARA_BASE(ELC_ELC_ELCSARA_REG_ELC_ELSEGR0_SA_Msk)->ELC_ELSEGR0_REG;
    }
    else
    {
        p_elsegrn = &ELC_W_PRV_SARA_BASE(ELC_ELC_ELCSARA_REG_ELC_ELSEGR1_SA_Msk)->ELC_ELSEGR1_REG;
    }

    /* Step 1. enable the ELSEGR0 register for writing */
    *p_elsegrn = ELC_W_ELSEGRN_STEP1;

    /* Step 2. Enable the SEG bit for writing */
    *p_elsegrn = ELC_W_ELSEGRN_STEP2;

    /* Step 3. Set the SEG bit which causes the software event generation */
    *p_elsegrn = ELC_W_ELSEGRN_STEP3;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Create a single event link. Implements @ref elc_api_t::linkSet
 *
 * Example:
 * @snippet r_elc_w_example.c R_ELC_W_LinkSet
 *
 * @retval FSP_SUCCESS             Initialization was successful
 * @retval FSP_ERR_ASSERTION       p_ctrl was NULL
 * @retval FSP_ERR_NOT_OPEN        The module has not been opened
 *
 **********************************************************************************************************************/
fsp_err_t R_ELC_W_LinkSet (elc_ctrl_t * const p_ctrl, elc_peripheral_t peripheral, elc_event_t signal)
{
#if ELC_W_CFG_PARAM_CHECKING_ENABLE
    elc_w_instance_ctrl_t * p_instance_ctrl = (elc_w_instance_ctrl_t *) p_ctrl;
    fsp_err_t               err             = r_elc_w_common_parameter_checking(p_instance_ctrl);
    FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
#else
    FSP_PARAMETER_NOT_USED(p_ctrl);
#endif

    /* Set the event link register for the corresponding peripheral to the given signal */
    *ELC_W_PRV_ELSR_ADDR(peripheral) = signal;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Break an event link. Implements @ref elc_api_t::linkBreak
 *
 * @retval FSP_SUCCESS             Event link broken
 * @retval FSP_ERR_ASSERTION       p_ctrl was NULL
 * @retval FSP_ERR_NOT_OPEN        The module has not been opened
 *
 **********************************************************************************************************************/
fsp_err_t R_ELC_W_LinkBreak (elc_ctrl_t * const p_ctrl, elc_peripheral_t peripheral)
{
#if ELC_W_CFG_PARAM_CHECKING_ENABLE
    elc_w_instance_ctrl_t * p_instance_ctrl = (elc_w_instance_ctrl_t *) p_ctrl;
    fsp_err_t               err             = r_elc_w_common_parameter_checking(p_instance_ctrl);
    FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
#else
    FSP_PARAMETER_NOT_USED(p_ctrl);
#endif

    /* Clear the corresponding peripheral event link register to break the link */
    *ELC_W_PRV_ELSR_ADDR(peripheral) = ELC_EVENT_NONE;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Enable the operation of the Event Link Controller. Implements @ref elc_api_t::enable
 *
 * @retval FSP_SUCCESS           ELC enabled.
 * @retval FSP_ERR_ASSERTION     p_ctrl was NULL
 * @retval FSP_ERR_NOT_OPEN      The module has not been opened
 *
 **********************************************************************************************************************/
fsp_err_t R_ELC_W_Enable (elc_ctrl_t * const p_ctrl)
{
#if ELC_W_CFG_PARAM_CHECKING_ENABLE
    elc_w_instance_ctrl_t * p_instance_ctrl = (elc_w_instance_ctrl_t *) p_ctrl;
    fsp_err_t               err             = r_elc_w_common_parameter_checking(p_instance_ctrl);
    FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
#else
    FSP_PARAMETER_NOT_USED(p_ctrl);
#endif

    /* Globally enable ELC function */
    ELC_W_PRV_SARA_BASE(ELC_ELC_ELCSARA_REG_ELC_ELCR_SA_Msk)->ELC_ELCR_REG = ELC_W_ELCR_ELCON_ENABLE;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Disable the operation of the Event Link Controller. Implements @ref elc_api_t::disable
 *
 * @retval FSP_SUCCESS           ELC disabled.
 * @retval FSP_ERR_ASSERTION     p_ctrl was NULL
 * @retval FSP_ERR_NOT_OPEN      The module has not been opened
 *
 **********************************************************************************************************************/
fsp_err_t R_ELC_W_Disable (elc_ctrl_t * const p_ctrl)
{
#if ELC_W_CFG_PARAM_CHECKING_ENABLE
    elc_w_instance_ctrl_t * p_instance_ctrl = (elc_w_instance_ctrl_t *) p_ctrl;
    fsp_err_t               err             = r_elc_w_common_parameter_checking(p_instance_ctrl);
    FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
#else
    FSP_PARAMETER_NOT_USED(p_ctrl);
#endif

    /* Globally disable ELC function */
    ELC_W_PRV_SARA_BASE(ELC_ELC_ELCSARA_REG_ELC_ELCR_SA_Msk)->ELC_ELCR_REG = ELC_W_ELCR_ELCON_DISABLE;

    return FSP_SUCCESS;
}

/***********************************************************************************************************************
 * Private Functions
 **********************************************************************************************************************/

/*******************************************************************************************************************//**
 * @} (end addtogroup ELC_W)
 **********************************************************************************************************************/

#if ELC_W_CFG_PARAM_CHECKING_ENABLE

/*******************************************************************************************************************//**
 * Verifies the control structure is not NULL and the module is open. This reduces code size when the error logger is
 * used.
 *
 * @param[in]  p_instance_ctrl          Pointer to instance control structure.
 *
 * @retval FSP_SUCCESS                  No error detected.
 * @retval FSP_ERR_ASSERTION            Invalid input argument.
 * @retval FSP_ERR_NOT_OPEN             Module is not open.
 **********************************************************************************************************************/
static fsp_err_t r_elc_w_common_parameter_checking (elc_w_instance_ctrl_t * p_instance_ctrl)
{
    FSP_ASSERT(NULL != p_instance_ctrl);
    FSP_ERROR_RETURN(ELC_W_OPEN == p_instance_ctrl->open, FSP_ERR_NOT_OPEN);

    return FSP_SUCCESS;
}

#endif
