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
#include <AppTask.h>
#include <app-common/zap-generated/cluster-objects.h>
#include <app-common/zap-generated/ids/Clusters.h>
#include <app/clusters/software-diagnostics-server/software-diagnostics-server.h>
#include <app/server/OnboardingCodesUtil.h>
#include <app/util/attribute-storage.h>
#include <app/util/attribute-table.h>
#include <lib/shell/Engine.h>
#include <setup_payload/QRCodeSetupPayloadGenerator.h>
#include <stdlib.h>

#include "MatterConfig.h"
#include "rnDeviceDataProvider.h"
#include "rnDeviceWrapAPIs.h"

#include "RnDeviceAttestationCreds.h"

using chip::Shell::Engine;

using namespace ::chip;
using namespace ::chip::DeviceLayer;
using namespace ::chip::DeviceLayer::Internal;
using namespace ::chip::Credentials;
using namespace chip::app;
using namespace chip::app::Clusters;

static EmberAfDeviceType DeviceTypeList[] = { { 0x0016, 1 }, { 0, 1 } };

matterDeviceStatus latestStatus = _Status_IDLE;
static constexpr size_t kMaxThreadNameLength = 32;

void appErrorInt(int err)
{
    char msg[64];
    RENES_LOG("!!!!!!!!!!!! App Critical Error: %d (=0x%x) !!!!!!!!!!!", err, err);
    snprintf(msg, sizeof msg, "App Error:%d", err);
    set_software_fault(msg);
    while (true)
        vTaskDelay(10);
}

void appError(CHIP_ERROR error)
{
    appErrorInt(static_cast<int>(error.AsInteger()));
}

void shell_command(int argc, char * argv[])
{
    Engine::Root().ExecCommand(argc, argv);
}

void PRINTF_ATCMD_WRAP(const char *fmt, ...)
{
#if defined(ENABLE_CHIP_APP_EXT)
    char *at_buf = NULL;
    va_list ap;

    at_buf = (char *)pvPortMalloc(AT_RESMSG_LEN);
    if (at_buf == NULL) {
        RENES_LOG("- [%s] Failed to allocate the PRINTF_ATCMD_WRAP buffer\r\n", __func__);
        return;
    }
    va_start(ap, fmt);
    vsnprintf(at_buf, AT_RESMSG_LEN, fmt, ap);
    va_end(ap);
    RM_MATTER_PRINTF_ATCMD(at_buf);
    vPortFree(at_buf);
#endif // ENABLE_CHIP_APP_EXT
}

void app_print_ext(const char * fmt, ...)
{
#if defined(ENABLE_CHIP_APP_EXT)
    char *buf = NULL;
    va_list ap;

    buf = (char *)pvPortMalloc(AT_RESMSG_LEN);
    if (buf == NULL) {
        RENES_LOG("- [%s] Failed to allocate the app_print_ext buffer\r\n", __func__);
        return;
    }

    va_start(ap, fmt);
    vsnprintf(buf, AT_RESMSG_LEN, fmt, ap);
    va_end(ap);

    PRINTF_ATCMD_WRAP("\r\n%s\r\n", buf);

    va_end(ap);
    vPortFree(buf);
#endif // ENABLE_CHIP_APP_EXT
}

void app_ext_status_set(matterDeviceStatus _val)
{
#if defined(ENABLE_CHIP_APP_EXT)
    latestStatus = _val;

    PRINTF_ATCMD_WRAP("\r\n+MSTATUS=%d\r\n", _val);
#endif // ENABLE_CHIP_APP_EXT
}

int app_ext_status_get(void)
{
#if defined(ENABLE_CHIP_APP_EXT)
    return (int) latestStatus;
#else
    return 0;
#endif // ENABLE_CHIP_APP_EXT
}

int matter_config_check(void)
{
#if defined(ENABLE_CHIP_APP_EXT)
    uint16_t discriminator;
    DeviceLayer::GetCommissionableDataProvider()->GetSetupDiscriminator(discriminator);
    if (discriminator == 0)
        return RN_STATUS_FAIL;
    else
        return RN_STATUS_OK;
#endif // ENABLE_CHIP_APP_EXT
    return 0;
}

void set_matter_deviceType(uint16_t edpoint, uint32_t id, uint8_t ver)
{
    DeviceTypeList[edpoint].deviceId      = id;
    DeviceTypeList[edpoint].deviceVersion = ver;
}

