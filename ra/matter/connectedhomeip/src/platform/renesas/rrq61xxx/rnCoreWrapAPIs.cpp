/*
 *
 *    Copyright (c) 2020 Project CHIP Authors
 *    All rights reserved.
 *    Copyright (c) 2022 Renesas Electronics.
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
#include "bsp_api.h"                   /* Defines CFG_WIFI */
#if CFG_WIFI
#include <AppTask.h>
#include <app-common/zap-generated/cluster-objects.h>
#include <app-common/zap-generated/ids/Clusters.h>
#include <app/clusters/software-diagnostics-server/software-diagnostics-server.h>
#include <app/server/OnboardingCodesUtil.h>
#include <app/util/attribute-storage.h>
#include <app/util/attribute-table.h>
#include <lib/shell/Engine.h>
#include <lwip/netif.h>
#include <setup_payload/QRCodeSetupPayloadGenerator.h>
#include <stdlib.h>

#include "MatterConfig.h"
#include "iface_defs.h"
#include "rnDeviceDataProvider.h"
#include "rnCoreWrapAPIs.h"
#include "wifi_rn_events.h"

#include "RnDeviceAttestationCreds.h"
#ifdef RM_MAP_PERSISTANT_W
#include "rm_map_persistant_w.h"
#include dg_configADNVPARAM_PROJ_FILE
#endif
#ifdef __cplusplus
extern "C" {
#endif
#include "rm_vee_flash_w_rrq_nvram.h"
#include "rm_wifi_api.h"
#include "rm_wifi.h"
#if CHIP_DEVICE_CONFIG_ENABLE_CHIPOBLE
#include "ble_app_main.h"
#endif
#ifdef __cplusplus
}
#endif

using chip::Shell::Engine;

using namespace ::chip;
using namespace ::chip::DeviceLayer;
using namespace ::chip::DeviceLayer::Internal;
using namespace ::chip::Credentials;
using namespace chip::app;
using namespace chip::app::Clusters;


#if defined(__RRQ61400__)
struct ble_msg_context evt_ble_matter;
struct ble_advertise ble_advertise_matter;
#endif

#if defined(__SUPPORT_USR_NVRAM__)
extern "C" int api_usr_nvram_read_int(const char * name, int32_t * _val);
extern "C" char * api_usr_nvram_read_string(const char * name);
extern "C" uint8_t * api_usr_nvram_read_binary(const char * name, uint16_t * size);

extern "C" int api_usr_nvram_write_int(const char * name, int32_t val);
extern "C" int api_usr_nvram_write_string(const char * name, const char * val);
extern "C" int api_usr_nvram_write_binary(const char * name, const char * val, uint16_t size);
extern "C" int32_t api_usr_nvram_delete_item(const char * name);
extern "C" void api_usr_nvram_bank_reset(uint16_t bank);
#endif

char tSerialNum[32]             = {
    0,
};
#if defined(__cplusplus)
 #define FSP_CPP_HEADER    extern "C" {
 #define FSP_CPP_FOOTER    }
#else
 #define FSP_CPP_HEADER
 #define FSP_CPP_FOOTER
#endif
FSP_CPP_HEADER
int R_BSP_WarmStartt(int event);
FSP_CPP_FOOTER

CHIP_ERROR fsp_to_chip_error(fsp_err_t error)
{
    switch(error)
    {
        case FSP_ERR_INVALID_ARGUMENT:
            return CHIP_ERROR_INVALID_ARGUMENT;
        case FSP_ERR_NOT_FOUND:
            return CHIP_DEVICE_ERROR_CONFIG_NOT_FOUND;
        case FSP_ERR_WRITE_FAILED:
            return CHIP_ERROR_PERSISTED_STORAGE_FAILED;
        case FSP_ERR_NOT_OPEN:
            return CHIP_DEVICE_ERROR_CONFIG_NOT_FOUND;
        case FSP_ERR_ERASE_FAILED:
            return CHIP_ERROR_PERSISTED_STORAGE_FAILED;
        case FSP_SUCCESS:
            return CHIP_NO_ERROR;
        default:
            return CHIP_DEVICE_ERROR_CONFIG_NOT_FOUND;
    }
}

