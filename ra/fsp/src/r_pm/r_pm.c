/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/
#include "r_pm.h"
#include "../bsp_w/mcu/all/bsp_preferred_reg_values.h"

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/
#define PM_PRV_PDC_MAX_PENDING_MEM         (8)
#define PM_PRV_WAKE_UP_ENTRIES_MAX         (16U)
#define PM_PRV_ADDRESS_MASK                (0x0FFFFFFF)
#define PM_PRV_NVM_ADDRESS_START           (0x04000000)
#define PM_PRV_HIBERN_PULL_DOWN_ENABLE     (1)
#define PM_PRV_HIBERN_PULL_UP_ENABLE       (2)
#define PM_PRV_FAST_WAKE_UP_VDD_VALUE      (0XC)
#if defined CRG_TOP_RAM_RETAIN_REG_RET_MACRAM0_Msk
 #if BSP_MCU_GROUP_RA6B2
  #define PM_PRV_MACRAM_RETAIN_MASK        (CRG_TOP_RAM_RETAIN_REG_RET_MACRAM0_Msk | \
                                            CRG_TOP_RAM_RETAIN_REG_RET_MACRAM1_Msk | \
                                            CRG_TOP_RAM_RETAIN_REG_RET_MACRAM2_Msk)

 #else
  #define PM_PRV_MACRAM_RETAIN_MASK        (CRG_TOP_RAM_RETAIN_REG_RET_MACRAM0_Msk | \
                                            CRG_TOP_RAM_RETAIN_REG_RET_MACRAM1_Msk | \
                                            CRG_TOP_RAM_RETAIN_REG_RET_MACRAM2_Msk | \
                                            CRG_TOP_RAM_RETAIN_REG_RET_MACRAM3_Msk)
 #endif
#elif defined CRG_TOP_RAM_RETAIN_REG_RET_CMACRAM_Msk
 #define PM_PRV_MACRAM_RETAIN_MASK         (CRG_TOP_RAM_RETAIN_REG_RET_CMACRAM_Msk |     \
                                            CRG_TOP_RAM_RETAIN_REG_RET_ARPRAM_Msk |      \
                                            CRG_TOP_RAM_RETAIN_REG_RET_WIFI_KSRRAM_Msk | \
                                            CRG_TOP_RAM_RETAIN_REG_RET_WIFI_AGCRAM_Msk)
#endif
#if defined(CRG_AON_HIBERN_CTRL_REG_WKUP_P0_09_IE_Msk)
 #define PM_HIBERNATION_DEFAULT_OPTIONS    (CRG_AON_HIBERN_CTRL_REG_WKUP_P0_09_IE_Msk | \
                                            CRG_AON_HIBERN_CTRL_REG_WKUP_P0_14_IE_Msk)
#elif defined(CRG_AON_HIBERN_CTRL_REG_WKUP_P0_16_IE_Msk)
 #define PM_HIBERNATION_DEFAULT_OPTIONS    (CRG_AON_HIBERN_CTRL_REG_WKUP_P0_16_IE_Msk | \
                                            CRG_AON_HIBERN_CTRL_REG_WKUP_P0_21_IE_Msk)
#else
 #define PM_HIBERNATION_DEFAULT_OPTIONS    (0)
#endif

#define PM_OPEN                            (0x0000504D) // "PM" in ASCII

/***********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Private global variables
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Exported global variables (to be accessed by other files)
 **********************************************************************************************************************/
bool goto_deepsleep(void);

/***********************************************************************************************************************
 * Global Variables
 **********************************************************************************************************************/
const pm_api_t g_pm_on_pm =
{
    .open        = R_PM_Open,
    .close       = R_PM_Close,
    .reconfigure = R_PM_Reconfigure,
    .modeEnter   = R_PM_ModeEnter,
};

#if BSP_FEATURE_PM_SENSE_AND_REACT_SUPPORTED
static uint32_t g_pm_force_sleep_transition  = 0;
static uint32_t g_pm_force_active_transition = 0;
#endif

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Private Functions
 **********************************************************************************************************************/
#if PM_CFG_PARAM_CHECKING_ENABLE
static fsp_err_t r_pm_mcu_specific_low_power_check(pm_cfg_t const * const p_cfg);

#endif
static fsp_err_t r_pm_configure(pm_instance_ctrl_t * const p_ctrl, bool clear_state);
static void      r_pm_configure_domains(pm_instance_ctrl_t * const p_ctrl);
static void      r_pm_pd_ctrl_entry_translate(pm_wake_cfg_t pm_entry, bsp_pd_ctrl_entry_t * pd_ctrl_entry);
static void      r_pm_acknowledge_entries(void);
static void      r_pm_xtal_clock_control(void);
static uint8_t   r_pm_enter_sleep(pm_instance_ctrl_t * p_ctrl);
static fsp_err_t r_pm_low_power_enter(pm_instance_ctrl_t * const p_ctrl);

/* ISR function prototype. */
void r_pm_syscpu_isr(void);

/*******************************************************************************************************************//**
 * @addtogroup PM
 * @{
 **********************************************************************************************************************/

/*******************************************************************************************************************//**
 * Performs any necessary initialization
 *
 * @retval     FSP_SUCCESS                   PM instance opened
 * @retval     FSP_ERR_ASSERTION             One of the following:
 *                                           - Null Pointer
 *                                           - Configuration violates VDD rail limitations.
 * @retval     FSP_ERR_ALREADY_OPEN          PM instance is already open
 * @retval     FSP_ERR_INVALID_ARGUMENT      One of the following:
 *                                            - System may enter sleep mode, but no wakeup sources provided.
 *                                            - More wakeup sources than available HW entries provided.
 *                                            - Invalid threshold for cancelling Sense and React mode.
 * @retval     FSP_ERR_IRQ_BSP_DISABLED Invalid IRQ provided in Sense and React mode with SYSCPU enabled.
 * @retval     FSP_ERR_INVALID_MODE          One of the following:
 *                                            - Null Sense and React work function
 *                                            - Invalid Sense and React work function
 *                                            - Invalid Sense and React work function argument
 **********************************************************************************************************************/
