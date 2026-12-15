/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#include <stdio.h>
#include <string.h>
#include "rm_wifi.h"
#include "rm_wifi_helper.h"
#include "bsp_clocks.h"
#include "lwip/init.h"

#include "rm_wifi_event.h"
#include "portable.h"
#include "net_network_main.h"
#include "util_api.h"
#include "sys_feature.h"
#if CFG_WIFI
#include "romac4rtos.h"
#endif /* CFG_WIFI */
#ifdef RM_STDIO_W
#include "rm_stdio_w_cfg.h"
#endif
#include "RTT/SEGGER_RTT.h"

#include "lwip/dhcp.h"
#define FAST_SLEEPMODE_MOD          "sleepmode12"
#include "common_def.h"
#include "rm_vee_flash_w_rrq_nvram.h"

#if CFG_PMGR
#include "rm_pmgr_api.h"
#include "rm_pmgr_w_instance.h"
#else
#include "defs.h"
#endif /* CFG_PMGR */

#if CFG_RTC_W
#include "r_rtc_w.h"
#endif /* CFG_RTC_W */

#ifdef RM_MAP_PERSISTANT_W
#include "rm_map_persistant_w.h"
#if WIFI_CFG_802_11D_ENABLE
#include dg_configADNVPARAM_PROJ_FILE
#endif
#endif

#if defined ( __SUPPORT_FAST_CONN_SLEEP_2__ )
#define   FAST_CON_ARP_CHECK_MAX_CNT    5    // During N * 200ms = 1s checking
TaskHandle_t fast_sleepmode_init_handler = NULL;
#endif /* __SUPPORT_FAST_CONN_SLEEP_2__ */
extern void dpm_ext_wu_mon_start(void);

#define OTP_SKU_ID_DEF (TIN_SKU_BUILD_ID)
static uint32_t otp_sku_id = OTP_SKU_ID_DEF;
static int build_sku_id = OTP_SKU_ID_DEF;

#define WIFI_INIT_STACK_SIZE (configMINIMAL_STACK_SIZE * 8 * sizeof(StackType_t))

static bool wifi_domain_preinit_done = pdFALSE;

#if (FSP_USE_HEAP_5 == 0)
/* Allocate the memory for the heap. */
#if defined(SLEEP_NOT_REQUIRED) && defined(BSP_MCU_GROUP_RA6W1)
/* +1 entry for the retention heap region (ra6w1/ra6w2/rrq61001/rrq61051 only) */
PRIVILEGED_DATA static HeapRegion_t xHeapRegions[4];
#else
PRIVILEGED_DATA static HeapRegion_t xHeapRegions[3];
#endif

#if( configAPPLICATION_ALLOCATED_HEAP == 1 )
/* The application writer has already defined the array used for the RTOS
 *  heap - probably so it can be placed in a special segment or address. */
extern uint8_t ucHeap1[ (configTOTAL_HEAP_SIZE >> 2) * 3 ];
extern uint8_t ucHeap2[ (configTOTAL_HEAP_SIZE >> 2) * 1 ];
#else
static uint8_t ucHeap1[ (configTOTAL_HEAP_SIZE >> 2) * 3 ] __attribute__((section("os_heap")));
static uint8_t ucHeap2[ (configTOTAL_HEAP_SIZE >> 2) * 1 ] __attribute__((section("os_heap")));
#endif /* configAPPLICATION_ALLOCATED_HEAP */

HeapRegion_t *get_heap_regions()
{
    return &xHeapRegions[0];
}
#endif

/* From NVRAM ("N0_FST_CONNECT") */
unsigned char fast_connection_sleep_flag = pdFALSE;

extern void set_run_mode(int mode);
extern void print_version(void);
extern uint32_t get_rwnx_sleep_period_time(uint64_t rtctime);
extern uint32_t rwnx_sku_id_read_otp(void);
extern BaseType_t rwnx_mac_task_initiailize(void);
extern BaseType_t rwnx_driver_task_initiailize(void);
extern int        rwnx_hw_get_status(void);
extern TaskHandle_t RWNX_DRIVER_TASK;
extern TaskHandle_t RWNX_MAC_TASK;
extern void rwnx_mac_task_queue_del(void);
extern void rwnx_driver_queue_del(void);
extern void ra6w1_regdb_data_init(char * country);
extern void fc80211_update_channel_info(void);
#if WIFI_CFG_802_11D_ENABLE
extern void fc80211_dot11d_feat_enable(void);
#endif
extern BaseType_t start_ra6w1_wpa_supplicant(void);
extern BaseType_t start_wifi_monitor(void);
extern void ra6w1_mem_init(void);

/* HE TXOP duration RTS/CTS threshold override, owned by the MAC library (txl_he.c). */
extern volatile uint16_t txl_he_txop_rts_thres_fixed;