int R_BSP_WarmStartt(int event)
{
    return event + 1;
}


__attribute__((weak)) void appError(CHIP_ERROR error)
{
    // Default behavior (core fallback)
    ChipLogError(AppServer, "appError default handler: %" CHIP_ERROR_FORMAT, error.Format());
}

void ble_init(void)
{
#ifdef __RRQ61400__
    app_start_ble_main();
#endif
}

void ble_deinit(void)
{
#ifdef __RRQ61400__
    (void) chip::DeviceLayer::ConnectivityMgr().SetBLEAdvertisingEnabled(false);
    app_stop_ble_main();
#endif
}

void ble_advertising_start(void)
{
#ifdef __RRQ61400__
    ble_adv_start();
#endif
}

void ble_advertising_stop(void)
{
#ifdef __RRQ61400__
    ble_adv_stop();
#endif
}

void ble_disconnect(void)
{
#ifdef __RRQ61400__
    ble_close_connection();
#endif
}

void ble_set_advertise_interval(unsigned short min, unsigned short max)
{
#if defined(__RRQ61400__)
    ble_advertise_matter.interval_min = min;
    ble_advertise_matter.interval_max = max;
#endif
    return;
}

int ble_set_advertise_data(char * adv_data, char data_len)
{
    if (data_len > BLE_ADV_DATA_MAX_SIZE)
        return RN_STATUS_FAIL;
#if defined(__RRQ61400__)
    ble_advertise_matter.advertise_data_len = data_len;
    memcpy(ble_advertise_matter.advertise_data, adv_data, data_len);
#endif
    return RN_STATUS_OK;
}

int ble_set_scan_response_data(char * res_data, char data_len)
{
    if (data_len > BLE_SCAN_RESP_DATA_MAX_SIZE)
        return RN_STATUS_FAIL;
#if defined(__RRQ61400__)
    ble_advertise_matter.scan_response_data_len = data_len;
    memcpy(ble_advertise_matter.scan_response_data, res_data, data_len);
#endif
    return RN_STATUS_OK;
}

int wifi_provision(char * ssid, char * passkey, unsigned int sec)
{
    CHIP_ERROR err = CHIP_ERROR_INVALID_ARGUMENT;
    int security = sec;
    int profileComplete = 1;

#ifdef RM_MAP_PERSISTANT_W
    fsp_err_t status = RM_MAP_PERSISTANT_W_Write_STRING(RM_MAP_PERSISTANT_W_get_ctrl(),
                                                         ENV_GROUP_WIFIPROFILE, WIFI_PROFILE_SSID_0, ssid);
    err = fsp_to_chip_error(status);
#endif

    if (err != CHIP_NO_ERROR)
        return err.AsInteger();

#ifdef RM_MAP_PERSISTANT_W
    status = RM_MAP_PERSISTANT_W_Write_INT(RM_MAP_PERSISTANT_W_get_ctrl(), ENV_GROUP_WIFIPROFILE,
                                           WIFI_PROFILE_SECURITY_0, security);
    err = fsp_to_chip_error(status);
#endif
    if (err != CHIP_NO_ERROR)
        return err.AsInteger();

    if (passkey != NULL)
    {
#ifdef RM_MAP_PERSISTANT_W
        status = RM_MAP_PERSISTANT_W_Write_STRING(RM_MAP_PERSISTANT_W_get_ctrl(), ENV_GROUP_WIFIPROFILE,
		                                           WIFI_PROFILE_ENCKEY_0, passkey);
        err = fsp_to_chip_error(status);
#endif
    }
    if (err != CHIP_NO_ERROR)
        return err.AsInteger();

#ifdef RM_MAP_PERSISTANT_W
    status = RM_MAP_PERSISTANT_W_Write_INT(RM_MAP_PERSISTANT_W_get_ctrl(), ENV_GROUP_WIFIPROFILE,
                                           WIFI_PROFILE_COMPLETE, profileComplete);
    err = fsp_to_chip_error(status);
#endif
    printf("wifi_provision: cred: %s %d %s\n", ssid, sec, passkey);
    return err.AsInteger();
}