fsp_err_t R_PM_Open (pm_ctrl_t * const p_api_ctrl, pm_cfg_t const * const p_cfg)
{
    pm_instance_ctrl_t * p_ctrl = (pm_instance_ctrl_t *) p_api_ctrl;
    fsp_err_t            err    = FSP_SUCCESS;
#if PM_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_api_ctrl);
    FSP_ASSERT(NULL != p_cfg);
    if (p_cfg->power_mode != PM_MODE_HIBERNATION)
    {
        FSP_ASSERT(NULL != p_cfg->p_extend);
    }

    FSP_ERROR_RETURN(PM_OPEN != p_ctrl->open, FSP_ERR_ALREADY_OPEN);
    err = r_pm_mcu_specific_low_power_check(p_cfg);
    FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
#endif

    /* Save the configuration  */
    p_ctrl->p_cfg = p_cfg;

#if BSP_FEATURE_PM_SENSE_AND_REACT_SUPPORTED
    pm_extended_cfg_t * p_extend = (pm_extended_cfg_t *) p_cfg->p_extend;

    if (p_extend && p_extend->p_sense_react_cfg)
    {
        p_ctrl->p_sense_react_work      = p_extend->p_sense_react_cfg->p_sense_react_work;
        p_ctrl->p_sense_react_work_args = p_extend->p_sense_react_cfg->p_sense_react_work_args;
    }
#endif

    if (PM_MODE_IDLE != p_cfg->power_mode)
    {
        err = r_pm_configure(p_ctrl, true);
        FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
    }

    r_pm_configure_domains(p_ctrl);

    p_ctrl->open = PM_OPEN;

    return err;
}

/*******************************************************************************************************************//**
 * Configure a low power mode
 *
 * NOTE: This function does not enter the low power mode, it only configures parameters of the mode.
 *
 * @retval     FSP_SUCCESS                   Low power mode successfully applied
 * @retval     FSP_ERR_ASSERTION             One of the following:
 *                                           - Null Pointer
 *                                           - Configuration violates VDD rail limitations.
 * @retval     FSP_ERR_NOT_OPEN              PM instance is not open
 * @retval     FSP_ERR_INVALID_ARGUMENT      One of the following:
 *                                            - System may enter sleep mode, but no wakeup sources provided.
 *                                            - More wakeup sources than available HW entries provided.
 *                                            - Invalid threshold for cancelling Sense and React mode.
 * @retval     FSP_ERR_IRQ_BSP_DISABLED Invalid IRQ provided in Sense and React mode with SYSCPUT enabled.
 * @retval     FSP_ERR_INVALID_MODE          One of the following:
 *                                            - Null Sense and React work function
 *                                            - Invalid Sense and React work function
 *                                            - Invalid Sense and React work function argument
 **********************************************************************************************************************/
fsp_err_t R_PM_Reconfigure (pm_ctrl_t * const p_api_ctrl, pm_cfg_t const * const p_cfg)
{
    pm_instance_ctrl_t * p_ctrl = (pm_instance_ctrl_t *) p_api_ctrl;
    fsp_err_t            err    = FSP_SUCCESS;
#if PM_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_api_ctrl);
    FSP_ASSERT(NULL != p_cfg);
    FSP_ASSERT(NULL != p_cfg->p_extend);
    FSP_ERROR_RETURN(PM_OPEN == p_ctrl->open, FSP_ERR_NOT_OPEN);
    err = r_pm_mcu_specific_low_power_check(p_cfg);
    FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
#endif

    /* Save the configuration  */
    p_ctrl->p_cfg = p_cfg;

#if BSP_FEATURE_PM_SENSE_AND_REACT_SUPPORTED
    pm_extended_cfg_t * p_extend = (pm_extended_cfg_t *) p_cfg->p_extend;

    if (p_extend && p_extend->p_sense_react_cfg)
    {
        p_ctrl->p_sense_react_work      = p_extend->p_sense_react_cfg->p_sense_react_work;
        p_ctrl->p_sense_react_work_args = p_extend->p_sense_react_cfg->p_sense_react_work_args;
    }
#endif

    /* Keep domains of type PM_DOMAIN_STATE_TRIGGERED up, so that they are not temporarily disabled when resetting the PDC entries. */
    for (uint8_t it = 0; it < p_cfg->domain_cfg_len; it++)
    {
        if ((PM_DOMAIN_STATE_TRIGGERED == p_cfg->p_domain_cfg[it].state) &&
            bsp_pd_is_up_check(p_cfg->p_domain_cfg[it].domain))
        {
            bsp_pd_enable(p_cfg->p_domain_cfg[it].domain);
        }
    }

    if (PM_MODE_IDLE != p_cfg->power_mode)
    {
        err = r_pm_configure(p_ctrl, false);
        FSP_ERROR_RETURN(FSP_SUCCESS == err, err);
    }

    r_pm_configure_domains(p_ctrl);

    return err;
}

/*******************************************************************************************************************//**
 * Enter the requested low power mode (sleep/sense and react).
 *
 * Function will return after waking from the low power mode.
 *
 * @retval     FSP_SUCCESS                   Successful.
 * @retval     FSP_ERR_ASSERTION             Null pointer.
 * @retval     FSP_ERR_NOT_OPEN              PM instance is not open
 * @retval     FSP_ERR_IN_USE                Ongoing DMA/DTC transaction blocks transition to low power mode.
 * @retval     FSP_ERR_ABORTED               One of the following:
 *                                            - Sleep mode could not be entered because a wakeup trigger was received.
 *                                            - Sense and React mode could not be entered, because CMAC is active.
 *                                            - SYSCPU could not be powered off in Sense and React mode, because a
 *                                              wakeup trigger was received.
 **********************************************************************************************************************/