#ifndef RM_WIFI_CFG_RTS_PROT_THRES
 #define RM_WIFI_CFG_RTS_PROT_THRES    (0)
#endif
#if CFG_PMGR
extern fsp_err_t RM_PMGR_W_dpm_lld_task_init(void);
extern void RM_PMGR_W_dpm_lld_task_start(int dpm_wu_type);
#endif /* CFG_PMGR */

static void prvSetupHardware(void)
{
    /* Init hardware */

    /* need enable at flash boot */
    REG_SETF(CRG_TOP, CLK_AMBA_REG, PERI_CLK_ENABLE, 1);
}

#if CFG_PMGR
static void cfg_dpm_mode_by_boot_scenario(int wakeup_type)
{
    int wakeup_type_sleep2 = (BSP_WAKEUP_SOURCE_GPIO | BSP_WAKEUP_SOURCE_WAKEUP_COUNTER | 
                              BSP_WAKEUP_SOURCE_POR  | BSP_WAKEUP_SOURCE_WATCHDOG | BSP_WAKEUP_SOURCE_SENSOR);
    
    // sleep mode2 wakeup
    if ( ((wakeup_type & BSP_WAKEUP_RESET_WITH_RETENTION) == 0) && ((wakeup_type & wakeup_type_sleep2) != 0)) {
        if (RM_PMGR_W_dpm_mode_get_from_nvram()) {
            RM_PMGR_W_rtm_static_set(RTM_STATIC_KEY_DPM_WAKEUP_FLAG, 0, 0);
        }
    // reset
    } else if (wakeup_type == BSP_WAKEUP_RESET_WITH_RETENTION || wakeup_type == BSP_WAKEUP_RESET) {    // CMD Reboot
        if (RM_PMGR_W_dpm_mode_get_from_nvram()) {
            RM_PMGR_W_rtm_static_set(RTM_STATIC_KEY_DPM_WAKEUP_FLAG, 0, 0);
        }
    // sleep mode3 wakeup
    } else {
        /* DPM mode (run or stop) check!! */
        /* Wakeup source 0x0a by TIM & RTC, Wakeup source 0x09 by External Interrupt */
        if (RM_PMGR_W_dpm_mode_get() == 0) {
            RM_PMGR_W_dpm_disable();
            RM_PMGR_W_rtm_static_set(RTM_STATIC_KEY_DPM_WAKEUP_FLAG, 0, 0);
        } else {
            if (RM_WIFI_dpm_ptim_event_get_pre() == RTOS4DPM_ST_UNDEFINED) {
                /* Wakeup from sleep3 (not DPM_sleep) */
                RM_PMGR_W_rtm_static_set(RTM_STATIC_KEY_DPM_WAKEUP_FLAG, 0, 0);
            } else {
                /* Have to set DPM Wakeup state flag
                 *    when wakeup as mode 0xa or DPM wakeup with external interrupt.
                 */
                if (wakeup_type & BSP_WAKEUP_RESET_WITH_RETENTION) {
                    RM_PMGR_W_rtm_static_set(RTM_STATIC_KEY_DPM_WAKEUP_FLAG, 1, 0);
                }
            }
        }
    }
}
#endif /* CFG_PMGR */

