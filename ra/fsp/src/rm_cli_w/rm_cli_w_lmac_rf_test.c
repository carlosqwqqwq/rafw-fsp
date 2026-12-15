/**
 ****************************************************************************************
 *
 * @file rm_cli_w_lmac_rf_test.c
 *
 * @brief LMAC RF-test primitives shared by the CLI (rm_cli_w) and AT (rm_atcmd_w) front-ends
 *
 * Copyright (c) 2023-2026 Renesas Electronics. All rights reserved.
 *
 * This software ("Software") is owned by Renesas Electronics.
 *
 * By using this Software you agree that Renesas Electronics retains all
 * intellectual property and proprietary rights in and to this Software and any
 * use, reproduction, disclosure or distribution of the Software without express
 * written permission or a license agreement from Renesas Electronics is
 * strictly prohibited. This Software is solely for use on or in conjunction
 * with Renesas Electronics products.
 *
 * EXCEPT AS OTHERWISE PROVIDED IN A LICENSE AGREEMENT BETWEEN THE PARTIES, THE
 * SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NON-INFRINGEMENT. EXCEPT AS OTHERWISE
 * PROVIDED IN A LICENSE AGREEMENT BETWEEN THE PARTIES, IN NO EVENT SHALL
 * RENESAS ELECTRONICS BE LIABLE FOR ANY DIRECT, SPECIAL, INDIRECT, INCIDENTAL,
 * OR CONSEQUENTIAL DAMAGES, OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF
 * USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER
 * TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE
 * OF THE SOFTWARE.
 *
 ****************************************************************************************
 */

/*
 * This file only depends on the Wi-Fi driver and the BSP, not on the CLI
 * stack, so it is built whenever CFG_WIFI is set. It is shipped with both
 * rm_cli_w and rm_atcmd_w, which keeps a single copy of the RF TX state
 * (txp_on_off, tx_task_h, param, PPM recompensation task) when both
 * front-ends are part of the same project.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <stdio.h>
#include "bsp_api.h"
#include "FreeRTOS.h"
#include "task.h"
#include "rm_cli_w_lmac_rf_test.h"

 #define REG_PL_RD(addr)           (*(volatile uint32_t *) ((addr)))
 #define REG_PL_WR(addr, value)    (*(volatile uint32_t *) ((addr))) = (value)

 #define LMAC_TEMP_MAIN_CTRL_MAN          (0x60D0000CU)
 #define LMAC_TEMP_INTERFACE_READ         (0x60D00018U)
 #define LMAC_TEMP_INTERFACE_MAN_MODE     (0x60D00030U)
 #define LMAC_TEMP_SENSOR_CAL             (0x60D0006CU)
 #define LMAC_TEMP_MANUAL_MODE            (1U << 7)
 #define LMAC_TEMP_MAN_CS_ON              (1U << 8)
 #define LMAC_TEMP_PA_TX_RX_MASK          ((1U << 4) | (1U << 5) | (1U << 6))

fsp_err_t lmac_chip_temp_read (bool diagnostic, uint32_t * const p_code)
{
    FSP_ASSERT(NULL != p_code);
    *p_code = 0U;

    /* Exclude task-context RF transitions and idle sleep, but not interrupts or autonomous RF.
     * Releasing manual mode is experimental and requires explicit diagnostic invocation. */
    vTaskSuspendAll();
    uint32_t interface_mode = REG_PL_RD(LMAC_TEMP_INTERFACE_MAN_MODE);
    uint32_t main_ctrl_man  = REG_PL_RD(LMAC_TEMP_MAIN_CTRL_MAN);
    uint32_t reg;

    if (diagnostic && ((interface_mode & LMAC_TEMP_MANUAL_MODE) != 0U) &&
        ((main_ctrl_man & LMAC_TEMP_MAN_CS_ON) == 0U))
    {
        uint32_t interface_read = REG_PL_RD(LMAC_TEMP_INTERFACE_READ);
        if ((main_ctrl_man != 0U) || ((interface_read & LMAC_TEMP_PA_TX_RX_MASK) != 0U))
        {
            (void) xTaskResumeAll();
            FSP_RETURN(FSP_ERR_IN_USE);
        }

        REG_PL_WR(LMAC_TEMP_INTERFACE_MAN_MODE, interface_mode & ~LMAC_TEMP_MANUAL_MODE);
        R_BSP_SoftwareDelay(1000, BSP_DELAY_UNITS_MICROSECONDS);
        reg = REG_PL_RD(LMAC_TEMP_SENSOR_CAL);
        uint32_t interface_read_during = REG_PL_RD(LMAC_TEMP_INTERFACE_READ);
        uint32_t mode_during = REG_PL_RD(LMAC_TEMP_INTERFACE_MAN_MODE);
        REG_PL_WR(LMAC_TEMP_INTERFACE_MAN_MODE, mode_during | LMAC_TEMP_MANUAL_MODE);

        uint32_t restored_mode = REG_PL_RD(LMAC_TEMP_INTERFACE_MAN_MODE);
        uint32_t main_ctrl_man_after = REG_PL_RD(LMAC_TEMP_MAIN_CTRL_MAN);
        uint32_t interface_read_after = REG_PL_RD(LMAC_TEMP_INTERFACE_READ);
        bool restored = ((mode_during & LMAC_TEMP_MANUAL_MODE) == 0U) &&
                        (restored_mode == (mode_during | LMAC_TEMP_MANUAL_MODE)) &&
                        (main_ctrl_man_after == main_ctrl_man) &&
                        (((interface_read_during | interface_read_after) & LMAC_TEMP_PA_TX_RX_MASK) == 0U);

        /* Check before resume: a queued Wi-Fi transition can legitimately run immediately afterwards. */
        (void) xTaskResumeAll();
        FSP_ERROR_RETURN(restored, FSP_ERR_INVALID_MODE);
    }
    else
    {
        /* Preserve direct reads during CW/manual RF operation; never release active RF controls. */
        reg = REG_PL_RD(LMAC_TEMP_SENSOR_CAL);
        (void) xTaskResumeAll();
    }

    *p_code = reg & 0x7FU;
    FSP_ERROR_RETURN(*p_code != 0U, FSP_ERR_INVALID_DATA);

    return FSP_SUCCESS;
}

