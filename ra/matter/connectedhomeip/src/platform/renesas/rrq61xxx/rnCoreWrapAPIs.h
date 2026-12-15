/*
 *
 *    Copyright (c) 2023 Renesas Electronics Corporation and/or its  affiliates
 *    All rights reserved.
 *
 *    Licensed under the Apache License, Version 2.0 (the "License");
 *    you may not use this file except in compliance with the License.
 *    You may obtain a copy of the License at
 *
 *        http://www.apache.org/licenses/LICENSE-2.0

 *
 *    Unless required by applicable law or agreed to in writing, software
 *    distributed under the License is distributed on an "AS IS" BASIS,
 *    WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *    See the License for the specific language governing permissions and
 *    limitations under the License.
 */

#pragma once
#include "bsp_api.h"                   /* Defines CFG_WIFI */
#if CFG_WIFI

#include "FreeRTOS.h"

#include "rm_wifi.h"
#include "sdk_defs.h"
#include "rm_matter_wifi_cfg.h"

#ifdef __cplusplus
extern "C" {
#endif

#include "fsp_common_api.h"

#if !defined(__FILENAME__)
#define __FILENAME__ (strrchr(__FILE__,'/')+1)
#endif

#define _SYS_REBOOT_POR_  1
#define _SYS_REBOOT_  2

void reboot_func(UINT flag);

#define MATTER_DGB 1

#if MATTER_DGB // debug on
#define RENES_LOG(...) {    \
        printf( __VA_ARGS__); \
        printf("\r\n"); \
    }
    
#define shell_print(...) printf( __VA_ARGS__);

#define CHIP_LOG(...) {     \
        printf( __VA_ARGS__); \
        printf("\r\n");  \
    }

#else // debug off
#define	RENES_LOG(...)  ((void)0);

#define shell_print(...)  ((void)0);
#define CHIP_LOG(...)  ((void)0);

#endif 


#define BLE_ADV_DATA_MAX_SIZE           (0x1F - 3)
#define BLE_SCAN_RESP_DATA_MAX_SIZE     (0x1F)

#ifdef __RRQ61400__
#define DEVICE_SERIAL_SUFFIX    "RRQ61400"
#else
#define DEVICE_SERIAL_SUFFIX    "RRQ61000"
#endif

#define BLE_ADV_DATA_MAX_SIZE           (0x1F - 3)
#define BLE_SCAN_RESP_DATA_MAX_SIZE     (0x1F)

#undef USE_LVL_VALUE_RAM  //Feature for TEST CASE LEVEL Control

typedef enum _matterDeviceStatus {
    _Status_IDLE = -1,
    _Status_factoryreset_done = 0,
    _Status_boot_ready = 1,
    _Status_need_configuration = 5,
    _Status_AP_mode_start = 10,
    _Status_commissioning_mode_start = 11,
    _Status_commissioning_mode_done = 12,
    _Status_network_OK = 15,
    _Status_network_Fail = 16,
    _Status_STA_start = 20,
    _Status_STA_done = 25,
    _Status_MCUOTA = 30
} matterDeviceStatus;

char *getSerialNumber(void);

#ifdef __RRQ61400__
enum ble_matter_event {
    BT_EVT_DEVICE_READY = 0x0001,
    BT_EVT_DEVICE_CONNECT,
    BT_EVT_DEVICE_WRITE_RX,
    BT_EVT_DEVICE_WRITE_CCCD,
    BT_EVT_DEVICE_WRITE_CONFIRM,
    BT_EVT_DEVICE_UPDATE_MTU,
    BT_EVT_DEVICE_DISCONNECTED,
    BT_EVT_DEVICE_MAX
};

struct ble_gatt_context
{
    unsigned char *data;
    unsigned short len;
    unsigned short mtu;
};

struct ble_msg_context
{
    unsigned char conn_handle;
    unsigned short header;
    unsigned short bType;
    unsigned char disconn_reason;

    struct ble_gatt_context gatt;
};

struct ble_advertise
{
    unsigned short interval_min;
    unsigned short interval_max;
    unsigned char advertise_data_len;
    unsigned char advertise_data[32];
    unsigned char scan_response_data_len;
    unsigned char scan_response_data[32];
};

extern struct ble_msg_context evt_ble_matter;
extern struct ble_advertise ble_advertise_matter;
extern void combo_init(void);
extern void app_rst_gap(void);
extern void app_cancel(void);
extern void app_set_adv_forced(int value);
extern void app_disconnect(void);
extern void gtl_init(void *arg);
extern void ble_comm_event(struct ble_msg_context * evt);
extern uint8_t ble_gattc_indicate_send(uint8_t *data, uint16_t length);
#endif

extern void ble_init(void);
extern void ble_deinit(void);
extern void ble_advertising_start(void);
extern void ble_advertising_stop(void);
extern void ble_disconnect(void);
extern void ble_set_advertise_interval(unsigned short min, unsigned short max);
extern int ble_set_advertise_data(char *adv_data, char data_len);
extern int ble_set_scan_response_data(char *res_data, char data_len);
extern int wifi_connect(void);
extern int wifi_provision(char *ssid, char *passkey, unsigned int sec);
extern int wifi_disconnect(void);
extern int is_wifi_connect(void);

extern int wifi_noti_started(void);
extern int wifi_noti_connected(void);
extern int wifi_noti_disconnected(void);
extern int wifi_noti_ipv4(void);
extern int wifi_noti_ipv6(void);
extern int check_wifi_provisioning_info(void);
extern void set_platform_shutdown(void);
extern int getMacAddrMswLsw(unsigned int iface, unsigned long *macmsw, unsigned long *maclsw);
extern int cc_set_network_str(const char *name, int iface, const char *val);

extern int matter_read_nvram_int(const char *name, int *_val);
extern char* matter_read_nvram_string(const char *name);
extern int matter_read_nvram_binary(const char *name, void *val, unsigned int size);
extern int matter_write_nvram_int(const char *name, int val);
extern int matter_write_nvram_string(const char *name, const char *val);
extern int matter_write_nvram_binary(const char *name, const char *val, unsigned int size);

extern int matter_delete_nvram_env(const char *name);
extern int matter_delete_tmp_nvram_env(const char *name);
extern int matter_save_tmp_nvram(void);
extern void matter_init_nvram(void);
#ifdef __cplusplus
}

#include <lib/core/CHIPError.h>
__attribute__((weak)) void appError(CHIP_ERROR error);
extern "C" void app_ext_status_set(matterDeviceStatus _val);
CHIP_ERROR fsp_to_chip_error(fsp_err_t error);
#endif
extern int check_net_init(int iface);
extern int RM_WIFI_dpm_supp_is_connected(void);
extern void rrq61x_net_check(int iface_flag, int simple);
#endif                                 /* CFG_WIFI */
