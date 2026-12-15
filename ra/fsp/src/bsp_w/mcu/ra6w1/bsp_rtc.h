/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#ifndef BSP_RTC_RA6W1_H
#define BSP_RTC_RA6W1_H

#include "bsp_api.h"
#ifdef UNIT_TESTING
 #include "fake_regs.h"
#endif

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/
#define BSP_PRV_RTC_CLOCK_TO_SEC(clk)    (((unsigned long long) clk) >> 15ULL)
#define __uptime()                       BSP_PRV_RTC_CLOCK_TO_SEC(R_BSP_SystemRtcCountGet()) // Get elapsed time after system power up(for 64bit)

/* Upper bound on software retries of the direct FRC counter read, in addition to the retries the hardware
 * already performs internally (reported via RTC_FRC_STATUS_REG). Bounds worst-case loop time on a persistent glitch. */
#define BSP_PRV_RTC_FRC_READ_MAX_RETRIES    (8U)

// TIN-TODO: This macro was located in bsp_common and guarded with the same features as the RTC function.
// Consider moving this under a header file of the power manager.

/* Alias name of BSP_WAKEUP_RESET_WITH_RETENTION */
#define BSP_WAKEUP_RETENTION    (BSP_WAKEUP_RESET_WITH_RETENTION)

/***********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Exported global variables
 **********************************************************************************************************************/

/***********************************************************************************************************************
 * Exported global functions (to be accessed by other files)
 **********************************************************************************************************************/

/*******************************************************************************************************************//**
 * Gets the clock count of RTC.
 *
 * @return     The value of the RTC free running counter.
 **********************************************************************************************************************/
static inline uint64_t R_BSP_SystemRtcCountGet (void)
{
    uint32_t lo, hi;

    /* Check RTC register mirror done */
    if (RTC->RTC_IRQ_STATUS_REG_b.RTC_IRQ_STATUS == 0x01)
    {
        /* Mirror registers are snapshotted atomically by hardware. */
        lo = RTC->RTC_MR_FRC0_REG;
        hi = RTC->RTC_MR_FRC1_REG;
    }
    else
    {
        /*
         * Direct registers are two separate 32-bit reads.  If the low word
         * wraps between the two reads the combined value will be ~2^32 counts
         * ahead of actual.  Re-read until the high word is stable and the
         * hardware reports a valid FRC sample (RTC_FRC_STATUS_REG bit 2) to
         * guarantee a coherent, glitch-free 64-bit sample.  Retries are
         * bounded so a persistent hardware fault cannot hang the caller.
         */
        uint32_t retries = 0U;

        do
        {
            hi = RTC->FRC_CNT_1_REG;
            lo = RTC->FRC_CNT_0_REG;
            retries++;
        } while (((RTC->FRC_CNT_1_REG != hi) || (0U != (RTC->RTC_FRC_STATUS_REG_b.RTC_FRC_STATUS & 0x4U))) &&
                 (retries < BSP_PRV_RTC_FRC_READ_MAX_RETRIES));
    }

    return ((uint64_t) hi << 32) | lo;
}

/*******************************************************************************************************************//**
 * Calculate difference between two RTC values. Both values are assumed to be 36 bits wide.
 *
 * @param [in] from    The first 36-bit value.
 * @param [in] to      The second 36-bit value.
 *
 * @return     The RTC difference between the two values.
 *
 * @note       The result is only correct when 'to' is at most one full 36-bit period ahead of 'from' (i.e. at most
 *             one counter wrap has occurred). Calling with a reversed pair, or a pair spanning more than one wrap,
 *             returns a large, unspecified forward-distance value rather than 0.
 **********************************************************************************************************************/
static inline uint64_t R_BSP_SystemRtcDiff (uint64_t from, uint64_t to)
{
    const uint64_t full_range = (1ULL << 36);
    const uint64_t mask       = full_range - 1ULL;
    const uint64_t from_36    = from & mask;
    const uint64_t to_36      = to & mask;

    if (to_36 >= from_36)
    {
        return to_36 - from_36;
    }

    return (to_36 + full_range) - from_36;
}

/*******************************************************************************************************************//**
 * Calculate the RTC clocks remaining until a programmed deadline, clamping an already-expired deadline to 0.
 *
 * Unlike R_BSP_SystemRtcDiff() (which returns a raw forward-distance and cannot tell a just-passed deadline from
 * one nearly a full period ahead), this helper interprets the 36-bit distance as signed around the half period: a
 * deadline still in the future - even one that crosses the 36-bit rollover - lies in the lower half ahead of 'now'
 * and returns the true remaining count, while a deadline that has already elapsed lies in the upper half and returns
 * 0. This bounds the usable interval to just under half an RTC period (~12 days).
 *
 * @param [in] now         The current 36-bit RTC count.
 * @param [in] deadline    The programmed 36-bit deadline RTC count.
 *
 * @return     RTC clocks remaining until the deadline, or 0 if the deadline has already passed.
 **********************************************************************************************************************/
static inline uint64_t R_BSP_SystemRtcRemain (uint64_t now, uint64_t deadline)
{
    const uint64_t half_period = 1ULL << 35;
    const uint64_t remaining   = R_BSP_SystemRtcDiff(now, deadline);

    return (remaining >= half_period) ? 0ULL : remaining;
}

/*******************************************************************************************************************//**
 * Busy wait function based on the RTC clock.
 *
 * @param [in] delay_clk    The number of RTC clock cycles that this function will block for.
 **********************************************************************************************************************/
static inline void R_BSP_SystemRtcWaitClk (int32_t delay_clk)
{
    uint64_t prev_clk = R_BSP_SystemRtcCountGet();
    do
    {
        uint64_t curr_clk = R_BSP_SystemRtcCountGet();

        if (prev_clk != curr_clk)
        {
            delay_clk--;
            prev_clk = curr_clk;
        }
    } while (delay_clk > 0);
}

#endif