#if CFG_WIFI
 #include <osal.h>
 #include "sdk_defs.h"
 #include "clib.h"
 #include "rwnx_mac_common.h"
 #include "bsp_ppm_compensation.h"

/* Priority of the RF TX and PPM recompensation worker tasks. Matches
 * CLI_TASK_PRIORITY in rm_cli_w.h. */
 #ifndef LMAC_RF_TEST_TASK_PRIORITY
  #define LMAC_RF_TEST_TASK_PRIORITY    (OS_TASK_PRIORITY_USER)
 #endif

extern BaseType_t rwnx_driver_task_initiailize(void);
extern BaseType_t rwnx_mac_task_initiailize(void);
extern int        rwnx_send_reset(void);
extern int        rwnx_send_start(void);
extern void       rxl_reset(void);

extern void hal_machw_reset(void);
extern void lmac_cmd_rf_cw_pll_restore();
extern void lmac_cmd_rftx_stop(void);
extern void txl_reset(void);
extern int  lmac_cmd_rftxpkt(struct RFTX * rftx_param);

/* Worker task that periodically re-applies the temperature-driven trim.
 * A dedicated task (rather than the FreeRTOS timer-service task) is used
 * because the timer task on this build runs with configMINIMAL_STACK_SIZE,
 * which is too small to host a printf() + register access without
 * overflowing.
 */
static TaskHandle_t s_ppm_recomp_task = NULL;

/*
 * Apply temperature-driven XTAL40M_CCTRL trim before an ATE TX command starts.
 *
 * Only invoked from the four LMAC TX entry points (rftx, rftxpkt, cont_tx,
 * rfcw start). The compensation table lives in BSP and is
 * configured via an e2studio BSP property. Lookup uses linear interpolation on the 7-bit
 * temperature code, with out-of-range codes clamped to the table endpoints. The new
 * CCTRL value is clamped to the unsigned 7-bit range [0, 127].
 *
 * Non-cumulative: the very first invocation after boot snapshots the current
 * CCTRL as the baseline. Every invocation thereafter computes
 *     CCTRL_new = baseline + delta(temp_code)
 * so repeated TX commands at the same temperature produce the same CCTRL
 * value rather than drifting by one delta per call.
 *
 * Volatile only: the value is not persisted across reset.
 */
static void lmac_apply_ppm_compensation_for_tx (void)
{
    bsp_ppm_compensation_result_t result = {0};
    if (!bsp_ppm_compensation_apply_for_tx(&result))
    {
        return;
    }

    int32_t      abs_mdeg = (result.temp_mdeg < 0) ? -result.temp_mdeg : result.temp_mdeg;
    const char * p_sign   = (result.temp_mdeg < 0) ? "-" : "";

    printf("PPM comp: temp_code=0x%02x (%u, %s%ld.%02ld degC) CCTRL %02lx -> %02lx (delta %+d)\n",
           result.temp_code,
           result.temp_code,
           p_sign,
           (long) (abs_mdeg / 1000),
           (long) ((abs_mdeg % 1000) / 10),
           (unsigned long) result.cctrl_old,
           (unsigned long) result.cctrl_new,
           (int) result.delta);
}