fsp_err_t R_PM_ModeEnter (pm_ctrl_t * const p_api_ctrl)
{
    pm_instance_ctrl_t * p_ctrl = (pm_instance_ctrl_t *) p_api_ctrl;
    fsp_err_t            err    = FSP_SUCCESS;
#if PM_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_ctrl);
    FSP_ERROR_RETURN(PM_OPEN == p_ctrl->open, FSP_ERR_NOT_OPEN);
#endif

#if BSP_FEATURE_PM_SENSE_AND_REACT_SUPPORTED
    pm_cfg_t          * p_cfg    = (pm_cfg_t *) p_ctrl->p_cfg;
    pm_extended_cfg_t * p_extend = (pm_extended_cfg_t *) p_cfg->p_extend;

    uint64_t * nvic_set   = (uint64_t *) &NVIC->ISER;
    uint64_t * nvic_clear = (uint64_t *) &NVIC->ICER;
    uint64_t   nvic_state = 0;

    if ((PM_MODE_SENSE_REACT == p_cfg->power_mode) &&
        (PM_SENSE_REACT_SYSCPU_ENABLED == p_extend->p_sense_react_cfg->sys_state))
    {
        nvic_state  = *nvic_set;
        *nvic_clear = ~p_extend->p_sense_react_cfg->irq_map;
    }
#endif

    err = r_pm_low_power_enter(p_ctrl);

#if BSP_FEATURE_PM_SENSE_AND_REACT_SUPPORTED
    if ((PM_MODE_SENSE_REACT == p_cfg->power_mode) &&
        (PM_SENSE_REACT_SYSCPU_ENABLED == p_extend->p_sense_react_cfg->sys_state))
    {
        *nvic_set = nvic_state;
    }
#endif

    return err;
}

/*******************************************************************************************************************//**
 * Close the PM Instance
 *
 * @retval     FSP_SUCCESS        PM driver closed
 * @retval     FSP_ERR_NOT_OPEN   PM instance is not open
 * @retval     FSP_ERR_ASSERTION  Null Pointer
 **********************************************************************************************************************/
fsp_err_t R_PM_Close (pm_ctrl_t * const p_api_ctrl)
{
    pm_instance_ctrl_t * p_ctrl = (pm_instance_ctrl_t *) p_api_ctrl;
#if PM_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_api_ctrl);
    FSP_ERROR_RETURN(PM_OPEN == p_ctrl->open, FSP_ERR_NOT_OPEN);
#endif

    /* Enable all power domains. */
    for (uint8_t pd = 0; pd < BSP_PD_ID_COUNT; pd++)
    {
        bsp_pd_enable(pd);
    }

    bsp_pd_ctrl_entry_reset(0, 0, 0);

    PMU_ANA->PMU_SLEEP_REG  &= ~(PMU_ANA_PMU_SLEEP_REG_ENABLE_FAST_SWITCH_Msk | PMU_ANA_PMU_SLEEP_REG_FAST_WAKEUP_Msk);
    CRG_TOP->RAM_RETAIN_REG  = 0;
    CRG_AON->HIBERN_CTRL_REG = PM_HIBERNATION_DEFAULT_OPTIONS;
    PMU_ANA->HIBERN_EN_REG   = 0;

    p_ctrl->open = 0;

    return FSP_SUCCESS;
}

#if (BSP_FEATURE_PM_SENSE_AND_REACT_SUPPORTED)
BSP_PLACE_CODE_IN_RAM fsp_err_t R_PM_ActiveForce (pm_ctrl_t * const p_api_ctrl)
{
    pm_instance_ctrl_t * p_ctrl = (pm_instance_ctrl_t *) p_api_ctrl;
 #if PM_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_api_ctrl);
    FSP_ERROR_RETURN(PM_OPEN == p_ctrl->open, FSP_ERR_NOT_OPEN);
 #endif
    pm_sense_react_cfg_t const * p_snr = ((pm_extended_cfg_t const *) p_ctrl->p_cfg->p_extend)->p_sense_react_cfg;

    if ((PM_MODE_SENSE_REACT != p_ctrl->p_cfg->power_mode) || (PM_SENSE_REACT_SYSCPU_ENABLED != p_snr->sys_state))
    {
        return FSP_ERR_INVALID_MODE;
    }

    g_pm_force_active_transition = 1;

    return FSP_SUCCESS;
}

BSP_PLACE_CODE_IN_RAM fsp_err_t R_PM_SleepForce (pm_ctrl_t * const p_api_ctrl)
{
    pm_instance_ctrl_t * p_ctrl = (pm_instance_ctrl_t *) p_api_ctrl;
 #if PM_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_api_ctrl);
    FSP_ERROR_RETURN(PM_OPEN == p_ctrl->open, FSP_ERR_NOT_OPEN);
 #endif
    pm_sense_react_cfg_t const * p_snr = ((pm_extended_cfg_t const *) p_ctrl->p_cfg->p_extend)->p_sense_react_cfg;

    if ((PM_MODE_SENSE_REACT != p_ctrl->p_cfg->power_mode) || (PM_SENSE_REACT_SYSCPU_ENABLED != p_snr->sys_state))
    {
        return FSP_ERR_INVALID_MODE;
    }

    g_pm_force_sleep_transition = 1;

    return FSP_SUCCESS;
}

#endif

/*******************************************************************************************************************//**
 * Generate a software event by setting a PDC LUT entry as pending.
 *
 * @param[in]  p_api_ctrl       Pointer to the control structure.
 * @param[in]  wake_source_idx  Index of the PDC LUT entry to set pending.
 *
 * @retval     FSP_SUCCESS              Event generated successfully.
 * @retval     FSP_ERR_ASSERTION        Null control pointer.
 * @retval     FSP_ERR_NOT_OPEN         PM instance is not open.
 * @retval     FSP_ERR_INVALID_ARGUMENT Invalid PDC entry index or entry configuration.
 *
 * Example: @snippet r_pm_example.c R_PM_SoftwareEventGenerate
 **********************************************************************************************************************/