void wifi_callback(WIFIEvent_t * xEvent)
{
    if (xEvent->xEventType == eWiFiEventConnected)
        wifi_noti_connected();
    else if (xEvent->xEventType == eWiFiEventDisconnected)
        wifi_noti_disconnected();
    return;
}

int wifi_connect(void)
{
    WIFIReturnCode_t wifi_err;
    /* Setup Access Point connection parameters */
    WIFINetworkParams_t net_params = { 0 };
    CHIP_ERROR err;
    wifi_sec_t sec;
    int tmp = 0;
    int security = 0;
    char *result_ptr = NULL;

#ifdef RM_MAP_PERSISTANT_W
    fsp_err_t status = RM_MAP_PERSISTANT_W_Read_STRING(RM_MAP_PERSISTANT_W_get_ctrl(),
                                                       ENV_GROUP_WIFIPROFILE, WIFI_PROFILE_SSID_0, &result_ptr);
    err = fsp_to_chip_error(status);
#endif

    if (err == CHIP_DEVICE_ERROR_CONFIG_NOT_FOUND)
    {
        return RN_STATUS_FAIL;
    }
    if (result_ptr)
    {
        net_params.ucSSIDLength = strlen(result_ptr);
        if (net_params.ucSSIDLength >= wificonfigMAX_SSID_LEN)
        {
            net_params.ucSSIDLength = wificonfigMAX_SSID_LEN - 1;
        }
        memset(net_params.ucSSID, 0, sizeof(net_params.ucSSID));
        memcpy(net_params.ucSSID, result_ptr, net_params.ucSSIDLength);
        net_params.ucSSID[net_params.ucSSIDLength] = '\0';
    }
    result_ptr = NULL;
#ifdef RM_MAP_PERSISTANT_W
    status = RM_MAP_PERSISTANT_W_Read_INT(RM_MAP_PERSISTANT_W_get_ctrl(), ENV_GROUP_WIFIPROFILE,
                                          WIFI_PROFILE_SECURITY_0, &security);
    err = fsp_to_chip_error(status);
#endif
    if (err == CHIP_DEVICE_ERROR_CONFIG_NOT_FOUND)
    {
        return RN_STATUS_FAIL;
    }
    sec = static_cast<wifi_sec_t>(security);

    net_params.ucChannel = 0;
    if ((sec == WIFI_SEC_WPA) || (sec == WIFI_SEC_WPA2))
    { // WPA/WPA2
#ifdef RM_MAP_PERSISTANT_W
        status = RM_MAP_PERSISTANT_W_Read_STRING(RM_MAP_PERSISTANT_W_get_ctrl(), ENV_GROUP_WIFIPROFILE,
                                                 WIFI_PROFILE_ENCKEY_0, &result_ptr);
        err = fsp_to_chip_error(status);
#endif
        if (err == CHIP_DEVICE_ERROR_CONFIG_NOT_FOUND)
        {
            return RN_STATUS_FAIL;
        }
        if (result_ptr)
        {
            net_params.xPassword.xWPA.ucLength = strlen(result_ptr);
            if (net_params.xPassword.xWPA.ucLength >= wificonfigMAX_PASSPHRASE_LEN)
            {
                net_params.xPassword.xWPA.ucLength = wificonfigMAX_PASSPHRASE_LEN - 1;
            }
            memset(net_params.xPassword.xWPA.cPassphrase, 0, sizeof(net_params.xPassword.xWPA.cPassphrase));
            memcpy(net_params.xPassword.xWPA.cPassphrase, result_ptr, net_params.xPassword.xWPA.ucLength);
            net_params.xPassword.xWPA.cPassphrase[net_params.xPassword.xWPA.ucLength] = '\0';
        }
        result_ptr = NULL;

        if (sec == WIFI_SEC_WPA)
        {
            net_params.xSecurity = eWiFiSecurityWPA;
        }
        else
        {
            net_params.xSecurity = eWiFiSecurityWPA2;
        }
    }
    else if (sec == WIFI_SEC_NONE)
    { // OPEN
        net_params.xSecurity = eWiFiSecurityOpen;
        memset(net_params.xPassword.xWPA.cPassphrase, 0x00, wificonfigMAX_PASSPHRASE_LEN);
    }

    WIFI_RegisterEvent(eWiFiEventConnected,
                       wifi_callback); // when this function implemented, should be remove
                                       // regarding code of matter_wifi_conn_status in util_api.c
    WIFI_RegisterEvent(eWiFiEventDisconnected,
                       wifi_callback); // when this function implemented, should be remove
                                       // regarding code of matter_wifi_conn_status in util_api.c
    /* Connect to the Access Point */
    wifi_err = WIFI_ConnectAP(&net_params);
    if (wifi_err != eWiFiSuccess)
        return RN_STATUS_FAIL;
    while (1)
    {
        if (WIFI_IsConnected(&net_params) == eWiFiSuccess)
        {
            return RN_STATUS_OK;
        }
        tmp++;
        vTaskDelay(portCONVERT_MS_2_TICKS(1000));
        if (tmp >= 10)
        {
            return RN_STATUS_FAIL;
        }
    }

    vTaskDelay(5);
    return RN_STATUS_OK;
}