uint8_t * get_matter_deviceType(uint16_t edpoint)
{
    return (uint8_t *) &DeviceTypeList[edpoint];
}

int set_matter_config(char * item, char * value, char * value1, char * value2, char * value3, char * value4)
{
    CHIP_ERROR err = CHIP_NO_ERROR;
    if (strncasecmp(item, "DISC", 4) == 0)
    {
        err = Rn::rnDeviceDataProvider::GetDeviceDataProvider().SetSetupDiscriminator((unsigned short) atoi(value));
    }
    else if (strncasecmp(item, "PINCODE", 7) == 0)
    {
        err = Rn::rnDeviceDataProvider::GetDeviceDataProvider().SetSetupPasscode(atoi(value));
    }
    else if (strncasecmp(item, "VID", 3) == 0)
    {
        err = Rn::rnDeviceDataProvider::GetDeviceDataProvider().SetVendorId(atoi(value));
    }
    else if (strncasecmp(item, "PID", 3) == 0)
    {
        err = Rn::rnDeviceDataProvider::GetDeviceDataProvider().SetProductId((unsigned short) atoi(value));
    }
    else if (strncasecmp(item, "HWVER", 5) == 0)
    {
        err = Rn::rnDeviceDataProvider::GetDeviceDataProvider().SetHardwareVersion((unsigned short) atoi(value));
    }
    else if (strncasecmp(item, "SPKPCNT", 7) == 0)
    {
        err = Rn::rnDeviceDataProvider::GetDeviceDataProvider().SetSpake2pIterationCount(atoi(value));
    }
    else if (strncasecmp(item, "SPKPSALT", 8) == 0)
    {
        size_t saltLen = strlen(value);
        err            = Rn::rnDeviceDataProvider::GetDeviceDataProvider().SetSpake2pSalt(value, saltLen);
    }
    else if (strncasecmp(item, "SPKPVF", 6) == 0)
    {
        size_t verifierLen = strlen(value);
        err                = Rn::rnDeviceDataProvider::GetDeviceDataProvider().SetSpake2pVerifier(value, verifierLen);
    }
    else if (strncasecmp(item, "DEVTYPE", 7) == 0)
    {
        chip::Span<const EmberAfDeviceType> devicetypelst;
        chip::EndpointId edpoint = 1;
        uint32_t devicetypeid    = atoi(value);
        uint8_t deviceversion    = (uint8_t) atoi(value1);

        err = Rn::rnDeviceDataProvider::GetDeviceDataProvider().SetDeviceTypeIdEp1(devicetypeid);
        if (err == CHIP_NO_ERROR)
            err = Rn::rnDeviceDataProvider::GetDeviceDataProvider().SetDeviceTypeVersionEp1(deviceversion);

        set_matter_deviceType((uint16_t) edpoint, devicetypeid, deviceversion);
        devicetypelst = chip::Span<const EmberAfDeviceType>((EmberAfDeviceType *) get_matter_deviceType((uint16_t) edpoint), 1);
        emberAfSetDeviceTypeList(edpoint, devicetypelst);
    }
    else
        return RN_STATUS_FAIL;

    return err.AsInteger();
}

int get_matter_onboardingcodes(char * rendezvous)
{
    chip::RendezvousInformationFlags aRendezvousFlags;
    char qrCodeBuffer[chip::QRCodeBasicSetupPayloadGenerator::kMaxQRCodeBase38RepresentationLength + 1];
    chip::MutableCharSpan QRCode(qrCodeBuffer);
    char qrCodeUrlBuffer[128];

    if (strcasecmp(rendezvous, "none") == 0)
        aRendezvousFlags = chip::RendezvousInformationFlag::kNone;
    else if (strcasecmp(rendezvous, "softap") == 0)
        aRendezvousFlags = chip::RendezvousInformationFlag::kSoftAP;
    else if (strcasecmp(rendezvous, "ble") == 0)
        aRendezvousFlags = chip::RendezvousInformationFlag::kBLE;
    else if (strcasecmp(rendezvous, "onnetwork") == 0)
        aRendezvousFlags = chip::RendezvousInformationFlag::kOnNetwork;
    else
        return RN_STATUS_FAIL;

    if (GetQRCode(QRCode, aRendezvousFlags) != CHIP_NO_ERROR)
        return RN_STATUS_FAIL;
    if (GetQRCodeUrl(qrCodeUrlBuffer, sizeof(qrCodeUrlBuffer), QRCode) != CHIP_NO_ERROR)
        return RN_STATUS_FAIL;

    PRINTF_ATCMD_WRAP("\r\n+MSTATUS=BRDINFO,%s\r\n", qrCodeUrlBuffer);
    return RN_STATUS_OK;
}