fsp_err_t R_PM_SoftwareEventGenerate (pm_ctrl_t * const p_api_ctrl, uint32_t wake_source_idx)
{
    pm_instance_ctrl_t * p_ctrl = (pm_instance_ctrl_t *) p_api_ctrl;
#if PM_CFG_PARAM_CHECKING_ENABLE
    FSP_ASSERT(NULL != p_api_ctrl);
    FSP_ERROR_RETURN(PM_OPEN == p_ctrl->open, FSP_ERR_NOT_OPEN);
#else
    FSP_PARAMETER_NOT_USED(p_ctrl);
#endif

    FSP_ERROR_RETURN(wake_source_idx < BSP_FEATURE_PD_CTRL_VALID_ENTRIES, FSP_ERR_INVALID_ARGUMENT);
    FSP_ERROR_RETURN(BSP_PD_CTRL_SUCCESS == bsp_pd_ctrl_pending_set(wake_source_idx), FSP_ERR_INVALID_ARGUMENT);

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * @} (end addtogroup PM)
 **********************************************************************************************************************/

/*******************************************************************************************************************//**
 * ISR for PDC_SYSCPU_IRQ, which is used to exit Sense and React mode, if a wakeup trigger has occurred.
 **********************************************************************************************************************/
#if (BSP_FEATURE_PM_SENSE_AND_REACT_SUPPORTED)
BSP_PLACE_CODE_IN_RAM void r_pm_syscpu_isr (void)
{
    IRQn_Type            irq    = R_FSP_CurrentIrqGet();
    pm_instance_ctrl_t * p_ctrl = R_FSP_IsrContextGet(irq);

    PDC->PDC_SET_PDSYS_POWER_MODE_REG = 1;

    for (uint32_t idx = 0; idx < BSP_FEATURE_PD_CTRL_VALID_ENTRIES; idx++)
    {
        uint32_t index_mask = 1U << idx;

        if (PDC->PDC_PENDING_CM33_REG & index_mask)
        {
            PDC->PDC_ACKNOWLEDGE_REG = idx;
        }
    }

    R_BSP_IrqClearPending(irq);

    R_PM_ActiveForce(p_ctrl);
}

#endif

#if PM_CFG_PARAM_CHECKING_ENABLE

/*******************************************************************************************************************//**
 * Verifies all MCU specific settings related to low power modes
 * @param      p_cfg                    The MCU specific configuration
 *
 * @retval     FSP_SUCCESS              Configuration is valid
 * @retval     FSP_ERR_INVALID_ARGUMENT One of the following:
 *                                      - System may enter sleep mode, but no wakeup sources provided.
 *                                      - More wakeup sources than available HW entries provided.
 *                                      - Invalid threshold for cancelling Sense and React mode.
 * @retval     FSP_ERR_IRQ_BSP_DISABLED Invalid IRQ provided in Sense and React mode with SYSCPUT enabled.
 * @retval     FSP_ERR_INVALID_MODE     One of the following:
 *                                      - Null Sense and React work function
 *                                      - Invalid Sense and React work function
 *                                      - Invalid Sense and React work function argument
 * @retval     FSP_ERR_ASSERTION        Configuration violates VDD rail limitations.
 **********************************************************************************************************************/
static fsp_err_t r_pm_mcu_specific_low_power_check (pm_cfg_t const * const p_cfg)
{
    pm_extended_cfg_t const * p_extend = (pm_extended_cfg_t const *) p_cfg->p_extend;

    if (PM_MODE_SLEEP == p_cfg->power_mode)
    {
        FSP_ERROR_RETURN(p_cfg->wake_cfg_len > 0, FSP_ERR_INVALID_ARGUMENT);
        FSP_ERROR_RETURN(NULL != p_cfg->p_wake_cfg, FSP_ERR_INVALID_ARGUMENT);

        if (PM_WAKE_MODE_FAST == p_extend->wakeup_mode)
        {
            /*In Fast wake-up, the VDD rail should be kept at 0.8V during Sleep.*/
            FSP_ERROR_RETURN(PM_PRV_FAST_WAKE_UP_VDD_VALUE == PMU_ANA->POWER_LEVEL_REG_b.VDD_LEVEL_SLEEP,
                             FSP_ERR_ASSERTION);
        }
    }
    else if (PM_MODE_HIBERNATION == p_cfg->power_mode)
    {
        FSP_ERROR_RETURN(NULL != p_cfg->p_hibern_wake_cfg, FSP_ERR_INVALID_ARGUMENT);
        FSP_ERROR_RETURN(p_cfg->p_hibern_wake_cfg->sources > 1, FSP_ERR_INVALID_ARGUMENT)

        if (p_cfg->p_hibern_wake_cfg->sources &
            (PM_HIBERN_WAKE_SOURCE_RTC_ALRM | PM_HIBERN_WAKE_SOURCE_RTC_RO |
             PM_HIBERN_WAKE_SOURCE_RTC_CAP))
        {
            uint8_t selected_lp_clk = CRG_TOP->CLK_CTRL_REG_b.LP_CLK_SEL + BSP_CLOCKS_SOURCE_CLOCK_RCLP;
            FSP_ERROR_RETURN((selected_lp_clk == BSP_CLOCKS_SOURCE_CLOCK_RCX ||
                              selected_lp_clk == BSP_CLOCKS_SOURCE_CLOCK_XTALK),
                             FSP_ERR_INVALID_HW_CONDITION);
        }
    }
    else
    {
 #if BSP_FEATURE_PM_SENSE_AND_REACT_SUPPORTED
        pm_sense_react_cfg_t const * p_snr_cfg = p_extend->p_sense_react_cfg;
        FSP_ERROR_RETURN((p_snr_cfg->sense_react_threshold > 0) ||
                         (PM_SENSE_REACT_SYSCPU_ENABLED == p_snr_cfg->sys_state),
                         FSP_ERR_INVALID_ARGUMENT);
        FSP_ERROR_RETURN(p_snr_cfg->sense_react_threshold < PM_PRV_PDC_MAX_PENDING_MEM, FSP_ERR_INVALID_ARGUMENT);

        if (PM_SENSE_REACT_SYSCPU_ENABLED == p_snr_cfg->sys_state)
        {
            /* PDC IRQ is required to detect when a wakeup event has occurred. */
            FSP_ERROR_RETURN(FSP_INVALID_VECTOR != p_extend->irq, FSP_ERR_IRQ_BSP_DISABLED);
            FSP_ERROR_RETURN(BSP_IRQ_DISABLED != p_extend->ipl, FSP_ERR_IRQ_BSP_DISABLED);

            FSP_ERROR_RETURN(NULL != p_snr_cfg->p_sense_react_work, FSP_ERR_INVALID_MODE);
            FSP_ERROR_RETURN(
                (((uint32_t) p_snr_cfg->p_sense_react_work) & PM_PRV_ADDRESS_MASK) < PM_PRV_NVM_ADDRESS_START,
                FSP_ERR_INVALID_MODE);
            FSP_ERROR_RETURN(
                (((uint32_t) p_snr_cfg->p_sense_react_work_args) & PM_PRV_ADDRESS_MASK) < PM_PRV_NVM_ADDRESS_START,
                FSP_ERR_INVALID_MODE);

            /* SYSCPU can enter Sense and React to reduce power consumption while executing a function, and
             * then exit by setting g_pm_force_sense_react_exit. Therefore, wakeup sources are only required
             * if cancel sources are declared. Otherwise, we assume that the system will not sleep.
             */
            FSP_ERROR_RETURN(0 == p_snr_cfg->irq_map || p_cfg->wake_cfg_len > 0, FSP_ERR_INVALID_ARGUMENT);
        }
        else
        {
            FSP_ERROR_RETURN(p_cfg->wake_cfg_len > 0, FSP_ERR_INVALID_ARGUMENT);
            FSP_ERROR_RETURN(NULL != p_cfg->p_wake_cfg, FSP_ERR_INVALID_ARGUMENT);
        }

 #else
        FSP_PARAMETER_NOT_USED(p_extend);
 #endif
    }

    FSP_ERROR_RETURN(p_cfg->wake_cfg_len <= BSP_FEATURE_PD_CTRL_VALID_ENTRIES, FSP_ERR_INVALID_ARGUMENT);

    return FSP_SUCCESS;
}