/* Worker-task body. Sleeps BSP_CFG_PPM_RECOMP_PERIOD_MS between
 * recompensations and runs until vTaskDelete() is called from
 * lmac_ppm_recomp_timer_stop(). */
static void lmac_ppm_recomp_task (void * pvParameters)
{
    (void) pvParameters;
    for ( ; ; )
    {
        vTaskDelay(pdMS_TO_TICKS(BSP_CFG_PPM_RECOMP_PERIOD_MS));
        lmac_apply_ppm_compensation_for_tx();
    }
}

/* Start the periodic recompensation worker task. Idempotent: if the task
 * already exists it is left running. Called from each TX-start hook except
 * rftxpkt, which is one-shot and short. */
static void lmac_ppm_recomp_timer_start (void)
{
    if (BSP_CFG_PPM_COMP_ENABLE == 0)
    {
        return;
    }

    if (s_ppm_recomp_task != NULL)
    {
        return;
    }

    bsp_ppm_compensation_recomp_start();

    (void) xTaskCreate(lmac_ppm_recomp_task,
                       "ppm_recomp",
 #if (dg_configSYSTEMVIEW == 0)
                       (((400 * sizeof(StackType_t)) - 1) / sizeof(StackType_t) + 1),
 #else
                       (((400 * sizeof(StackType_t) + dg_configSYSTEMVIEW_STACK_OVERHEAD) - 1) / sizeof(StackType_t) + 1),
 #endif
                       NULL,
                       LMAC_RF_TEST_TASK_PRIORITY,
                       &s_ppm_recomp_task);
}

/* Stop the periodic recompensation worker task. Idempotent. Called from
 * each TX-stop path. */
static void lmac_ppm_recomp_timer_stop (void)
{
    bsp_ppm_compensation_recomp_stop();

    if (s_ppm_recomp_task != NULL)
    {
        TaskHandle_t h = s_ppm_recomp_task;
        s_ppm_recomp_task = NULL;
        vTaskDelete(h);
    }
}

bool lmac_init (int argc, const char ** argv)
{
    RA6W1_UNUSED_ARG(argc);
    RA6W1_UNUSED_ARG(argv);

    rwnx_mac_task_initiailize();
    rwnx_driver_task_initiailize();

    return true;
}

bool lmac_start (int argc, const char ** argv)
{
    uint32_t temp;

    RA6W1_UNUSED_ARG(argc);
    RA6W1_UNUSED_ARG(argv);

    rwnx_send_reset();
    rwnx_send_start();

    /* MAC HW Active Clock Gating OFF  */

    // Active Clock Gating on 0x60b0004c [7] activeClkGating = 0
    temp = REG_PL_RD(0x60b0004c);
    REG_PL_WR(0x60b0004c, (temp & (~(1 << 7))));

    // temp_cal_off();

    // lmac_cmd_state_set(LMAC_HW_ACTIVE);

    return true;
}

// -----------------------------------------------------------------------
// RFTX Functions
// -----------------------------------------------------------------------
static TaskHandle_t tx_task_h = NULL;

static int         txp_on_off = 0;
static struct RFTX param      =
{
    .freq          = 2412,
    .numFrames     = 100000,
    .frameLen      = 100,
    .txRate        = 0,
    .txPower       = 0,
    .destAddr      = {{0x2010, 0x4030, 0x6050}},
    .bssid         = {{0x8070, 0xa090, 0xc0b0}},
    .htEnable      = 0,
    .greenField    = 0,
    .preambleType  = 0,
    .qosEnable     = 0,
    .ackPolicy     = 0,
    .scrambler     = 0,
    .aifsnval      = 1,
    .ant           = 0,
    .BW            = 20,
    .tx_timeout    = 0,
    .cca_threshold = 0,
    .cca_timeout   = 0,
    .data_length   = 0,
    .data          = {0,    }
};

static void rftx_thread (void * pvParameters)
{
    lmac_cmd_rftx(pvParameters);
    txp_on_off = 0;
    lmac_cmd_state_set(LMAC_HW_IDLE);
    vTaskDelete(tx_task_h);
}