static void boot_scenario(void)
{
    /* Wakeup source should be saved */
    bsp_wakeup_source_mask_t wakeup_src;

    /* wake up source read */
    wakeup_src = R_BSP_WakeupSourceGet();

    extern void dpm_mac_set_wakeup_source(bsp_wakeup_source_mask_t wakeup_source);
#if WATCHDOG_SERVICE_W_CFG_ENABLE
    if (WATCHDOG_SERVICE_W_NMI_MAGIC_NUMBER == g_watchdog_service_w_nmi_event_data[0]) {
        printf("\nWakeup source is (0x%x --> 0x0)\n", wakeup_src);
        if(wakeup_src & BSP_WAKEUP_SOURCE_GPIO)
        {
            printf("\n  --Wakeup Pin 0x%x\n", R_BSP_WakeupSourcePinGet());
        }
        wakeup_src = 0x0;
    }
    else {
#else
    {
#endif
        printf("\nWakeup source is 0x%x\n", wakeup_src);
        if(wakeup_src & BSP_WAKEUP_SOURCE_GPIO)
        {
            printf("  --Wakeup Pin 0x%x\n\n", R_BSP_WakeupSourcePinGet());
        }
    }

#if CFG_PMGR
    RM_PMGR_W_dpm_wakeup_src_save(wakeup_src);
#endif /* CFG_PMGR */
    dpm_mac_set_wakeup_source(wakeup_src);

#if CFG_PMGR
    RM_PMGR_W_rtm_dpm_area_init(wakeup_src);
#ifdef BUILD_OPT_RA6W1_MAC
    cfg_dpm_mode_by_boot_scenario(wakeup_src);
#endif //BUILD_OPT_RA6W1_MAC
#endif /* CFG_PMGR */
}

#if defined ( __SUPPORT_FAST_CONN_SLEEP_2__ )
static void fast_sleepmode_init(void *arg)
{
    RA6W1_UNUSED_ARG(arg);

    int iface = ra6w1_network_main_get_interface();
#if defined ( __SUPPORT_DHCPC_IP_TO_STATIC_IP__ )
    int t_static_ip = 0;
#endif // __SUPPORT_DHCPC_IP_TO_STATIC_IP__

    if (fast_connection_sleep_flag == pdFALSE || get_run_mode() != WIFI_DEVICE_MODE_EXT_STATION) {
        vTaskDelete(NULL);
        return;
    }

#if WIFI_CFG_WATCHDOG_SERVICE_ENABLE
    uint8_t sys_wdog_id = WATCHDOG_SERVICE_W_NOT_REGISTERED_ID;
    g_wifi_cfg.p_watchdog_service->p_api->registerTask(g_wifi_cfg.p_watchdog_service->p_ctrl, g_wifi_cfg.p_watchdog_service->p_cfg, &sys_wdog_id);
#endif

#if defined ( __SUPPORT_DHCPC_IP_TO_STATIC_IP__ )
    extern int ra6w1_get_temp_staticip_mode(int iface_flag);
    
    t_static_ip = ra6w1_get_temp_staticip_mode(WLAN0_IFACE);

    if (get_netmode(WLAN0_IFACE) == STATIC_IP) {
        UINT arp_req_wait_cnt = 0;

        arp_req_wait_cnt = 0;

        // Check communication status.
        while (pdTRUE) {
#if WIFI_CFG_WATCHDOG_SERVICE_ENABLE
            g_wifi_cfg.p_watchdog_service->p_api->notify(g_wifi_cfg.p_watchdog_service->p_ctrl, g_wifi_cfg.p_watchdog_service->p_cfg, sys_wdog_id);
#endif

#if CFG_PMGR
            if (RM_WIFI_dpm_supp_is_connected() == pdPASS) {
#else
            if(rm_wifi_is_wpa_state(WPA_COMPLETED, 0) == FSP_SUCCESS) {
#endif /* CFG_PMGR */
                if (do_autoarp_check() == 0) { // GW ARP Found
                    //printf("[%s] GW ARP Found\n", __func__);
                    if (arp_req_wait_cnt > 0)
                        printf("Gateway ARP Check Retry %d - OK\n", arp_req_wait_cnt);

                    arp_req_wait_cnt = 0;

#if WIFI_CFG_WATCHDOG_SERVICE_ENABLE
                    g_wifi_cfg.p_watchdog_service->p_api->suspend(g_wifi_cfg.p_watchdog_service->p_ctrl, sys_wdog_id);
                    vTaskDelay(portCONVERT_MS_2_TICKS(100)); // 100ms
                    g_wifi_cfg.p_watchdog_service->p_api->resumeAndNotify(g_wifi_cfg.p_watchdog_service->p_ctrl, g_wifi_cfg.p_watchdog_service->p_cfg, sys_wdog_id);
#endif
                    continue;
                } else if (arp_req_wait_cnt < FAST_CON_ARP_CHECK_MAX_CNT) {    /* ARP Checking for 1000ms */
                    //printf(">>> Gateway ARP Checking Wait %dms\n", arp_req_wait_cnt * 200);
                    arp_req_wait_cnt++;
#if WIFI_CFG_WATCHDOG_SERVICE_ENABLE
                    g_wifi_cfg.p_watchdog_service->p_api->suspend(g_wifi_cfg.p_watchdog_service->p_ctrl, sys_wdog_id);
                    vTaskDelay(portCONVERT_MS_2_TICKS(200)); // 200ms
                    g_wifi_cfg.p_watchdog_service->p_api->resumeAndNotify(g_wifi_cfg.p_watchdog_service->p_ctrl, g_wifi_cfg.p_watchdog_service->p_cfg, sys_wdog_id);
#endif
                    continue;
                } else {    /* Communication error(Gateway IP ARP No response): DHCP is started  */
#if LWIP_DHCP
                    struct netif *netif = (struct netif *)netif_get_by_index(iface+2);
#endif /* LWIP_DHCP */
                    arp_req_wait_cnt = 0;

                    printf(">>> Gateway is no ARP response, Start DHCP_Client\n");

                    if (t_static_ip) {
                        /* Set DHCP Client as netmode */
                        set_netmode(iface, DHCPCLIENT, pdTRUE);
#if LWIP_DHCP
                        dhcp_start(netif);
#endif /* LWIP_DHCP */

#if WIFI_CFG_WATCHDOG_SERVICE_ENABLE
                        g_wifi_cfg.p_watchdog_service->p_api->suspend(g_wifi_cfg.p_watchdog_service->p_ctrl, sys_wdog_id);
                        vTaskDelay(portCONVERT_MS_2_TICKS(1000));        //1000ms sleep
                        g_wifi_cfg.p_watchdog_service->p_api->resumeAndNotify(g_wifi_cfg.p_watchdog_service->p_ctrl, g_wifi_cfg.p_watchdog_service->p_cfg, sys_wdog_id);
#endif

                        break;
                    } else if (get_netmode(iface) == DHCPCLIENT) {
#if LWIP_DHCP
                        dhcp_renew(netif);
#endif /* LWIP_DHCP */

                        break;
                    }

                    continue;
                }

                break;
            } else {
#if WIFI_CFG_WATCHDOG_SERVICE_ENABLE
                g_wifi_cfg.p_watchdog_service->p_api->suspend(g_wifi_cfg.p_watchdog_service->p_ctrl, sys_wdog_id);
                vTaskDelay(portCONVERT_MS_2_TICKS(10)); // 10ms
                g_wifi_cfg.p_watchdog_service->p_api->resumeAndNotify(g_wifi_cfg.p_watchdog_service->p_ctrl, g_wifi_cfg.p_watchdog_service->p_cfg, sys_wdog_id);
#endif
            }
        }
    }
#endif // __SUPPORT_DHCPC_IP_TO_STATIC_IP__

#if WIFI_CFG_WATCHDOG_SERVICE_ENABLE
    g_wifi_cfg.p_watchdog_service->p_api->unregisterTask(g_wifi_cfg.p_watchdog_service->p_ctrl, sys_wdog_id);
#endif

    vTaskDelete(NULL);

    return;
}

static void fast_sleepmode_init_start(void)
{
	int	ret;
	ret = xTaskCreate(fast_sleepmode_init,
	                  FAST_SLEEPMODE_MOD,
	                  (256),
	                  (void *)NULL,
	                  (OS_TASK_PRIORITY_USER + 6),
	                  &fast_sleepmode_init_handler);
	if (ret != pdPASS) {
	    printf("[%s] ERROR(%d)\n", __func__, ret);
	}

#if CFG_PMGR
	if (get_run_mode() == WIFI_DEVICE_MODE_EXT_STATION && RM_PMGR_W_dpm_is_enabled() && fast_connection_sleep_flag) {
		RM_PMGR_W_dpm_job_name_set(FAST_SLEEPMODE_MOD, 0);
	}
#endif /* CFG_PMGR */

	return;
}
#endif /* __SUPPORT_FAST_CONN_SLEEP_2__ */

void print_sys_mode(UINT mode)
{
    char temp_str[30];

    memset(temp_str, 0, sizeof(temp_str));

    switch (mode) {
    case WIFI_DEVICE_MODE_EXT_STATION   :
        bsp_safe_strcpy(temp_str, "Station Only", sizeof(temp_str));
        break;

    case WIFI_DEVICE_MODE_EXT_AP    :
        bsp_safe_strcpy(temp_str, "Soft-AP", sizeof(temp_str));
        break;

#ifdef __SUPPORT_P2P__
    case WIFI_DEVICE_MODE_EXT_P2P   :
        bsp_safe_strcpy(temp_str, "WiFi Direct", sizeof(temp_str));
        break;

    case WIFI_DEVICE_MODE_EXT_P2P_GO  :
        bsp_safe_strcpy(temp_str, "WiFi Direct P2P GO fixed", sizeof(temp_str));
        break;
#endif /* __SUPPORT_P2P__ */

    case WIFI_DEVICE_MODE_EXT_AP_STATION   :
        bsp_safe_strcpy(temp_str, "Station & Soft-AP", sizeof(temp_str));
        break;

#ifdef __SUPPORT_P2P__
    case WIFI_DEVICE_MODE_EXT_P2P_STATION  :
        bsp_safe_strcpy(temp_str, "Station & WiFi Direct", sizeof(temp_str));
        break;
#endif /* __SUPPORT_P2P__ */

    default:
        bsp_safe_strcpy(temp_str, "Unknown Mode ...", sizeof(temp_str));

    }

    printf("\nSystem Mode : %s (%d)\r\n", temp_str, mode);
}

static void wifi_country_regdb_init(void)
{
/*** Setting a country-specific power table   ***/
    {
        char * result_ptr = NULL;
        char c_code[4] = {0, };
#if CFG_PMGR
        if (RM_PMGR_W_dpm_is_wakeup())
        {
            char * c_code_tmp = NULL;
            RM_PMGR_W_rtm_static_get(RTM_STATIC_KEY_COUNTRY_CODE, NULL, NULL, (void **) (&c_code_tmp));
            if (c_code_tmp != NULL)
            {
                bsp_safe_strcpy(c_code, c_code_tmp, sizeof(c_code));
            }
            
#if WIFI_CFG_802_11D_ENABLE
            {
                long rtm_skip_11d = 0;

                if (RM_PMGR_W_rtm_static_get(RTM_STATIC_KEY_SKIP_11D, &rtm_skip_11d, NULL, NULL) == FSP_SUCCESS)
                {
                    bool skip_dot11d = (rtm_skip_11d != 0);
                    WIFI_SetSkipDot11d(&skip_dot11d);
                }
            }
#endif
        }
        else
#endif                                 /* CFG_PMGR */
        {
#ifdef RM_MAP_PERSISTANT_W
            RM_MAP_PERSISTANT_W_Read_STRING(RM_MAP_PERSISTANT_W_get_ctrl(),
                                            ENV_GROUP_WIFIPROFILE,
                                            "country_code",
                                            &result_ptr);
#endif                                 /* RM_MAP_PERSISTANT_W */
            if (result_ptr && strlen(result_ptr))
            {
                bsp_safe_strcpy(c_code, result_ptr, sizeof(c_code));
            }
            else
            {
                bsp_safe_strcpy(c_code, COUNTRY_CODE_DEFAULT, sizeof(c_code));
            }

#if WIFI_CFG_802_11D_ENABLE
#ifdef RM_MAP_PERSISTANT_W
            {
                int skip_11d = 0;

                if (RM_MAP_PERSISTANT_W_Read_INT(RM_MAP_PERSISTANT_W_get_ctrl(),
                                                 ENV_GROUP_WIFIPROFILE,
                                                 WIFI_PROFILE_11D_SKIP,
                                                 &skip_11d) == FSP_SUCCESS)
                {
                    bool skip_dot11d = (skip_11d != 0);
                    WIFI_SetSkipDot11d(&skip_dot11d);
#if CFG_PMGR
                    /* The retained field is a single byte, so store the normalised flag. */
                    RM_PMGR_W_rtm_static_set(RTM_STATIC_KEY_SKIP_11D, skip_dot11d ? 1L : 0L, 0);
#endif
                }
            }
#endif
#endif
            
        }

        ra6w1_regdb_data_init(c_code);
    }

#if WIFI_CFG_802_11D_ENABLE
    fc80211_dot11d_feat_enable();
#endif

}

static int umac_lmac_init (int dpmmode)
{
    BaseType_t   status = pdFAIL;
    unsigned int retry_cnt;
    unsigned int retry_limit = 1024;

    FSP_PARAMETER_NOT_USED(dpmmode);

    /* Apply the configured RTS/CTS protection before the MAC starts transmitting. */
    txl_he_txop_rts_thres_fixed = (uint16_t) RM_WIFI_CFG_RTS_PROT_THRES;

    status = rwnx_mac_task_initiailize(); // rwnx_mac_task call;
    if (status == pdFAIL)
    {
        printf("Fail\n");

        return pdFAIL;
    }

    status = rwnx_driver_task_initiailize(); // rwnx_driver_task_main call ;
    if (status != pdPASS)
    {
        printf("Fail\n");

        return pdFAIL;
    }

    for (retry_cnt = 0; retry_cnt < retry_limit; retry_cnt++)
    {
        if (rwnx_hw_get_status() != 1) /* DRIVER_ACTIVE */
        {
            vTaskDelay(1);
        }
        else
        {
            break;
        }
    }

    if (retry_cnt >= retry_limit)
    {
        printf("Error rwnx_hw_get_status cnt=%d\n", retry_cnt);

        return pdFAIL;
    }

    return pdTRUE;
}

static BaseType_t wifi_domain_preinit(void)
{
    if (SystemCoreClock < cpuclk_26M)
    {
        printf("WLAN does not work at CPU clock retes below %dMhz.\n", cpuclk_26M);

        return pdFAIL;
    }

#if CFG_PMGR
    if (RM_PMGR_W_dpm_is_wakeup() == pdTRUE)
    {
        long timezone_offset = 0;

        RM_PMGR_W_rtm_static_get(RTM_STATIC_KEY_TIMEZONE, &timezone_offset, NULL, NULL);
#if CFG_RTC_W
        R_RTC_W_CalendarTimeZoneSet(R_RTC_W_GetCtrl(), &timezone_offset);
#endif

#if CFG_WIFI
        romac4rtos_initialize(false, dg_configPTIMG_HDR_ADDR);
        romac4rtos_upload(0);
        RM_WIFI_dpm_ptim_event_set(romac4rtos_event());
        fc80211_update_channel_info();
#endif /* CFG_WIFI */

        if (umac_lmac_init(1) == pdFAIL)
        {
            return pdFAIL;
        }
    }
    else
#endif /* CFG_PMGR */
    {
#if CFG_WIFI

#if defined(SLEEP_NOT_REQUIRED) && defined(BSP_MCU_GROUP_RA6W1)
        /* Skip loading the PTIM image: with no sleep the PTIM coprocessor never runs, so its
         * RTM span (dg_configPTIMG_ADDR) is repurposed as the second (retention) heap. Passing
         * img4ptim=0 makes romac4rtos_initialize skip load_ptimg() while still resetting/initing
         * the MAC/DPMST/TIMP RTM structures needed for normal (awake) WiFi operation.
         * Scoped to ra6w1/ra6w2/rrq61001/rrq61051: img4ptim=0 behavior was only validated
         * against this group's prebuilt MAC library; other wifi families must not skip PTIM. */
        romac4rtos_initialize(true, 0);
#else
        romac4rtos_initialize(true, dg_configPTIMG_HDR_ADDR);
#endif

        /* Call when RTM is reset */
        romac4rtos_config(0, 0);
        fc80211_update_channel_info();
#endif /* CFG_WIFI */

        if (umac_lmac_init(0) == pdFAIL)
        {
            return pdFAIL;
        }
    }

#if CFG_PMGR
    if ((get_run_mode() == WIFI_DEVICE_MODE_EXT_STATION) && (RM_PMGR_W_dpm_is_enabled() == pdTRUE))
    {
        /* Preserve the da/develop startup sequencing by treating DPM LLD resource init as best-effort here. */
        (void) RM_PMGR_W_dpm_lld_task_init();
    }
#endif /* CFG_PMGR */

    return pdPASS;
}

static int rm_wifi_domain_preinit(void)
{
    if (wifi_domain_preinit_done)
    {
        return pdTRUE;
    }

    wifi_country_regdb_init();

    if (wifi_domain_preinit() == pdFAIL)
    {
        return pdFAIL;
    }

    wifi_domain_preinit_done = pdTRUE;

    return pdTRUE;
}

int rm_wifi_start_wlan(void)
{
    if (!ra6w1_network_main_get_wlaninit_mode() || ra6w1_network_main_is_wlaninit())
    {
        return pdFAIL;
    }

    if (rm_wifi_domain_preinit() == pdFAIL)
    {
        return pdFAIL;
    }

    if (ra6w1_network_main_init_wlan())
    {
        return pdFAIL;
    }

    return pdTRUE;
}

static void wifi_init(void *pvParameters)
{
    TaskHandle_t xHandle = NULL;

    RA6W1_UNUSED_ARG(pvParameters);

    /*
     * In special cases, such as "BLE-combo + WIFI",
     * this task will occupy CPU for a long time (over 4 sec?).
     * Therefore, we need to set watchdog service suspend to prevent the watchdog reset.
     */
    xHandle = xTaskGetCurrentTaskHandle();

    /* Set the desired wakeup mode. */

#if WATCHDOG_SERVICE_W_CFG_ENABLE
    /* Register the Idle task first. */
    uint8_t idle_task_wdog_id = WATCHDOG_SERVICE_W_NOT_REGISTERED_ID;
    gp_watchdog_service_ins->p_api->registerTask(gp_watchdog_service_ins->p_ctrl, gp_watchdog_service_ins->p_cfg, &idle_task_wdog_id);
    ASSERT_WARNING(WATCHDOG_SERVICE_W_NOT_REGISTERED_ID != idle_task_wdog_id);
    gp_watchdog_service_ins->p_api->setIdleId(gp_watchdog_service_ins->p_ctrl, idle_task_wdog_id);
#endif

#if WIFI_CFG_WATCHDOG_SERVICE_ENABLE
    uint8_t sys_wdog_id = WATCHDOG_SERVICE_W_NOT_REGISTERED_ID;
    g_wifi_cfg.p_watchdog_service->p_api->registerTask(g_wifi_cfg.p_watchdog_service->p_ctrl, g_wifi_cfg.p_watchdog_service->p_cfg, &sys_wdog_id);
    g_wifi_cfg.p_watchdog_service->p_api->notify(g_wifi_cfg.p_watchdog_service->p_ctrl, g_wifi_cfg.p_watchdog_service->p_cfg, sys_wdog_id);
    g_wifi_cfg.p_watchdog_service->p_api->suspend(g_wifi_cfg.p_watchdog_service->p_ctrl, sys_wdog_id);
#endif

    /* Prepare the hardware to run this demo. */
    prvSetupHardware();

    ra6w1_mem_init();

#if (dg_configCODE_LOCATION == NON_VOLATILE_IS_FLASH)
    /* Wakeup source should be saved */
    //==============================================
    // Boot Scenario
    //==============================================

    /* Read SKU_ID from OTP */
    otp_sku_id = rwnx_sku_id_read_otp();

    boot_scenario();

#if CFG_PMGR
    if (RM_PMGR_W_dpm_wakeup_src_get() == BSP_WAKEUP_SOURCE_POR
         || RM_PMGR_W_dpm_wakeup_src_get() == BSP_WAKEUP_RESET
         || RM_PMGR_W_dpm_wakeup_src_get() == BSP_WAKEUP_RESET_WITH_RETENTION)
#endif /* CFG_PMGR */
#if CFG_CLI
        print_version();
#endif
#else
    boot_scenario();
#endif /* (dg_configCODE_LOCATION == NON_VOLATILE_IS_FLASH) */

#if defined (__SUPPORT_PRODTEST__)
    start_prodtest_task();
#endif

#if (dg_configCODE_LOCATION == NON_VOLATILE_IS_FLASH)
#if CFG_PMGR
    if (RM_PMGR_W_dpm_wakeup_src_get() == BSP_WAKEUP_SOURCE_POR
        || RM_PMGR_W_dpm_wakeup_src_get() == BSP_WAKEUP_RESET
        || RM_PMGR_W_dpm_wakeup_src_get() == BSP_WAKEUP_RESET_WITH_RETENTION
        || RM_PMGR_W_dpm_wakeup_src_get() == BSP_WAKEUP_SOURCE_WAKEUP_COUNTER) {
#endif /* CFG_PMGR */
        set_run_mode(get_sys_mode());      // Set Wi-Fi running mode
        print_sys_mode(get_run_mode());
#if CFG_PMGR
    }
#endif /* CFG_PMGR */

#ifdef __SUPPORT_FAST_CONN_SLEEP_2__
#if CFG_PMGR
    extern UCHAR dpm_slp_time_reduce_flag;
    fast_connection_sleep_flag = ra6w1_get_fast_connection_mode();

    /* Let's reduce the booting time in Fast connection mode */
    if (fast_connection_sleep_flag == pdTRUE) {
        PRINTF(YELLOW_COLOR "\n>>> Wi-Fi Fast_Connection mode ...\n" CLEAR_COLOR);
        dpm_slp_time_reduce_flag = pdTRUE;
    } else {
        dpm_slp_time_reduce_flag = pdFALSE;
    }
#endif /* CFG_PMGR */
#endif /* __SUPPORT_FAST_CONN_SLEEP_2__ */
#endif /* (dg_configCODE_LOCATION == NON_VOLATILE_IS_FLASH) */

#if CFG_PMGR
    vPortEnterCritical();
    RM_PMGR_W_dpm_timer_task_create();
    R_BSP_WakeupSourcePinClear();
    vPortExitCritical();
#endif

    bsp_rtc_disable_bod();

#if CFG_PMGR
    RM_PMGR_W_dpm_environ_init();

    if (RM_PMGR_W_dpm_is_wakeup() == pdFALSE) {
        /* get time zone from nvram and update rtm with it */
        RM_PMGR_W_rtm_static_set(RTM_STATIC_KEY_TIMEZONE, get_time_zone(), 0);
    }
#endif /* CFG_PMGR */

#if CFG_RTC_W
#if CFG_PMGR
    if (RM_PMGR_W_dpm_is_wakeup() == pdFALSE)
#endif /* CFG_PMGR */
    {
        long timezone_offset = get_time_zone();
        R_RTC_W_CalendarTimeZoneSet(R_RTC_W_GetCtrl(), &timezone_offset);
    }
#endif /* CFG_RTC_W */

    if (!ra6w1_network_main_get_wlaninit_mode())
    {
        printf("\n\n!!! TEST MODE !!!\nWLAN not initialized.\n\n");
    }
    else
    {
        if (rm_wifi_start_wlan() == pdFAIL)
        {
            printf("Fail\n");
            goto wifi_init_cleanup;
        }
    }

    if (ra6w1_network_main_get_wlaninit_mode()) {
#if defined ( __SUPPORT_FAST_CONN_SLEEP_2__ )
        fast_sleepmode_init_start();
#endif /* ( __SUPPORT_FAST_CONN_SLEEP_2__ ) */
    }

#if WIFI_CFG_WATCHDOG_SERVICE_ENABLE
wifi_init_cleanup:
    g_wifi_cfg.p_watchdog_service->p_api->resumeAndNotify(g_wifi_cfg.p_watchdog_service->p_ctrl, g_wifi_cfg.p_watchdog_service->p_cfg, sys_wdog_id);
    g_wifi_cfg.p_watchdog_service->p_api->unregisterTask(g_wifi_cfg.p_watchdog_service->p_ctrl, sys_wdog_id);
#else
wifi_init_cleanup:
#endif

    vTaskDelete(xHandle);
}

void rm_wifi_init(void)
{
    BaseType_t status;
    TaskHandle_t xHandle;

    /* Never block on RTT output: with BLOCK_IF_FIFO_FULL (the SEGGER default) a writer
     * stalls forever when no RTT host reads buffer 0, which also prevents the system from
     * entering sleep. */
    SEGGER_RTT_ConfigUpBuffer(0, NULL, NULL, 0, SEGGER_RTT_MODE_NO_BLOCK_SKIP);

#if (FSP_USE_HEAP_5 == 0)
    {
        HeapRegion_t	*p_xHeapRegions = xHeapRegions;

        #if defined(SLEEP_NOT_REQUIRED) && defined(BSP_MCU_GROUP_RA6W1)
        /* Absolute symbols from memory_regions.ld; the region's sections are empty so section bounds cannot be used. */
        extern uint8_t RETENTION_HEAP_START;
        extern uint8_t RETENTION_HEAP_LENGTH;
        #endif

        if ( (uint32_t)ucHeap1 < (uint32_t)ucHeap2 ) {
            /* region 0 : ucHeap1 */
            p_xHeapRegions->pucStartAddress = ucHeap1;
            p_xHeapRegions->xSizeInBytes = (size_t)((configTOTAL_HEAP_SIZE >> 2) * 3) ;

            /* region 1 : ucHeap2 */
            ++p_xHeapRegions;
            p_xHeapRegions->pucStartAddress = ucHeap2;
            p_xHeapRegions->xSizeInBytes = (size_t)((configTOTAL_HEAP_SIZE >> 2) * 1) ;

        } else {
            /* region 0 : ucHeap2 */
            p_xHeapRegions->pucStartAddress = ucHeap2;
            p_xHeapRegions->xSizeInBytes = (size_t)((configTOTAL_HEAP_SIZE >> 2) * 1) ;

            /* region 1 : ucHeap1 */
            ++p_xHeapRegions;
            p_xHeapRegions->pucStartAddress = ucHeap1;
            p_xHeapRegions->xSizeInBytes = (size_t)((configTOTAL_HEAP_SIZE >> 2) * 3) ;

        }

        #if defined(SLEEP_NOT_REQUIRED) && defined(BSP_MCU_GROUP_RA6W1)
        /* region 2 : retention heap */
        ++p_xHeapRegions;
        p_xHeapRegions->pucStartAddress = &RETENTION_HEAP_START;
        p_xHeapRegions->xSizeInBytes = (size_t)&RETENTION_HEAP_LENGTH;
        #endif

        /* End mark */
        ++p_xHeapRegions;
        p_xHeapRegions->pucStartAddress = NULL;
        p_xHeapRegions->xSizeInBytes = 0;

        vPortDefineHeapRegions(xHeapRegions);
    }
#endif

    status = xTaskCreate(wifi_init, "WifiInit",
                         WIFI_INIT_STACK_SIZE, NULL,
                         OS_TASK_PRIORITY_HIGHEST, &xHandle);
    ASSERT_ERROR_UNINIT(status == pdPASS);

#if (BSP_CFG_RTOS != 2)
    /* Start the tasks and timer running. */
    vTaskStartScheduler();
#endif

    if (ra6w1_network_main_get_wlaninit_mode())
    {
        /* Wait for supplicant initialization (up to 1 sec) */
        if (!wait_supplicant_done(100))
        {
            printf(">>> Supplicant start failed\n");
        }
    }
}

const char * rm_wifi_otp_sku_id_get_str(void)
{
    switch (otp_sku_id) {
        case TIN_SKU_WIFI6_B24_5:
            return "Dual Band (2.4 + 5 GHz) WI-FI 6";
        case TIN_SKU_WIFI6_B24_5_BLE:
            return "Dual Band (2.4 + 5 GHz) WI-FI 6 w/ BLE";
        case TIN_SKU_WIFI6_B24:
            return "Single Band (2.4 GHz) WI-FI 6";
        case TIN_SKU_WIFI4_B24:
            return "Single Band (2.4 GHz) WI-FI 4";
		default:
			return "UNKNOWN";
    }
}

uint32_t rm_wifi_otp_sku_id_get(void)
{
    return otp_sku_id;
}

uint32_t rm_wifi_build_sku_id_get(void)
{
    return build_sku_id;
}