#endif

/*******************************************************************************************************************//**
 * Configures all MCU specific settings related to low power modes
 *
 * @retval     FSP_SUCCESS     Configuration was applied successfully.
 **********************************************************************************************************************/
static fsp_err_t r_pm_configure (pm_instance_ctrl_t * const p_ctrl, bool clear_state)
{
    pm_cfg_t          * p_cfg    = (pm_cfg_t *) p_ctrl->p_cfg;
    pm_extended_cfg_t * p_extend = (pm_extended_cfg_t *) p_cfg->p_extend;

    if (PM_MODE_HIBERNATION == p_cfg->power_mode)
    {
#if BSP_MCU_GROUP_RA6B2
        uint32_t hibern_trig_lut[6] =
        {
            0,
            2 << CRG_AON_HIBERN_CTRL_REG_HIBERN_WKUP_MASK_Pos,
                1 << CRG_AON_HIBERN_CTRL_REG_HIBERN_WKUP_MASK_Pos,
                CRG_AON_HIBERN_CTRL_REG_HIBERN_WKUP_RTC_CAP_Msk | CRG_AON_HIBERN_CTRL_REG_HIBERN_RCLP_EN_Msk,
                CRG_AON_HIBERN_CTRL_REG_HIBERN_WKUP_RTC_RO_Msk | CRG_AON_HIBERN_CTRL_REG_HIBERN_RCLP_EN_Msk,
                CRG_AON_HIBERN_CTRL_REG_HIBERN_WKUP_RTC_ALARM_Msk | CRG_AON_HIBERN_CTRL_REG_HIBERN_RCLP_EN_Msk,
        };
#else
        uint32_t hibern_trig_lut[6] =
        {
            CRG_AON_HIBERN_CTRL_REG_HIBERN_WKUP_USB_Msk | CRG_AON_HIBERN_CTRL_REG_USB_AVAIL_EN_Msk,
            1 << CRG_AON_HIBERN_CTRL_REG_HIBERN_WKUP_MASK_Pos,
                2 << CRG_AON_HIBERN_CTRL_REG_HIBERN_WKUP_MASK_Pos,
                CRG_AON_HIBERN_CTRL_REG_HIBERN_WKUP_RTC_CAP_Msk | CRG_AON_HIBERN_CTRL_REG_HIBERN_RCLP_EN_Msk,
                CRG_AON_HIBERN_CTRL_REG_HIBERN_WKUP_RTC_RO_Msk | CRG_AON_HIBERN_CTRL_REG_HIBERN_RCLP_EN_Msk,
                CRG_AON_HIBERN_CTRL_REG_HIBERN_WKUP_RTC_ALARM_Msk | CRG_AON_HIBERN_CTRL_REG_HIBERN_RCLP_EN_Msk,
        };
#endif
#if BSP_MCU_GROUP_RA6B2
        uint32_t hibern_edge_lut[4] =
        {
            PM_PRV_HIBERN_PULL_DOWN_ENABLE << CRG_AON_HIBERN_CTRL_REG_HIBERN_WKUP_P0_09_PUPD_Pos,
                PM_PRV_HIBERN_PULL_UP_ENABLE << CRG_AON_HIBERN_CTRL_REG_HIBERN_WKUP_P0_09_PUPD_Pos,
                PM_PRV_HIBERN_PULL_DOWN_ENABLE << CRG_AON_HIBERN_CTRL_REG_HIBERN_WKUP_P0_14_PUPD_Pos,
                PM_PRV_HIBERN_PULL_UP_ENABLE << CRG_AON_HIBERN_CTRL_REG_HIBERN_WKUP_P0_14_PUPD_Pos,
        };
#else
        uint32_t hibern_edge_lut[4] =
        {
            PM_PRV_HIBERN_PULL_DOWN_ENABLE << CRG_AON_HIBERN_CTRL_REG_HIBERN_WKUP_P0_16_PUPD_Pos,
                PM_PRV_HIBERN_PULL_UP_ENABLE << CRG_AON_HIBERN_CTRL_REG_HIBERN_WKUP_P0_16_PUPD_Pos,
                PM_PRV_HIBERN_PULL_DOWN_ENABLE << CRG_AON_HIBERN_CTRL_REG_HIBERN_WKUP_P0_21_PUPD_Pos,
                PM_PRV_HIBERN_PULL_UP_ENABLE << CRG_AON_HIBERN_CTRL_REG_HIBERN_WKUP_P0_21_PUPD_Pos,
        };
#endif

        uint32_t                hibern_ctrl = PM_HIBERNATION_DEFAULT_OPTIONS;
        uint8_t                 lut_idx     = 0;
        pm_hibern_wake_source_t mask        = PM_HIBERN_WAKE_SOURCE_VUSB;

        while (mask <= PM_HIBERN_WAKE_SOURCE_RTC_ALRM)
        {
            if (p_cfg->p_hibern_wake_cfg->sources & mask)
            {
                hibern_ctrl |= hibern_trig_lut[lut_idx];
            }

            mask = (pm_hibern_wake_source_t) (mask << 1);
            lut_idx++;
        }

        hibern_ctrl |= ((uint32_t) p_cfg->p_hibern_wake_cfg->edges) <<
                       CRG_AON_HIBERN_CTRL_REG_HIBERN_WKUP_POL_Pos;

        for (uint8_t bit = 0; bit < 2; bit++)
        {
            bool is_enabled = p_cfg->p_hibern_wake_cfg->sources &
                              (PM_HIBERN_WAKE_SOURCE_PIN1 << bit);

            bool is_pullup = p_cfg->p_hibern_wake_cfg->edges & (1 << bit);

            if (!is_enabled)
            {
                /* If the pin is not a wakeup source, do not enable any resistors. */
                continue;
            }

            /* Index is:
             *   Pull-Down: 2 * bit     -> (0, 2)
             *   Pull-Up:   2 * bit + 1 -> (1, 3)
             */
            uint8_t idx = (uint8_t) (((uint32_t) bit << 1U) + (is_pullup ? 1U : 0U));

            hibern_ctrl |= hibern_edge_lut[idx];
        }

        CRG_AON->HIBERN_CTRL_REG = hibern_ctrl;

        PMU_ANA->HIBERN_EN_REG = 1;

        return FSP_SUCCESS;
    }

    uint32_t            kept_map;
    bsp_pd_ctrl_entry_t wakeup_entries[PM_PRV_WAKE_UP_ENTRIES_MAX];

    for (uint8_t idx = 0; idx < p_cfg->wake_cfg_len; idx++)
    {
        /* Populate wakeup_entries with user configuration. */
        r_pm_pd_ctrl_entry_translate(p_cfg->p_wake_cfg[idx], &wakeup_entries[idx]);
    }

    if (clear_state)
    {
        bsp_pd_ctrl_entry_reset(0, 0, 0);
        kept_map = 0;
    }
    else
    {
        /* Remove any entries that are no longer included in the user configuration. */
        bsp_pd_ctrl_entry_reset(wakeup_entries, p_cfg->wake_cfg_len, &kept_map);
    }

    for (uint8_t idx = 0; idx < p_cfg->wake_cfg_len; idx++)
    {
        uint32_t entry_idx;
        uint32_t idx_mask = (1 << idx);

        if (kept_map & idx_mask)
        {
            /* Entry already present in PDC LUT. */
            continue;
        }

        bsp_pd_ctrl_entry_write(wakeup_entries[idx], &entry_idx);

        bsp_pd_ctrl_pending_set(entry_idx);
        bsp_pd_ctrl_acknowledge(entry_idx);
    }

    r_pm_xtal_clock_control();

#if BSP_FEATURE_PM_SENSE_AND_REACT_SUPPORTED
    if ((PM_MODE_SENSE_REACT == p_cfg->power_mode) &&
        (PM_SENSE_REACT_SYSCPU_ENABLED == p_extend->p_sense_react_cfg->sys_state))
    {
        R_BSP_IrqCfg(p_extend->irq, p_extend->ipl, p_ctrl);
    }

    g_pm_force_active_transition = 0;
    g_pm_force_sleep_transition  = 0;
#endif

    uint32_t sleep_reg_val = PMU_ANA->PMU_SLEEP_REG;
    FSP_REG_VAR_FIELD_SET(PMU_ANA, PMU_SLEEP_REG, ENABLE_FAST_SWITCH, sleep_reg_val, p_extend->wakeup_mode);
    FSP_REG_VAR_FIELD_SET(PMU_ANA, PMU_SLEEP_REG, FAST_WAKEUP, sleep_reg_val, p_extend->wakeup_mode);
    PMU_ANA->PMU_SLEEP_REG = sleep_reg_val;

    CRG_TOP->RAM_RETAIN_REG = CRG_TOP_RAM_RETAIN_REG_RET_SYSRAM0_Msk | PM_PRV_MACRAM_RETAIN_MASK |
                              ((uint32_t) p_cfg->ram_cfg << CRG_TOP_RAM_RETAIN_REG_RET_SYSRAM1_Pos);

    PDC->PDC_CONFIG_REG = p_extend->flash_mode;

    return FSP_SUCCESS;
}

