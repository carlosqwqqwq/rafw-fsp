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

#include "FreeRTOS.h"
#include "rnCoreWrapAPIs.h"

#if defined (__SUPPORT_ATCMD__)
#include "rm_atcmd_w_core_matter_parse.h"
#endif

#ifdef __cplusplus
extern "C" {
#endif

#include "fsp_common_api.h"
#include "rm_cert.h"

#if defined (__SUPPORT_ATCMD__)
#define ENABLE_CHIP_APP_EXT
#define AT_RESMSG_LEN   256
#endif

/* Set this to the max expected cert size */
#define MAX_CERT_SIZE                            1280
#define CD_CERT_MAX_SIZE                         1280
#define DAC_CERT_MAX_SIZE                        1280
#define PAI_CERT_MAX_SIZE                        1280
#define PRIV_CERT_MAX_SIZE                       1280
#define PUB_CERT_MAX_SIZE                        1280

void app_print_ext(const char *fmt, ...);

#define MATTER_PRV_CHANGED "+MSTATUS=PROV,CHANGED"
#define MATTER_WIFI_IP4EST "+MSTATUS=WIFI,IP4ESTABLISHED"
#define MATTER_WIFI_IP4LST "+MSTATUS=WIFI,IP4LOST"
#define MATTER_WIFI_IP6EST "+MSTATUS=WIFI,IP6ESTABLISHED"
#define MATTER_WIFI_IP6LST "+MSTATUS=WIFI,IP6LOST"
#define MATTER_BLE_EST "+MSTATUS=BLE,ESTABLISHED"
#define MATTER_BLE_DST "+MSTATUS=BLE,DISCONNECTED"
#define MATTER_COMM_COMPLETE "+MSTATUS=COMMISSION,COMPLETED"
#define MATTER_LOCK_COMPLETE "+MSTATUS=LOCK,COMPLETED"
#define MATTER_UNLOCK_COMPLETE "+MSTATUS=UNLOCK,COMPLETED"

void appErrorInt(int err);

extern void shell_command(int argc, char * argv[]);
extern int app_ext_status_get(void);
extern int matter_config_check(void);
extern void set_matter_deviceType(uint16_t edpoint, uint32_t id, uint8_t ver);
extern int set_matter_attribute_control(uint16_t endpoint, uint32_t cluster, uint32_t attributeID, uint8_t *data, uint8_t dataType);
extern int get_matter_attribute_control(uint16_t endpoint, uint32_t cluster, uint32_t attributeID, uint8_t *data, uint16_t dataLen);
extern uint8_t *get_matter_deviceType(uint16_t edpoint);
extern int set_matter_config(char *item, char *value, char *value1, char *value2, char *value3, char *value4);
extern int set_matter_certification_declaration(unsigned char *data, unsigned int size);
extern int set_matter_device_attestation_cert(unsigned char *data, unsigned int size);
extern int set_matter_product_attestation_intermediate_cert(unsigned char *data, unsigned int size);
extern int set_matter_device_attestation_privkey(unsigned char *data, unsigned int size);
extern int set_matter_device_attestation_pubkey(unsigned char *data, unsigned int size);
extern int set_matter_ble_adv_control(int control);
extern int get_matter_onboardingcodes(char *rendezvous);
extern void set_software_fault(const char *faultstring);
extern void set_platform_shutdown(void);
extern int getMacAddrMswLsw(unsigned int iface, unsigned long *macmsw, unsigned long *maclsw);
#if defined(__SUPPORT_ATCMD__)
void RM_MATTER_PRINTF_ATCMD(char *p_str);
#endif
extern void PRINTF_ATCMD_WRAP(const char *fmt, ...);

//EVK LED CONTROL
void set_led_init(void);
void set_led_control(int port, int num, int on);
#ifdef __cplusplus
}
#endif