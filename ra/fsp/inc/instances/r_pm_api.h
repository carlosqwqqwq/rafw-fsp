/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/*******************************************************************************************************************//**
 * @ingroup RENESAS_POWER_INTERFACES
 * @defgroup PM_API Power Modes Interface
 * @brief Interface for accessing low power modes.
 *
 * @section PM_API_SUMMARY Summary
 * This section defines the API for the PM (Power Modes) Driver.
 * The PM Driver provides functions for controlling power consumption by configuring the state of
 * the available power domains, the retainability of memory cells and by transitioning to low
 * power modes.
 * The PM driver supports low power modes idle, sleep, sense and react, and hibernation.
 *
 * @note Not all low power modes are available on all MCUs.
 *
 *
 * @{
 **********************************************************************************************************************/
#ifndef R_PM_API_H
#define R_PM_API_H

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/

/* Register definitions, common services and error codes. */
#include "bsp_api.h"

/* Common macro for FSP header files. There is also a corresponding FSP_FOOTER macro at the end of this file. */
FSP_HEADER

/**********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/

/**********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/

/** Low power modes */
typedef enum e_pm_mode
{
    PM_MODE_IDLE,                      ///< Idle mode
    PM_MODE_SLEEP,                     ///< Sleep mode
    PM_MODE_HIBERNATION,               ///< Hibernation mode
    PM_MODE_SENSE_REACT,               ///< Sense and React mode
} pm_mode_t;

typedef enum e_pm_domain_state
{
    PM_DOMAIN_STATE_ON,                // < Power Domain is always on
    PM_DOMAIN_STATE_OFF,               // < Power Domain is always off
    PM_DOMAIN_STATE_CPU_ACTIVE,        // < Power Domain is ON when SYSCPU is active and OFF when SYSCPU is sleeping
    PM_DOMAIN_STATE_TRIGGERED,         // < Power Domain is enabled when triggered by a wakeup entry.
    PM_DOMAIN_STATE_VOLATILE           // < Power Domain is not controlled by R_PM
} pm_domain_state_t;

typedef enum e_pm_ram_retain
{
    PM_RAM_RETAIN_SYS_CELL_0 = 0x0,    // < SYSRAM Cell 0 is always retained
    PM_RAM_RETAIN_SYS_CELL_1 = 0x1,    // < SYSRAM Cell 1 is retained
    PM_RAM_RETAIN_SYS_CELL_2 = 0x2,    // < SYSRAM Cell 2 is retained
    PM_RAM_RETAIN_SYS_CELL_3 = 0x4,    // < SYSRAM Cell 3 is retained
} pm_ram_retain_t;

/** Wakeup source of wake-up from sense and react or sleep mode. */
typedef enum e_pm_wake_source
{
    PM_WAKE_SOURCE_GPIO_PORT_0 = 0,
    PM_WAKE_SOURCE_GPIO_PORT_1 = 1,
    PM_WAKE_SOURCE_GPIO_PORT_2 = 2,
    PM_WAKE_SOURCE_PERIPHERAL  = 3,
} pm_wake_source_t;

/** Triggering GPIO pins for wake-up from SnR or sleep mode. */
typedef uint8_t pm_wake_gpio_t;