/*******************************************************************************************************************//**
 * Perform all necessary setup and teardown, enter the low power mode.
 *
 * @retval     FSP_SUCCESS                   Successfully entered and woke from low power mode.
 * @retval     FSP_ERR_ABORTED               One of the following:
 *                                            - Sleep mode could not be entered because a wakeup trigger was received.
 *                                            - Sense and React mode could not be entered, because CMAC is active.
 *                                            - SYSCPU could not be powered off in Sense and React mode, because a
 *                                              wakeup trigger was received.
 **********************************************************************************************************************/
BSP_PLACE_CODE_IN_RAM fsp_err_t r_pm_low_power_enter (pm_instance_ctrl_t * const p_ctrl)
{
    pm_cfg_t * p_cfg = (pm_cfg_t *) p_ctrl->p_cfg;
    uint32_t   ret   = 1;

    switch (p_cfg->power_mode)
    {
        case (PM_MODE_IDLE):
        {
            __DSB();
            __WFI();
            break;
        }

        case (PM_MODE_HIBERNATION):
        {
            bsp_pd_disable(BSP_PD_SYS);

            /* If device has not entered hibernation, there is an active PDC entry keeping it active.
             * Fallthrough to r_pm_enter_sleep to enter hibernation.
             */
            __attribute__((fallthrough));
        }

        case (PM_MODE_SLEEP):
        {
            r_pm_acknowledge_entries();
            ret = r_pm_enter_sleep(p_ctrl);
            break;
        }

#if BSP_FEATURE_PM_SENSE_AND_REACT_SUPPORTED
        case (PM_MODE_SENSE_REACT):
        {
            uint8_t                      pending_mem_mask;
            pm_extended_cfg_t          * p_extend  = (pm_extended_cfg_t *) p_cfg->p_extend;
            pm_sense_react_cfg_t const * p_snr_cfg = p_extend->p_sense_react_cfg;

            /* Set PD_MEM HW mutex to pending to keep PD_MEM on in low-power. */
            pending_mem_mask             = (uint8_t) (1 << p_snr_cfg->sense_react_threshold) - 1;
            PDC->PDC_SET_PENDING_MEM_REG = pending_mem_mask;

            r_pm_acknowledge_entries();
            if (PM_SENSE_REACT_SYSCPU_ENABLED == p_snr_cfg->sys_state)
            {
                R_BSP_IrqEnable(p_extend->irq);
            }

            /* System will enter Sense and React power mode at this point. */
            PDC->PDC_RESET_PDSYS_POWER_MODE_REG = 1;

            if (PM_SENSE_REACT_SYSCPU_DISABLED == p_snr_cfg->sys_state)
            {
                ret = r_pm_enter_sleep(p_ctrl);
            }
            else
            {
                p_ctrl->p_sense_react_work(p_ctrl->p_sense_react_work_args);

                while (!g_pm_force_active_transition && !g_pm_force_sleep_transition)
                {
                    __DSB();
                    __WFI();
                }

                if (g_pm_force_sleep_transition && !g_pm_force_active_transition)
                {
                    ret = r_pm_enter_sleep(p_ctrl);
                }
                else
                {
 #if (BSP_FEATURE_FLASH_NVMC_W_VERSION > 0)

                    /* Wait for the NVM to be ready for reads. */
  #if BSP_MCU_GROUP_RA6B2
                    FSP_HARDWARE_REGISTER_WAIT(NVMC->NVMC_STAT_REG_b.NVM_STANDBY, 1);
  #else
                    FSP_HARDWARE_REGISTER_WAIT(NVMC->NVMC_STAT_REG_b.NVM_STANDBY_MODE, 1);
  #endif
 #endif
                }
            }

            /*
             * Wakeup trigger was received, reset Sense and React control registers.
             * Otherwise, system will enter Sense and React again, immediately after PDC entries
             * are acknowledged.
             */
            PDC->PDC_SET_PDSYS_POWER_MODE_REG = 1;
            PDC->PDC_RESET_PENDING_MEM_REG    = pending_mem_mask;

            if (PM_SENSE_REACT_SYSCPU_ENABLED == p_snr_cfg->sys_state)
            {
                R_BSP_IrqDisable(p_extend->irq);
            }

            g_pm_force_sleep_transition  = 0;
            g_pm_force_active_transition = 0;

            break;
        }

#else
        case (PM_MODE_SENSE_REACT):
        {
            /*
             * Nothing to execute, since sense and react mode is not supported
             */
            break;
        }
#endif
    }

    return ret ? FSP_SUCCESS : FSP_ERR_ABORTED;
}