void rftx_stop ()
{
    lmac_ppm_recomp_timer_stop();
    lmac_cmd_rftx_stop();
    txp_on_off = 0;

    lmac_cmd_state_set(LMAC_HW_IDLE);
}

/* str2rate
 * b1 b2 b5.5 b11
 * g6 g9 g12 g18 g24 g36 g48 g54
 * n6.5 n13 n19.5 n26 n39 n52 n58.5 n65
 * ac ax-su ax-er
 */
static uint32_t str2rate (const char * str, uint8_t GI, uint8_t greenField, uint8_t preambleType, uint32_t * data_size)
{
    uint8_t invalid        = 0;
    uint8_t mcsIndexTxRCX  = 0;
    uint8_t preTypeTxRCX   = 0;        /* SHORT 0, LONG 1*/
    uint8_t formatModTxRCX = 0;        /* NON-HT 0,NON-HT-DUP-OFDM 1,HT-MF 2, HT-GF 3, VHT 4*/

    // uint8_t protection = 0; /* no protection */
    uint8_t  nss          = 0;
    uint8_t  index        = 0;
    uint32_t rate_control = 0;
    uint32_t size         = 0;

    if (str[0] == 'b')                 /* 11b */
    {
        formatModTxRCX = 0;            /* NON-HT */
        if (str[1] == '1')
        {
            mcsIndexTxRCX = 0, size = 50;
            if (str[2] == '1')
            {
                mcsIndexTxRCX = 3, size = 600;
            }
        }
        else if (str[1] == '2')
        {
            mcsIndexTxRCX = 1, size = 100;
        }
        else if ((str[1] == '5') && (str[3] == '5'))
        {
            mcsIndexTxRCX = 2, size = 300;
        }
        else
        {
            invalid = 1;
        }
    }
    else if (str[0] == 'g')            /* 11g */
    {
        formatModTxRCX = 0;            /* NON-HT */
        if (str[1] == '6')
        {
            mcsIndexTxRCX = 4, size = 500;
        }
        else if (str[1] == '9')
        {
            mcsIndexTxRCX = 5, size = 700;
        }
        else if (str[1] == '1')
        {
            if (str[2] == '2')
            {
                mcsIndexTxRCX = 6, size = 1000;
            }
            else if (str[2] == '8')
            {
                mcsIndexTxRCX = 7, size = 1400;
            }
            else
            {
                invalid = 1;
            }
        }
        else if ((str[1] == '2') && (str[2] == '4'))
        {
            mcsIndexTxRCX = 8, size = 1800;
        }
        else if ((str[1] == '3') && (str[2] == '6'))
        {
            mcsIndexTxRCX = 9, size = 3000;
        }
        else if ((str[1] == '4') && (str[2] == '8'))
        {
            mcsIndexTxRCX = 10, size = 4000;
        }
        else if ((str[1] == '5') && (str[2] == '4'))
        {
            mcsIndexTxRCX = 11, size = 4000;
        }
        else
        {
            invalid = 1;
        }
    }
    else if (str[0] == 'n')            /* 11n */
    {
        if (greenField)
        {
            formatModTxRCX = 3;        /* HT-GF  */
        }
        else
        {
            formatModTxRCX = 2;        /* HT-MF  */
        }

        mcsIndexTxRCX = atoi(&str[1]), size = 500;
    }
    else if ((str[0] == 'a') && (str[1] == 'c')) /* 11ac */
    {
        formatModTxRCX = 4;                      /* VHT  */

        // nss=atoi(&str[3]);
        nss          = 0;
        GI           = atoi(&str[3]);
        preambleType = 0;
        index        = 5;

        mcsIndexTxRCX = atoi(&str[index]), size = 500;

        mcsIndexTxRCX |= (nss & 0x3) << 4;
    }
    else if (strncmp(&str[0], "ax-su", 5) == 0) /* 11ax */
    {
        formatModTxRCX = 5;                     /* HE */

        nss          = 0;
        preambleType = 0;
        GI           = atoi(&str[6]);

        index         = 8;
        mcsIndexTxRCX = atoi(&str[index]), size = 500;

        mcsIndexTxRCX |= (nss & 0x3) << 4;
    }
    else if (strncmp(&str[0], "axsu", 4) == 0) /* 11ax short arguments */
    {
        formatModTxRCX = 5;                    /* HE */

        nss          = 0;
        preambleType = 0;
        GI           = 0;                      // fixed

        index         = 4;
        mcsIndexTxRCX = atoi(&str[index]), size = 500;

        mcsIndexTxRCX |= (nss & 0x3) << 4;
    }
    else if (strncmp(&str[0], "ax-er", 5) == 0) /* 11ax */
    {
        formatModTxRCX = 7;                     /* HE-er */

        nss          = 0;
        preambleType = 0;
        GI           = atoi(&str[6]);

        index         = 8;
        mcsIndexTxRCX = atoi(&str[index]), size = 500;

        mcsIndexTxRCX |= (nss & 0x3) << 4;
    }
    else if (strncmp(&str[0], "axer", 4) == 0) /* 11ax */
    {
        formatModTxRCX = 7;                    /* HE-er */

        nss          = 0;
        preambleType = 0;
        GI           = 0;

        index         = 4;
        mcsIndexTxRCX = atoi(&str[index]), size = 500;

        mcsIndexTxRCX |= (nss & 0x3) << 4;
    }
    else if ((str[0] == '0') && (str[1] == 'x')) /* rate value with hex */
    {
        rate_control = htoi((char *) &str[2]);

        return rate_control;
    }
    else
    {
        invalid = 1;
    }

    if (invalid)
    {
        rate_control = 0;
        size         = 50;
        printf("Wrong txRate. Force to DSSS 1MHz\n");
    }
    else
    {
        rate_control = ((formatModTxRCX & 0x7) << 11) | ((preTypeTxRCX & 0x1) << 10) |
                       (mcsIndexTxRCX & 0x7f);
        rate_control = rate_control | (GI << 9) | (preambleType << 10);
    }

    if (data_size != 0)
    {
        *data_size = size;
    }

    return rate_control;
}