int set_matter_certification_declaration(unsigned char * data, unsigned int size)
{
    CHIP_ERROR err;
    err = Renes::SetCertificationDeclaration(data, size);
    return err.AsInteger();
}

int set_matter_device_attestation_cert(unsigned char * data, unsigned int size)
{
    CHIP_ERROR err;
    err = Renes::SetDeviceAttestationCert(data, size);
    return err.AsInteger();
}

int set_matter_product_attestation_intermediate_cert(unsigned char * data, unsigned int size)
{
    CHIP_ERROR err;
    err = Renes::SetProductAttestationIntermediateCert(data, size);
    return err.AsInteger();
}

int set_matter_device_attestation_privkey(unsigned char * data, unsigned int size)
{
    CHIP_ERROR err;
    err = Renes::SetDeviceAttestationPrivKey(data, size);
    return err.AsInteger();
}

int set_matter_device_attestation_pubkey(unsigned char * data, unsigned int size)
{
    CHIP_ERROR err;
    err = Renes::SetDeviceAttestationPubKey(data, size);
    return err.AsInteger();
}

int set_matter_attribute_control(uint16_t endpoint, uint32_t cluster, uint32_t attributeID, uint8_t * data, uint8_t dataType)
{
    return static_cast<int>(emberAfWriteAttribute(endpoint, cluster, attributeID, data, dataType));
}

int get_matter_attribute_control(uint16_t endpoint, uint32_t cluster, uint32_t attributeID, uint8_t * data, uint16_t dataLen)
{
    return static_cast<int>(emberAfReadAttribute(endpoint, cluster, attributeID, data, dataLen));
}

void set_software_fault(const char * faultstring)
{
    TaskStatus_t xTaskDetails;
    TaskHandle_t task_handle     = xTaskGetCurrentTaskHandle();
    System::Clock::Timestamp now = System::SystemClock().GetMonotonicTimestamp();
    SoftwareDiagnostics::Events::SoftwareFault::Type softwareFault;
    char threadName[kMaxThreadNameLength + 1];

    EnabledEndpointsWithServerCluster enabledEndpoints(SoftwareDiagnostics::Id);
    VerifyOrReturn(enabledEndpoints.begin() != enabledEndpoints.end());

    vTaskGetInfo(task_handle, &xTaskDetails, pdFALSE, eInvalid);
    Platform::CopyString(threadName, xTaskDetails.pcTaskName);
    softwareFault.name.SetValue(CharSpan::fromCharString(threadName));
    softwareFault.id = xTaskDetails.xTaskNumber;

    if (faultstring == NULL)
    {
        char timeChar[80];
        sprintf(timeChar, "%05lu%05lu%05lu%05lu ms", (unsigned long) (now.count() / 1000000000000000),
                (unsigned long) (now.count() / 10000000000 % 100000), (unsigned long) (now.count() / 100000 % 100000),
                (unsigned long) (now.count() % 100000));
        softwareFault.faultRecording.SetValue(ByteSpan(Uint8::from_const_char(timeChar), strlen(timeChar)));
    }
    else
    {
        softwareFault.faultRecording.SetValue(ByteSpan(Uint8::from_const_char(faultstring), strlen(faultstring)));
    }
    SoftwareDiagnosticsServer::Instance().OnSoftwareFaultDetect(softwareFault);
}

void set_platform_shutdown(void)
{
    PlatformMgrImpl().Shutdown();
}

void set_led_init(void)
{
    // hw_gpio_set_pin_function(HW_GPIO_PORT_1, HW_GPIO_PIN_14,
    // HW_GPIO_MODE_OUTPUT, HW_GPIO_FUNC_GPIO);
}

void set_led_control(int port, int num, int on)
{
    if (on)
    {
        // hw_gpio_set_active((HW_GPIO_PORT)port, (HW_GPIO_PIN)num);
    }
    else
    {
        // hw_gpio_set_inactive((HW_GPIO_PORT)port, (HW_GPIO_PIN)num);
    }
}