int wifi_disconnect(void)
{
    if (WIFI_Disconnect() == eWiFiSuccess)
        return RN_STATUS_OK;
    else
        return RN_STATUS_FAIL;
}

int is_wifi_connect(void)
{
    CHIP_ERROR err;
    /* Setup Access Point connection parameters */
    WIFINetworkParams_t net_params = { 0 };
    wifi_sec_t sec;
    int security = 0;
    char * result_ptr = NULL;

#ifdef RM_MAP_PERSISTANT_W
    fsp_err_t status = RM_MAP_PERSISTANT_W_Read_STRING(RM_MAP_PERSISTANT_W_get_ctrl(),
                                                       ENV_GROUP_WIFIPROFILE, WIFI_PROFILE_SSID_0, &result_ptr);
    err = fsp_to_chip_error(status);
#endif
    if (err == CHIP_DEVICE_ERROR_CONFIG_NOT_FOUND)
    {
        return RN_STATUS_FAIL;
    }
    if (result_ptr)
    {
        net_params.ucSSIDLength = strlen(result_ptr);
        if (net_params.ucSSIDLength >= wificonfigMAX_SSID_LEN)
        {
            net_params.ucSSIDLength = wificonfigMAX_SSID_LEN - 1;
        }
        memset(net_params.ucSSID, 0, sizeof(net_params.ucSSID));
        memcpy(net_params.ucSSID, result_ptr, net_params.ucSSIDLength);
        net_params.ucSSID[net_params.ucSSIDLength] = '\0';
    }
    result_ptr = NULL;

#ifdef RM_MAP_PERSISTANT_W
    status = RM_MAP_PERSISTANT_W_Read_INT(RM_MAP_PERSISTANT_W_get_ctrl(), ENV_GROUP_WIFIPROFILE,
                                          WIFI_PROFILE_SECURITY_0, &security);
    err = fsp_to_chip_error(status);
#endif
    if (err == CHIP_DEVICE_ERROR_CONFIG_NOT_FOUND)
    {
        return RN_STATUS_FAIL;
    }
    sec = static_cast<wifi_sec_t>(security);

    net_params.ucChannel = 0;
    if ((sec == WIFI_SEC_WPA) || (sec == WIFI_SEC_WPA2))
    { // WPA/WPA2
#ifdef RM_MAP_PERSISTANT_W
        status = RM_MAP_PERSISTANT_W_Read_STRING(RM_MAP_PERSISTANT_W_get_ctrl(), ENV_GROUP_WIFIPROFILE,
                                               WIFI_PROFILE_ENCKEY_0, &result_ptr);
        err = fsp_to_chip_error(status);
#endif
        if (err == CHIP_DEVICE_ERROR_CONFIG_NOT_FOUND)
        {
            return RN_STATUS_FAIL;
        }
        if (result_ptr)
        {
            net_params.xPassword.xWPA.ucLength = strlen(result_ptr);
            if (net_params.xPassword.xWPA.ucLength >= wificonfigMAX_PASSPHRASE_LEN)
            {
                net_params.xPassword.xWPA.ucLength = wificonfigMAX_PASSPHRASE_LEN - 1;
            }
            memset(net_params.xPassword.xWPA.cPassphrase, 0, sizeof(net_params.xPassword.xWPA.cPassphrase));
            memcpy(net_params.xPassword.xWPA.cPassphrase, result_ptr, net_params.xPassword.xWPA.ucLength);
            net_params.xPassword.xWPA.cPassphrase[net_params.xPassword.xWPA.ucLength] = '\0';
        }
        result_ptr = NULL;
        if (sec == WIFI_SEC_WPA)
            net_params.xSecurity = eWiFiSecurityWPA;
        else
            net_params.xSecurity = eWiFiSecurityWPA2;
    }
    else if (sec == WIFI_SEC_NONE)
    { // OPEN
        net_params.xSecurity = eWiFiSecurityOpen;
        memset(net_params.xPassword.xWPA.cPassphrase, 0x00, wificonfigMAX_PASSPHRASE_LEN);
    }
    if (WIFI_IsConnected(&net_params) == eWiFiSuccess)
        return RN_STATUS_OK;
    else
        return RN_STATUS_FAIL;
}