static bool detect_high_rate (const char * str)
{
    int val;

    if (str[0] == 'g')                 /* 11g */
    {
        val = atoi(&str[1]);
        if (val > 36)
        {
            return true;
        }
    }
    else if (str[0] == 'n')            /* 11n */
    {
        val = atoi(&str[1]);
        if (val >= 5)
        {
            return true;
        }
    }
    else if ((strncmp(str, "ax-su", 5) == 0) || (strncmp(str, "ax-er", 5) == 0)) /* 11ax */
    {
        val = atoi(&str[8]);
        if (val >= 5)
        {
            return true;
        }
    }
    else if (strncmp(str, "axsu", 4) == 0) /* 11ax short arguments */
    {
        val = atoi(&str[4]);
        if (val >= 5)
        {
            return true;
        }
    }

    return false;
}

static uint16_t co_bswap16 (uint16_t val16)
{
    return ((val16 << 8) & 0xFF00) | ((val16 >> 8) & 0xFF);
}

static int str2macaddr (struct mac_addr * mac, const char * macaddr)
{
    uint32_t status = 0;
    uint32_t len;
    char     tmp_macstr[13];
    char   * pTemp;
    memset(tmp_macstr, 0, 13);
    len = strlen(macaddr);

    if ((len == 17) || (len == 12))
    {
        if (len == 12)
        {
            memcpy(tmp_macstr, macaddr, 12);
        }
        else
        {
            sprintf(tmp_macstr,
                    "%c%c%c%c%c%c%c%c%c%c%c%c",
                    macaddr[0],
                    macaddr[1],
                    macaddr[3],
                    macaddr[4],
                    macaddr[6],
                    macaddr[7],
                    macaddr[9],
                    macaddr[10],
                    macaddr[12],
                    macaddr[13],
                    macaddr[15],
                    macaddr[16]);
        }

        mac->array[2] = co_bswap16(strtol(&tmp_macstr[8], &pTemp, 16));
        tmp_macstr[8] = '\0';
        mac->array[1] = co_bswap16(strtol(&tmp_macstr[4], &pTemp, 16));
        tmp_macstr[4] = '\0';
        mac->array[0] = co_bswap16(strtol(&tmp_macstr[0], &pTemp, 16));
    }
    else
    {
        printf("Wrong MAC Address Type !!!\n");
        status = 1;
    }

    return status;
}