/*******************************************************************************************************************//**
 * Configure the state of all the power domains based on the user options.
 **********************************************************************************************************************/
static void r_pm_configure_domains (pm_instance_ctrl_t * const p_ctrl)
{
    pm_cfg_t * p_cfg = (pm_cfg_t *) p_ctrl->p_cfg;

    for (uint8_t it = 0; it < p_cfg->domain_cfg_len; it++)
    {
        bsp_power_domain_t pd = p_cfg->p_domain_cfg[it].domain;

        if ((BSP_PD_AON == pd) || (BSP_PD_MEM == pd))
        {
            continue;
        }

        if (BSP_PD_SYS == pd)
        {
            if ((p_cfg->wake_cfg_len > 0) &&
                (PM_MODE_IDLE != p_cfg->power_mode) &&
                (PM_MODE_HIBERNATION != p_cfg->power_mode))
            {
                bsp_pd_disable(BSP_PD_SYS);
            }
            else
            {
                bsp_pd_enable(BSP_PD_SYS);
            }

            continue;
        }

        switch (p_cfg->p_domain_cfg[it].state)
        {
            case PM_DOMAIN_STATE_ON:
            case PM_DOMAIN_STATE_CPU_ACTIVE:
            {
                bsp_pd_enable(pd);
                break;
            }

            case PM_DOMAIN_STATE_OFF:
            case PM_DOMAIN_STATE_TRIGGERED:
            {
                bsp_pd_disable(pd);
                break;
            }

            default:
            {
                break;
            }
        }
    }
}