int wifi_noti_started(void)
{
    PlatformMgrImpl().HandleWifiSystemEvent(WIFI_EVENT, RN_WIFI_STARTUP_IND_ID, NULL);
    return RN_STATUS_OK;
}

int wifi_noti_connected(void)
{
    PlatformMgrImpl().HandleWifiSystemEvent(WIFI_EVENT, RN_WIFI_CONNECT_IND_ID, NULL);
    return RN_STATUS_OK;
}

int wifi_noti_disconnected(void)
{
    R_BSP_WarmStartt(3);
    PlatformMgrImpl().HandleWifiSystemEvent(WIFI_EVENT, RN_WIFI_DISCONNECT_IND_ID, NULL);
    return RN_STATUS_OK;
}

int wifi_noti_ipv4(void)
{
    PlatformMgrImpl().HandleWifiSystemEvent(IP_EVENT, IP_EVENT_STA_GOT_IP, NULL);
    return RN_STATUS_OK;
}

int wifi_noti_ipv6(void)
{
    PlatformMgrImpl().HandleWifiSystemEvent(IP_EVENT, IP_EVENT_GOT_IP6, NULL);
    return RN_STATUS_OK;
}

int check_wifi_provisioning_info(void)
{
    WIFIConnectionInfo_t pxConnectionInfo;
    WIFIReturnCode_t res;
    res = WIFI_GetConnectionInfo(&pxConnectionInfo);

    if (res != eWiFiSuccess)
        return RN_STATUS_FAIL;

    if ((pxConnectionInfo.ucSSIDLength == 0) || (strlen((const char *)&pxConnectionInfo.ucSSID[0]) == 0))
        return RN_STATUS_FAIL;
    return RN_STATUS_OK;
}

char * getSerialNumber(void)
{
    uint8_t pucMac[wificonfigMAX_BSSID_LEN] = { 0 };

    if (WIFI_GetMAC(pucMac) == eWiFiSuccess)
    {
        sprintf(tSerialNum, "%s_%02X%02X%02X", DEVICE_SERIAL_SUFFIX, pucMac[3], pucMac[4], pucMac[5]);
    }
    RENES_LOG("getSerialNumber %02X%02X%02X%02X%02X%02X\r\n", pucMac[0], pucMac[1], pucMac[2], pucMac[3], pucMac[4], pucMac[5]);
    return (char *) tSerialNum;
}