bool cmd_lmac_rftx (int argc, const char ** argv)
{
    switch (argc)
    {
        case 18:
        {
            param.ant = atoi(argv[17]); // @suppress("No break at end of case")
            [[fallthrough]];
        }

        case 17:
        {
            param.aifsnval = atoi(argv[16]); // @suppress("No break at end of case")
            [[fallthrough]];
        }

        case 16:
        {
            param.scrambler = atoi(argv[15]); // @suppress("No break at end of case")
            [[fallthrough]];
        }

        case 15:
        {
            /* MAC Control Information 1 */
            /*0: No-ACK, 1: Normal ACK, 2: BA, 3: Compressed BA */
            if (strcmp(argv[14], "NO") == 0)
            {
                param.ackPolicy = 0;
            }
            else if (strcmp(argv[14], "NORM") == 0)
            {
                param.ackPolicy = 1;
            }
            else if (strcmp(argv[14], "BA") == 0)
            {
                param.ackPolicy = 2;
            }
            else if (strcmp(argv[14], "CBA") == 0)
            {
                param.ackPolicy = 3;
            }
            else
            {
                printf("Wrong ackPolicy. [NO|NORM|BA|CBA]\n"); // @suppress("No break at end of case")
            }

            [[fallthrough]];
        }

        case 14:
        {
            if (strcmp(argv[13], "on") == 0) /* 1(on), 0(off): qosEnable */
            {
                param.qosEnable = 1;
            }
            else if (strcmp(argv[13], "off") == 0)
            {
                param.qosEnable = 0;
            }
            else
            {
                printf("Wrong qosEnable. [off|on]\n"); // @suppress("No break at end of case")
            }

            [[fallthrough]];
        }

        case 13:
        {
            if (strcmp("long", argv[12]) == 0) /* 1(long), 0(short) */
            {
                param.preambleType = 1;
            }
            else if (strcmp("short", argv[12]) == 0)
            {
                param.preambleType = 0;
            }
            else
            {
                printf("Wrong preambleType. [short|long]\n"); // @suppress("No break at end of case")
            }

            [[fallthrough]];
        }

        case 12:
        {
            if (strcmp(argv[11], "on") == 0) /* 1(on), 0(off): GreenField */
            {
                param.greenField = 1;
            }
            else if (strcmp(argv[11], "off") == 0)
            {
                param.greenField = 0;
            }
            else
            {
                printf("Wrong greenField. [off|on]\n"); // @suppress("No break at end of case")
            }

            [[fallthrough]];
        }

        case 11:
        {
            if (strcmp(argv[10], "short") == 0) /* 1(short),0(long): shortGI */
            {
                param.GI = 1;
            }
            else if (strcmp(argv[10], "long") == 0)
            {
                param.GI = 0;
            }
            else
            {
                printf("Wrong GI. [long|short]\n"); // @suppress("No break at end of case")
            }

            [[fallthrough]];
        }

        case 10:
        {
            param.htEnable = atoi(argv[9]); // @suppress("No break at end of case")
            [[fallthrough]];
        }

        case 9:
        {
            if (str2macaddr(&param.bssid, argv[8]))
            {
                return false;          // @suppress("No break at end of case")
            }

            [[fallthrough]];
        }

        case 8:
        {
            if (str2macaddr(&param.destAddr, argv[7]))
            {
                return false;          // @suppress("No break at end of case")
            }

            [[fallthrough]];
        }

        case 7:
        {
            if (*argv[6] == 'p')
            {
                const char * para = argv[6];
                param.txPower &= 0xfffcffff;
                param.txPower |= (atoi(&para[2]) & 0x3) << 16;
                if ((para[3] == '_') || (para[3] == ';'))
                {
                    param.txPower &= 0xffffff00;
                    param.txPower |= atoi(&para[4]) & 0xff;
                }
                else
                {
                    param.txPower &= 0xffffff00;
                    param.txPower |= 25 & 0xff;
                }
            }
            else
            {
                param.txPower &= 0xffffff00;
                param.txPower |= atoi(argv[6]) & 0xff;
            }                          // @suppress("No break at end of case")

            printf(" power LTF=%ld, level=%d total=%08lx \n",
                   param.txPower >> 16 & 0x3,
                   (int8_t) (param.txPower & 0xff),
                   param.txPower);
            [[fallthrough]];
        }

        case 6:
        {
            param.txRate = str2rate(argv[5], param.GI, param.greenField, param.preambleType, 0); // @suppress("No break at end of case")
            [[fallthrough]];
        }

        case 5:
        {
            param.frameLen = atoi(argv[4]); // @suppress("No break at end of case")
            [[fallthrough]];
        }

        case 4:
        {
            param.numFrames = atoi(argv[3]); // @suppress("No break at end of case")
            [[fallthrough]];
        }

        case 3:
        {
            param.BW = atoi(argv[2]);  // @suppress("No break at end of case")
            [[fallthrough]];
        }

        case 2:
        {
            param.freq = atoi(argv[1]); // @suppress("No break at end of case")
            break;
        }

        default:

            return false;
    }

    param.high_rate = (param.txRate == 0) ? false : detect_high_rate(argv[5]);

    if (param.greenField && param.GI)
    {
        printf(" Not Supported Mode !!!\n");

        return false;
    }

    if (txp_on_off == 0)
    {
        lmac_apply_ppm_compensation_for_tx();
        lmac_ppm_recomp_timer_start();
        printf("RFtx Start.\n");
        txp_on_off = 1;
        xTaskCreate(rftx_thread,
                    "RFTX Thread",
 #if (dg_configSYSTEMVIEW == 0)
                    (((400 * sizeof(StackType_t)) - 1) / sizeof(StackType_t) + 1),
 #else                                 /* (dg_configSYSTEMVIEW == 1) */
                    (((400 * sizeof(StackType_t) + dg_configSYSTEMVIEW_STACK_OVERHEAD) - 1) / sizeof(StackType_t) + 1),
 #endif /* (dg_configSYSTEMVIEW == 1) */
                    (void *) (&param),
                    LMAC_RF_TEST_TASK_PRIORITY,
                    &tx_task_h);
    }
    else if (txp_on_off == 1)
    {
        printf("TX ongoing now.\n");
    }

    return true;
}