/** Triggering peripheral IRQs for wake-up from SnR or sleep. */
typedef enum e_pm_wake_peripheral
{
    PM_WAKE_PERIPHERAL_TIM          = 0x0,  ///< Timer IRQ
    PM_WAKE_PERIPHERAL_TIM2         = 0x1,  ///< Timer2 IRQ
    PM_WAKE_PERIPHERAL_TIM3         = 0x2,  ///< Timer3 IRQ
    PM_WAKE_PERIPHERAL_TIM4         = 0x3,  ///< Timer4 IRQ
    PM_WAKE_PERIPHERAL_TIM5         = 0x4,  ///< Timer5 IRQ
    PM_WAKE_PERIPHERAL_TIM6         = 0x5,  ///< Timer6 IRQ
    PM_WAKE_PERIPHERAL_TIM7         = 0x6,  ///< Timer7 IRQ
    PM_WAKE_PERIPHERAL_TIM8         = 0x7,  ///< Timer8 IRQ
    PM_WAKE_PERIPHERAL_TIM9         = 0x8,  ///< Timer9 IRQ
    PM_WAKE_PERIPHERAL_TIM10        = 0x9,  ///< Timer10 IRQ
    PM_WAKE_PERIPHERAL_RTC_ALARM    = 0xA,  ///< RTC Alarm Event
    PM_WAKE_PERIPHERAL_RTC_RO       = 0xB,  ///< RTC Rollover
    PM_WAKE_PERIPHERAL_CMAC_SLPTIM  = 0xC,  ///< CMAC Sleep Timer
    PM_WAKE_PERIPHERAL_SYS2CMAC     = 0xD,  ///< SYSCPU to CMAC IRQ
    PM_WAKE_PERIPHERAL_XTALRDY      = 0xE,  ///< XTAL32M Clock Ready IRQ
    PM_WAKE_PERIPHERAL_KEY_WKUP     = 0xF,  ///< Debounced Button Press IRQ
    PM_WAKE_PERIPHERAL_DBG          = 0x10, ///< Debugger Present IRQ
    PM_WAKE_PERIPHERAL_CMAC2SYS     = 0x11, ///< CMAC to SYSCPU IRQ
    PM_WAKE_PERIPHERAL_NVMC         = 0x12, ///< NVM Controller IRQ
    PM_WAKE_PERIPHERAL_PDC_PEND_SW  = 0x13, ///< Software Trigger Only
    PM_WAKE_PERIPHERAL_QDEC         = 0x14, ///< Quadrature decoder IRQ
    PM_WAKE_PERIPHERAL_QDEC2        = 0x15, ///< Quadrature decoder 2 IRQ
    PM_WAKE_PERIPHERAL_KBSCN        = 0x16, ///< Keyboard Scanner IRQ
    PM_WAKE_PERIPHERAL_DTC_COMPLETE = 0x17, ///< Triggers per DTC transaction end, not DTC descriptor end
    PM_WAKE_PERIPHERAL_ELC_PDC      = 0x18, ///< ELC output
    PM_WAKE_PERIPHERAL_GPIO_P0      = 0x19, ///< GPIO Port 0 IRQ
    PM_WAKE_PERIPHERAL_GPIO_P1      = 0x1A, ///< GPIO Port 1 IRQ
    PM_WAKE_PERIPHERAL_GPIO_P2      = 0x1B, ///< GPIO Port 2 IRQ
    PM_WAKE_PERIPHERAL_I3C_IB       = 0x1C, ///< I3C Inbound IRQ received
    PM_WAKE_PERIPHERAL_ACOMP        = 0x1D, ///< Analog Comparator IRQ
    PM_WAKE_PERIPHERAL_TEMPSEN_THR  = 0x1E, ///< Temperature Sensor Threshold Matched IRQ
    PM_WAKE_PERIPHERAL_VUSB         = 0x1F, ///< VUSB Presence
} pm_wake_peripheral_t;

/** Flags for enabling power domains or XTAL during wake-up. */
typedef enum e_pm_wake_enable_options
{
    PM_WAKE_ENABLE_NONE = 0x0,
    PM_WAKE_ENABLE_XTAL = 0x1,
    PM_WAKE_ENABLE_TIM  = 0x2,
    PM_WAKE_ENABLE_PER  = 0x4,
    PM_WAKE_ENABLE_COM  = 0x8,
} pm_wake_enable_options_t;

/** Master to be woken up. */
typedef enum e_pm_wake_master
{
    PM_WAKE_MASTER_NONE    = 0,        ///< Wakeup entry is disabled.
    PM_WAKE_MASTER_SYSCPU  = 1,        ///< SYSCPU will be woken up.
    PM_WAKE_MASTER_CMACCPU = 2,        ///< CMACCPU will be woken up.
} pm_wake_master_t;

/** Polarity of wake-up from hibernation pin sources. */
typedef enum e_pm_hibern_wake_pin_edge
{
    PM_HIBERN_WAKE_PIN_0_FALLING = 1,  ///< Pin 0 triggers wakeup on falling edge
    PM_HIBERN_WAKE_PIN_1_FALLING = 2,  ///< Pin 0 triggers wakeup on falling edge
} pm_hibern_wake_pin_edge_t;