extern "C" __attribute__((weak)) void app_ext_status_set(matterDeviceStatus val)
{
}

extern "C" int set_matter_ble_adv_control(int control)
{
    CHIP_ERROR err = CHIP_NO_ERROR;
    bool adv_enabled;

    adv_enabled = ConnectivityMgr().IsBLEAdvertisingEnabled();
    if (control)
    {
        if (adv_enabled)
        {
            RENES_LOG("BLE advertising already enabled\r\n");
        }
        else
        {
            RENES_LOG("Starting BLE advertising\r\n");
            // err = ConnectivityMgr().SetBLEAdvertisingEnabled(control);

            PlatformMgrImpl().HandleWifiSystemEvent(IP_EVENT, IP_EVENT_GOT_IP6, NULL);
        }
    }
    else
    {
        if (adv_enabled)
        {
            RENES_LOG("Stopping BLE advertising\r\n");
            // err = ConnectivityMgr().SetBLEAdvertisingEnabled(control);
            PlatformMgrImpl().HandleWifiSystemEvent(IP_EVENT, IP_EVENT_STA_LOST_IP, NULL);
        }
        else
        {
            RENES_LOG("BLE advertising already stopped\r\n");
        }
    }

    return err.AsInteger();
}

int matter_read_nvram_int(const char * name, int * _val)
{
    int res = -1;

#if defined(__SUPPORT_USR_NVRAM__)
    unsigned short _size;
    uint8_t * val = NULL;

    val = api_usr_nvram_read_binary(name, &_size);
    if (_size > 0)
    {
        *_val = *(int *) val;
        res   = 0;
    }
    else
    {
        // RENES_LOG("[%s] Read Err (%d, %d)!!!\n", __func__, val, _size);
    }
#endif

    return res;
}

char * matter_read_nvram_string(const char * name)
{
    char * str = NULL;

#if defined(__SUPPORT_USR_NVRAM__)
    str = api_usr_nvram_read_string(name);
#endif

    return str;
}

int matter_read_nvram_binary(const char * name, void * val, unsigned int size)
{
    int res = -1;

#if defined(__SUPPORT_USR_NVRAM__)
    unsigned short _size;
    uint8_t * bin = NULL;

    bin = api_usr_nvram_read_binary(name, &_size);
    memcpy(val, (void *) bin, (size < _size) ? size : _size);
    res = _size;
#endif

    return res;
}

int matter_write_nvram_int(const char * name, int val)
{
    int res = -1;

#if defined(__SUPPORT_USR_NVRAM__)
    res = api_usr_nvram_write_binary(name, (const char *) &val, 4);
#endif

    return res;
}

int matter_write_nvram_string(const char * name, const char * val)
{
    int res = -1;

#if defined(__SUPPORT_USR_NVRAM__)
    res = api_usr_nvram_write_string(name, val);
#endif

    return res;
}

int matter_write_nvram_binary(const char * name, const char * val, unsigned int size)
{
    int res = -1;

#if defined(__SUPPORT_USR_NVRAM__)
    res = api_usr_nvram_write_binary(name, val, size);
#endif

    return res;
}

int matter_delete_nvram_env(const char * name)
{
    int res = -1;

#if defined(__SUPPORT_USR_NVRAM__)
    res = api_usr_nvram_delete_item(name);
#endif

    return res;
}

int matter_delete_tmp_nvram_env(const char * name)
{
    int res = -1;

#if defined(__SUPPORT_USR_NVRAM__)
    res = api_usr_nvram_delete_item(name);
#endif

    return res;
}

int matter_save_tmp_nvram(void)
{
    return 0;
}

void matter_init_nvram(void)
{
#if defined(__SUPPORT_USR_NVRAM__)
    api_usr_nvram_bank_reset(0);
    api_usr_nvram_bank_reset(1);
    api_usr_nvram_bank_reset(2);
#endif
}
#endif                                 /* CFG_WIFI */