static uint32_t parse_data (const char * string, uint8_t * data)
{
    const char * p      = string;
    int          length = strlen(string) / 2;

    if (length > TX_MAX_DATA_LENG)
    {
        return -1;
    }

    for (int i = 0; i < length; i++)
    {
        char byte_str[3];
        strncpy(byte_str, p, 2);
        data[i] = htoi(byte_str);
        p      += 2;
    }

    return length;
}

int cmd_lmac_rftxpkt (int argc, const char ** argv)
{
    int ret;
    switch (argc)
    {
        case 9:                        /* Data ASCII encoded */
        {
            param.data_length = parse_data(argv[8], param.data);
            if ((int) param.data_length == -1)
            {
                printf("Data length over %d\n", TX_MAX_DATA_LENG);

                return -1;
            }

            /* Minimum 23 bytes — HW constraint. */
            if (param.data_length < 23)
            {
                printf("Data too short (%lu bytes), minimum 23\n", (unsigned long) param.data_length);

                return -1;
            }

            [[fallthrough]];
        }

        case 8:                        /* TX timeOut */
        {
            param.tx_timeout = atoi(argv[7]);
            [[fallthrough]];
        }

        case 7:                        /* CCA Timeout */
        {
            param.cca_timeout = (uint32_t) atoi(argv[6]);
            [[fallthrough]];
        }

        case 6:                        /* CCA Threshold */
        {
            param.cca_threshold = atoi(argv[5]);
            [[fallthrough]];
        }

        case 5:                        /* TX power */
        {
            if (*argv[4] == 'p')
            {
                const char * para = argv[4];
                param.txPower &= 0xfffcffff;
                param.txPower |= (atoi(&para[2]) & 0x3) << 16;
                if ((para[3] == '_') || (para[3] == ';'))
                {
                    param.txPower &= 0xffffff00;
                    param.txPower |= atoi(&para[4]) & 0xff;
                }
                else
                {
                    param.txPower &= 0xffffff00;
                    param.txPower |= 25 & 0xff;
                }
            }
            else
            {
                param.txPower &= 0xffffff00;
                param.txPower |= atoi(argv[4]) & 0xff;
            }                          // @suppress("No break at end of case")

            [[fallthrough]];
        }

        case 4:                                                                                  /* TX Rate */
        {
            param.txRate = str2rate(argv[3], param.GI, param.greenField, param.preambleType, 0); // @suppress("No break at end of case")
            [[fallthrough]];
        }

        case 3:                                                                                  /* BW, Not impacted any valude only 20MHz fixed */
        {
            param.BW = atoi(argv[2]);                                                            // @suppress("No break at end of case")
            [[fallthrough]];
        }

        case 2:                                                                                  /* Channel Frequency */
        {
            param.freq = atoi(argv[1]);                                                          // @suppress("No break at end of case")
            break;
        }

        default:

            return -1;
    }

    if (param.greenField && param.GI)
    {
        printf(" Not Supported Mode !!!\n");

        return -1;
    }

    lmac_apply_ppm_compensation_for_tx();

    ret = lmac_cmd_rftxpkt(&param);

    lmac_cmd_state_set(LMAC_HW_IDLE);

    return ret;
}