static void r_pm_pd_ctrl_entry_translate (pm_wake_cfg_t pm_entry, bsp_pd_ctrl_entry_t * pd_ctrl_entry)
{
    bsp_pd_ctrl_options_t options_lut[] =
    {
        BSP_PD_CTRL_OPTIONS_ENABLE_XTAL,
#ifdef PDC_PDC_CTRL_REG_EN_TMR_Msk
        BSP_PD_CTRL_OPTIONS_ENABLE_TIM,
#endif
#ifdef PDC_PDC_CTRL_REG_EN_PER_Msk
        BSP_PD_CTRL_OPTIONS_ENABLE_PER,
#endif
#ifdef PDC_PDC_CTRL_REG_EN_COM_Msk
        BSP_PD_CTRL_OPTIONS_ENABLE_COM,
#endif
    };

    bsp_pd_ctrl_options_t options = (bsp_pd_ctrl_options_t) 0;

    for (uint8_t i = 0; i < BSP_FEATURE_PM_ENABLE_OPTIONS; i++)
    {
        if (pm_entry.en_options & (1 << i))
        {
            options |= options_lut[i];
        }
    }

    *pd_ctrl_entry = (bsp_pd_ctrl_entry_t)
    {
        (bsp_pd_ctrl_trig_select_t) pm_entry.source,
        pm_entry.trigger,
        options,
        (bsp_pd_ctrl_master_t) pm_entry.master,
    };
}

BSP_PLACE_CODE_IN_RAM static void r_pm_acknowledge_entries (void)
{
    for (uint8_t idx = 0; idx < BSP_FEATURE_PD_CTRL_VALID_ENTRIES; idx++)
    {
        bsp_pd_ctrl_acknowledge(idx);
    }
}

BSP_PLACE_CODE_IN_RAM static uint8_t r_pm_enter_sleep (pm_instance_ctrl_t * p_ctrl)
{
    uint8_t                 ret      = 1;
    pm_domain_cfg_t const * p_domain = p_ctrl->p_cfg->p_domain_cfg;

    for (uint8_t idx = 0; idx < p_ctrl->p_cfg->domain_cfg_len; idx++)
    {
        if (PM_DOMAIN_STATE_CPU_ACTIVE != p_domain[idx].state)
        {
            continue;
        }

        bsp_pd_disable(p_domain[idx].domain);
    }

    FSP_CRITICAL_SECTION_DEFINE;
    FSP_CRITICAL_SECTION_ENTER;

    ret = goto_deepsleep();

#if (BSP_FEATURE_FLASH_NVMC_W_VERSION > 0)

    /* Wait for the NVM to be ready for reads. */
 #if BSP_MCU_GROUP_RA6B2
    FSP_HARDWARE_REGISTER_WAIT(NVMC->NVMC_STAT_REG_b.NVM_STANDBY, 1);
 #else
    FSP_HARDWARE_REGISTER_WAIT(NVMC->NVMC_STAT_REG_b.NVM_STANDBY_MODE, 1);
 #endif
#endif

    for (uint8_t idx = 0; idx < p_ctrl->p_cfg->domain_cfg_len; idx++)
    {
        if (PM_DOMAIN_STATE_CPU_ACTIVE != p_domain[idx].state)
        {
            continue;
        }

        bsp_pd_enable(p_domain[idx].domain);
    }

#ifdef BSP_PRV_TCS_HANDLING_READY
    bsp_tcs_apply_reg_pairs(BSP_TCS_GID_PD_SYS);
 #if BSP_PRV_PLL_SUPPORTED
    if (CRG_TOP->CLK_CTRL_REG_b.RUNNING_AT_PLL)
    {
        /* Upon entering deep sleep, PDC normally switches the sys_clk to RCHS and then switches off PD_MEM.
         * Thus, if PLL used as sys_clk at this point, this means that the system did not enter deep sleep
         * for some reason and that PD_MEM remained on the whole time. Therefore, skip the PD_MEM TCS update
         * because those values include PLL configuration registers and rewriting them could disrupt PLL operation. */
        ;
    }
    else
    {
        bsp_tcs_apply_reg_pairs(BSP_TCS_GID_PD_MEM);
    }

 #else
    bsp_tcs_apply_reg_pairs(BSP_TCS_GID_PD_MEM);
 #endif
#endif

#if BSP_MCU_GROUP_RA6B1 || BSP_MCU_GROUP_RA6U1
    bsp_set_preferred_reg_values(BSP_PD_MEM);
#endif

    if (ret)
    {
        /* Wait for the NVM to be ready for reads. */
#if BSP_MCU_GROUP_RA6B2
        FSP_HARDWARE_REGISTER_WAIT(NVMC->NVMC_STAT_REG_b.NVM_STANDBY, 1);
#else
        FSP_HARDWARE_REGISTER_WAIT(NVMC->NVMC_STAT_REG_b.NVM_STANDBY_MODE, 1);
#endif
    }

    FSP_CRITICAL_SECTION_EXIT;

    return ret;
}

static void r_pm_xtal_clock_control (void)
{
    bsp_pd_ctrl_entry_t mask =
    {
        .trig_id        = BSP_PD_CTRL_FILTER_DONT_CARE,
        .trig_select    = (bsp_pd_ctrl_trig_select_t) BSP_PD_CTRL_FILTER_DONT_CARE,
        .wakeup_master  = (bsp_pd_ctrl_master_t) BSP_PD_CTRL_FILTER_DONT_CARE,
        .wakeup_options = BSP_PD_CTRL_OPTIONS_ENABLE_XTAL,
    };

    uint32_t idx;

#if XTAL32M_XTAL40M_CFG_REG_XTAL_PDC_CONTROL_Msk
    if (BSP_PD_CTRL_SUCCESS == bsp_pd_ctrl_entry_find(mask, 0, &idx))
    {
        XTAL32M->XTAL40M_CFG_REG_b.XTAL_PDC_CONTROL = 1;
    }
    else
    {
        XTAL32M->XTAL40M_CFG_REG_b.XTAL_PDC_CONTROL = 0;
    }

#else
    if (BSP_PD_CTRL_SUCCESS == bsp_pd_ctrl_entry_find(mask, 0, &idx))
    {
        XTAL32M->XTAL32M_CFG_REG_b.XTAL_PDC_CONTROL = 1;
    }
    else
    {
        XTAL32M->XTAL32M_CFG_REG_b.XTAL_PDC_CONTROL = 0;
    }
#endif
}