/** Trigger source of wake-up from SnR or sleep mode. */
typedef enum e_pm_hibern_wake_source
{
    PM_HIBERN_WAKE_SOURCE_VUSB     = 0x01, ///< VUSB Presence
    PM_HIBERN_WAKE_SOURCE_PIN1     = 0x02, ///< Hib_WkkUp1
    PM_HIBERN_WAKE_SOURCE_PIN2     = 0x04, ///< Hib_WkkUp2
    PM_HIBERN_WAKE_SOURCE_RTC_CAP  = 0x08, ///< RTC Capture IRQ
    PM_HIBERN_WAKE_SOURCE_RTC_RO   = 0x10, ///< RTC Rollover IRQ
    PM_HIBERN_WAKE_SOURCE_RTC_ALRM = 0x20, ///< RTC Alarm IRQ
} pm_hibern_wake_source_t;

/** Wake-up entries from SnR or sleep mode. */
typedef struct st_pm_wake_cfg
{
    pm_wake_source_t         source;     ///< Source of the wakeup trigger.
    uint8_t                  trigger;    ///< Either the pin or the peripheral that will wakeup the system.
    pm_wake_enable_options_t en_options; ///< Additional options for enabling power domains and/or the XTAL clock on wakeup.
    pm_wake_master_t         master;     ///< The master to be woken up.
} pm_wake_cfg_t;

/** Wake-up sources from hibernation mode. */
typedef struct st_pm_hibern_wake_cfg
{
    pm_hibern_wake_source_t sources;   ///< Sources that can trigger exit from hibernation
    uint8_t                 edges;     ///< Signal edges for the sources that can trigger exit from hibernation
} pm_hibern_wake_cfg_t;

typedef struct st_pm_domain_cfg
{
    bsp_power_domain_t domain;
    pm_domain_state_t  state;
} pm_domain_cfg_t;

/** User configuration structure, used in open function */
typedef struct st_pm_cfg
{
    /** Power Mode to be entered */
    pm_mode_t power_mode;

    pm_domain_cfg_t const * p_domain_cfg;
    uint8_t                 domain_cfg_len;

    pm_ram_retain_t ram_cfg;

    /** Array of wake up entries for sense and react or sleep mode */
    pm_wake_cfg_t const * p_wake_cfg;
    uint8_t               wake_cfg_len;

    /** Pointer to wakeup configuration for hibernation mode. */
    pm_hibern_wake_cfg_t const * p_hibern_wake_cfg;

    /** Placeholder for extension. */
    void const * p_extend;
} pm_cfg_t;

/** PM control block.  Allocate an instance specific control block to pass into the LPM API calls.
 */
typedef void pm_ctrl_t;

/** PM driver structure. General PM functions implemented at the HAL layer will follow this API. */
typedef struct st_pm_api
{
    /** Initialization function
    **/

    fsp_err_t (* open)(pm_ctrl_t * const p_ctrl, pm_cfg_t const * const p_cfg);

    /** Initialization function
    **/
    fsp_err_t (* close)(pm_ctrl_t * const p_ctrl);

    /** Configure a low power mode.
     *
     * @param[in]   p_cfg   Pointer to configuration structure. All elements of this structure must be set by user.
     **/
    fsp_err_t (* reconfigure)(pm_ctrl_t * const p_ctrl, pm_cfg_t const * const p_cfg);

    /** Enter low power mode using WFI macro.
    **/
    fsp_err_t (* modeEnter)(pm_ctrl_t * const p_ctrl);
} pm_api_t;

/** This structure encompasses everything that is needed to use an instance of this interface. */
typedef struct st_pm_instance
{
    pm_ctrl_t            * p_ctrl;     ///< Pointer to the control structure for this instance
    pm_cfg_t const * const p_cfg;      ///< Pointer to the configuration structure for this instance
    pm_api_t const * const p_api;      ///< Pointer to the API structure for this instance
} pm_instance_t;

/** Common macro for FSP header files. There is also a corresponding FSP_HEADER macro at the top of this file. */
FSP_FOOTER

#endif

/*******************************************************************************************************************//**
 * @} (end defgroup PM_API)
 **********************************************************************************************************************/