bool lmac_rfcw (int argc, const char ** argv)
{
    uint32_t freq = 2412;

    if (strcmp(argv[1], "start") == 0)
    {
        lmac_apply_ppm_compensation_for_tx();
        lmac_ppm_recomp_timer_start();
        if (argc > 2)
        {
            freq = atoi(argv[2]);
            if (freq < 5000)
            {
                // rf tx 2.4G
                REG_PL_WR(0x60D00030, 0x80);
                REG_PL_WR(0x60d0000c, 0x160);
                REG_PL_WR(0x60d2000c, 0x160);
                REG_PL_WR(0x60d20018, 0x80);
                REG_PL_WR(0x60C0F014, 0x68686868);
            }
            else
            {
                // rf tx 5G
                REG_PL_WR(0x60D00030, 0x1cc);
                REG_PL_WR(0x60D0000C, 0x170);
                REG_PL_WR(0x60D2000C, 0x170);
                REG_PL_WR(0x60D20018, 0x180);
                REG_PL_WR(0x60C0F014, 0x68686868);
            }

            lmac_cmd_channel_frequncy_set(freq);
            REG_PL_WR(0x60C03820, 0x1f);
            REG_PL_WR(0x60d30428, 0x1);
            REG_PL_WR(0x60C0F070, 0x100003c);
            REG_PL_WR(0x60C0F074, 0x003003c);
            REG_PL_WR(0x60D30440, 0xf1);
            REG_PL_WR(0x60C0F014, 0x55555555);
            REG_PL_WR(0x60D00030, 0x01ff);
            REG_PL_WR(0x60d30120, 0x80);
            REG_PL_WR(0x60d3042c, 0x3ff1);
        }

        printf("RFCW TX Start\n");
    }
    else if (strcmp(argv[1], "stop") == 0)
    {
        lmac_ppm_recomp_timer_stop();

        /* restore register */
        REG_PL_WR(0x60C0F014, 0x13131313);

        /* CW ON */
        REG_PL_WR(0x60c0f070, 0x3c);
        REG_PL_WR(0x60d00030, 0x2);
        REG_PL_WR(0x60d0000c, 0x0);
        REG_PL_WR(0x60d2000c, 0x0);
        REG_PL_WR(0x60d20018, 0x0);

        printf("RFCW TX Stop\n");
    }

    return true;
}

bool lmac_cont_tx_start (int argc, char * argv[])
{
    u32 frameLen = 100;

    /*<Frequency>, <txPower>, <txRate> */
    switch (argc)
    {
        case 4:
        {
            param.txRate = str2rate(argv[3], 0, 0, 0, (uint32_t *) &frameLen);

            // no break
            [[fallthrough]];
        }

        case 3:
        {
            param.txPower = (u32) atoi(argv[2]);

            // param.txPower2 = (u32)atoi(argv[2]);
            // no break
            [[fallthrough]];
        }

        case 2:
        {
            param.freq = (u32) atoi(argv[1]);

            // no break
        }

        default:
        {
            break;
        }
    }

    param.frameLen  = frameLen;
    param.numFrames = 0;

    if (txp_on_off == 0)
    {
        lmac_apply_ppm_compensation_for_tx();
        lmac_ppm_recomp_timer_start();
        printf("Continuous TX on.  ch = %d, txpower = %d\n\n", (int) param.freq, (int) param.txPower);
        vTaskDelay(1);
        txp_on_off = 1;
        xTaskCreate(rftx_thread,
                    "Continuous TX Thread",
 #if (dg_configSYSTEMVIEW == 0)
                    (((400 * sizeof(StackType_t)) - 1) / sizeof(StackType_t) + 1),
 #else                                 /* (dg_configSYSTEMVIEW == 1) */
                    (((400 * sizeof(StackType_t) + dg_configSYSTEMVIEW_STACK_OVERHEAD) - 1) / sizeof(StackType_t) + 1),
 #endif /* (dg_configSYSTEMVIEW == 1) */
                    (void *) (&param),
                    LMAC_RF_TEST_TASK_PRIORITY,
                    &tx_task_h);

        return true;
    }
    else if (txp_on_off == 1)
    {
        printf("Continuous TX ongoing now.\n");

        return false;
    }

    return false;
}

bool lmac_cont_tx_stop (int argc, char * argv[])
{
    RA6W1_UNUSED_ARG(argc);
    RA6W1_UNUSED_ARG(argv);

    lmac_ppm_recomp_timer_stop();

    hal_machw_reset();
    rxl_reset();
    txl_reset();

    txp_on_off = 0;

    lmac_cmd_rftx_stop();
    printf(" TX Continuous Mode STOP !!! \n");

    lmac_cmd_state_set(LMAC_HW_IDLE);

    return true;
}

#endif                                 /* CFG_WIFI */
