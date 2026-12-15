/*
 * Copyright (c) 2021, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "cmsis.h"
#include "bsp_api.h"
#include "target_cfg.h"
#include "tfm_hal_platform.h"
#include "tfm_plat_defs.h"

#if TEST_TFM_S_BOOT
 #include "SEGGER_RTT.h"
#endif

#if CFG_UART_DEBUG_ENABLE
 #include "uart_stdout.h"
#endif

extern const struct memory_region_limits memory_regions;

enum tfm_hal_status_t tfm_hal_platform_init(void)
{
    enum tfm_plat_err_t plat_err = TFM_PLAT_ERR_SYSTEM_ERR;

#if TEST_TFM_S_BOOT
    SEGGER_RTT_WriteString(0, "TFM boot: platform init\n");
#endif
    __enable_irq();
#if CFG_UART_DEBUG_ENABLE
    stdio_init();
#endif

    plat_err = nvic_interrupt_target_state_cfg();
    if (plat_err != TFM_PLAT_ERR_SUCCESS) {
        return TFM_HAL_ERROR_GENERIC;
    }

    return TFM_HAL_SUCCESS;
}

uint32_t tfm_hal_get_ns_VTOR(void)
{
    return memory_regions.non_secure_code_start | BSP_FEATURE_TZ_NS_OFFSET;
}

uint32_t tfm_hal_get_ns_MSP(void)
{
    uint32_t const vector_address = tfm_hal_get_ns_VTOR();
#if TEST_TFM_S_BOOT
    SEGGER_RTT_printf(0, "TFM boot: reading NS MSP at 0x%08X\n", vector_address);
#endif
    uint32_t const stack_pointer = *((uint32_t *)vector_address);
#if TEST_TFM_S_BOOT
    SEGGER_RTT_printf(0, "TFM boot: NS MSP = 0x%08X\n", stack_pointer);
#endif
    return stack_pointer;
}

uint32_t tfm_hal_get_ns_entry_point(void)
{
    uint32_t const vector_address = tfm_hal_get_ns_VTOR() + sizeof(uint32_t);
#if TEST_TFM_S_BOOT
    SEGGER_RTT_printf(0, "TFM boot: reading NS entry at 0x%08X\n", vector_address);
#endif
    uint32_t const entry_point = *((uint32_t *)vector_address);
#if TEST_TFM_S_BOOT
    SEGGER_RTT_printf(0, "TFM boot: NS entry = 0x%08X\n", entry_point);
#endif
    return entry_point;
}

void tfm_hal_system_reset(void)
{
    __disable_irq();

    NVIC->ICPR[0] = UINT32_MAX;         /* Clear all pending interrupts */
    NVIC->ICPR[1] = UINT32_MAX;         /* Clear all pending interrupts */
    NVIC->ICPR[2] = UINT32_MAX;         /* Clear all pending interrupts */
    NVIC->ICPR[3] = UINT32_MAX;         /* Clear all pending interrupts */
    NVIC->ICPR[4] = UINT32_MAX;         /* Clear all pending interrupts */
    NVIC->ICPR[5] = UINT32_MAX;         /* Clear all pending interrupts */
    NVIC->ICPR[6] = UINT32_MAX;         /* Clear all pending interrupts */
    NVIC->ICPR[7] = UINT32_MAX;         /* Clear all pending interrupts */

    NVIC_SystemReset();
}
