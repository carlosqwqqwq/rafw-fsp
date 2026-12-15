/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#include "tusb.h"
#include "usbd.h"
#include "dfu.h"
#include "usb_support.h"

/* A combination of interfaces must have a unique product id, since PC will save device driver after the first plug.
 * Same VID/PID with different interface e.g MSC (first), then CDC (later) will possibly cause system error on PC.
 *
 * Auto ProductID layout's Bitmap:
 *   [MSB]  DFU | CDC2 | VENDOR | MIDI | HID | MSC | CDC  [LSB]
 *
 * Bit 5 (CDC2) differentiates 1-CDC from 2-CDC configurations so that Windows
 * does not reuse a cached 1-CDC driver binding when the device switches to 2 CDC,
 * which would suppress the second COM port.
 * Bit 6 (DFU) differentiates DFU-present configurations so that Windows does not
 * reuse a cached non-DFU driver binding when DFU is added.
 */
#define PID_MAP(itf, n)    ((CFG_TUD_ ## itf) ? (1 << (n)) : 0)
#define USB_PID                         (0x4000 |                                      \
                                         PID_MAP(CDC, 0) |                             \
                                         PID_MAP(MSC, 1) | PID_MAP(HID, 2) |           \
                                         PID_MAP(MIDI, 3) | PID_MAP(VENDOR, 4) |       \
                                         ((CFG_TUD_CDC_PORTS >= 2) ? (1U << 5) : 0U) | \
                                         (CFG_TUD_DFU ? (1U << 6) : 0U))

/* Default descriptor values; can be overridden by generated fsp_cfg headers. */
#ifndef CFG_TUD_USB_VID
 #define CFG_TUD_USB_VID                0xCafe
#endif

#ifndef CFG_TUD_USB_PID
 #define CFG_TUD_USB_PID                USB_PID
#endif

#ifndef CFG_TUD_USB_BCD_DEVICE
 #define CFG_TUD_USB_BCD_DEVICE         0x0100
#endif

#ifndef CFG_TUD_CONFIG_ATTRIBUTES
 #define CFG_TUD_CONFIG_ATTRIBUTES      0x00
#endif

#ifndef CFG_TUD_CONFIG_MAX_POWER_MA
 #define CFG_TUD_CONFIG_MAX_POWER_MA    100
#endif

#ifndef CFG_TUD_STR_MANUFACTURER
 #define CFG_TUD_STR_MANUFACTURER       "TinyUSB"
#endif

#ifndef CFG_TUD_STR_PRODUCT
 #define CFG_TUD_STR_PRODUCT            "TinyUSB Device"
#endif

#ifndef CFG_TUD_CDC_1_STR
 #define CFG_TUD_CDC_1_STR              "TinyUSB CDC 1"
#endif

#ifndef CFG_TUD_CDC_2_STR
 #define CFG_TUD_CDC_2_STR              "TinyUSB CDC 2"
#endif

#ifndef CFG_TUD_MSC_1_STR
 #define CFG_TUD_MSC_1_STR              "TinyUSB MSC 1"
#endif

#ifndef CFG_TUD_MSC_2_STR
 #define CFG_TUD_MSC_2_STR              "TinyUSB MSC 2"
#endif

#ifndef CFG_TUD_MSC_3_STR
 #define CFG_TUD_MSC_3_STR              "TinyUSB MSC 3"
#endif

#ifndef CFG_TUD_MSC_4_STR
 #define CFG_TUD_MSC_4_STR              "TinyUSB MSC 4"
#endif

#ifndef CFG_TUD_HID_1_STR
 #define CFG_TUD_HID_1_STR              "TinyUSB HID 1"
#endif

#ifndef CFG_TUD_HID_2_STR
 #define CFG_TUD_HID_2_STR              "TinyUSB HID 2"
#endif

#ifndef CFG_TUD_DFU_ALT_0_STR
 #define CFG_TUD_DFU_ALT_0_STR          "FLASH"
#endif

#ifndef CFG_TUD_DFU_ALT_1_STR
 #define CFG_TUD_DFU_ALT_1_STR          "EEPROM"
#endif

#ifndef CFG_TUD_DFU_ALT_2_STR
 #define CFG_TUD_DFU_ALT_2_STR          "ALT2"
#endif

#ifndef CFG_TUD_DFU_ALT_3_STR
 #define CFG_TUD_DFU_ALT_3_STR          "ALT3"
#endif

// --------------------------------------------------------------------+
// Device Descriptors
// --------------------------------------------------------------------+
static const tusb_desc_device_t desc_device =
{
    .bLength         = sizeof(tusb_desc_device_t),
    .bDescriptorType = TUSB_DESC_DEVICE,

    /* Advertise BOS (USB 2.01) only when DFU is present. DFU relies on MS OS 2.0 /
     * WinUSB so it needs the host to read the BOS descriptor. For CDC/MSC/HID the
     * standard class-based driver selection works with bcdUSB=0x0200; raising it to
     * 0x0201 would cause Windows to read the BOS and see the device-level WINUSB
     * Compatible ID, which under usbccgp.sys is ignored but adds unnecessary traffic.
     * For MSC-only (bDeviceClass=0x00, no usbccgp.sys), bcdUSB=0x0201 would cause
     * Windows to load winusb.sys instead of usbstor.sys — so keep it at 0x0200. */
#if CFG_TUD_DFU
    .bcdUSB             = 0x0201,
#else
    .bcdUSB             = 0x0200,
#endif

#if CFG_TUD_CDC

    // Use Interface Association Descriptor (IAD) for CDC
    // As required by USB Specs IAD's subclass must be common class (2) and protocol must be IAD (1)
    .bDeviceClass    = TUSB_CLASS_MISC,
    .bDeviceSubClass = MISC_SUBCLASS_COMMON,
    .bDeviceProtocol = MISC_PROTOCOL_IAD,
#else
    .bDeviceClass    = 0x00,
    .bDeviceSubClass = 0x00,
    .bDeviceProtocol = 0x00,
#endif

    .bMaxPacketSize0    = CFG_TUD_ENDPOINT0_SIZE,

    .idVendor  = CFG_TUD_USB_VID,
    .idProduct = CFG_TUD_USB_PID,
    .bcdDevice = CFG_TUD_USB_BCD_DEVICE,

    .iManufacturer = 0x01,
    .iProduct      = 0x02,
    .iSerialNumber = 0x03,

    .bNumConfigurations = 0x01
};

// Invoked when received GET DEVICE DESCRIPTOR
// Application return pointer to descriptor
const uint8_t * tud_descriptor_device_cb (void) {
    return (const uint8_t *) &desc_device;
}

// --------------------------------------------------------------------+
// Configuration Descriptor
// --------------------------------------------------------------------+

// Number of Alternate Interface (each for 1 flash partition)
#define ALT_COUNT    CFG_TUD_DFU_ALT_COUNT

/* ========================================================================
 * INTERFACE ENUMERATION
 * Dynamically assign interface numbers based on what's configured
 * ======================================================================== */

enum
{
#if CFG_TUD_CDC

    /* CDC 1 interfaces (control + data) */
    ITF_NUM_CDC_1,
    ITF_NUM_CDC_DATA_1,
 #if CFG_TUD_CDC_PORTS >= 2

    /* CDC 2 interfaces (control + data) */
    ITF_NUM_CDC_2,
    ITF_NUM_CDC_DATA_2,
 #endif
#endif

#if CFG_TUD_MSC
    ITF_NUM_MSC_1,
#endif

#if CFG_TUD_HID
 #if CFG_TUD_HID_INTERFACES >= 1
    ITF_NUM_HID_1,
 #endif
 #if CFG_TUD_HID_INTERFACES >= 2
    ITF_NUM_HID_2,
 #endif
#endif

#if CFG_TUD_DFU
    ITF_NUM_DFU_MODE,
#endif

    ITF_NUM_TOTAL
};

/* ========================================================================
 * CONFIGURATION DESCRIPTOR LENGTH CALCULATION
 * Sum the lengths of all configured descriptors
 * ======================================================================== */

#define CDC_1_DESC_LEN         TUD_CDC_DESC_LEN
#if CFG_TUD_CDC_PORTS >= 2
 #define CDC_2_DESC_LEN        TUD_CDC_DESC_LEN
#else
 #define CDC_2_DESC_LEN        0
#endif

#define MSC_1_DESC_LEN         (CFG_TUD_MSC ? TUD_MSC_DESC_LEN : 0)

#define DFU_DESC_LEN           (CFG_TUD_DFU ? TUD_DFU_DESC_LEN(ALT_COUNT) : 0)

#if CFG_TUD_CDC
 #define CDC_TOTAL_DESC_LEN    (CDC_1_DESC_LEN + CDC_2_DESC_LEN)
#else
 #define CDC_TOTAL_DESC_LEN    0
#endif

#if CFG_TUD_MSC
 #define MSC_TOTAL_DESC_LEN    (MSC_1_DESC_LEN)
#else
 #define MSC_TOTAL_DESC_LEN    0
#endif

/* HID descriptor lengths, conditioned on OUT endpoint per instance */
#if CFG_TUD_HID >= 1
 #if CFG_TUD_HID_1_OUT_EP_ENABLE
  #define HID_1_DESC_LEN    TUD_HID_INOUT_DESC_LEN
 #else
  #define HID_1_DESC_LEN    TUD_HID_DESC_LEN
 #endif
#else
 #define HID_1_DESC_LEN     0
#endif

#if CFG_TUD_HID >= 2
 #if CFG_TUD_HID_2_OUT_EP_ENABLE
  #define HID_2_DESC_LEN    TUD_HID_INOUT_DESC_LEN
 #else
  #define HID_2_DESC_LEN    TUD_HID_DESC_LEN
 #endif
#else
 #define HID_2_DESC_LEN     0
#endif

#if CFG_TUD_HID

/* Compute report descriptor lengths at compile time via helper arrays.
 * These resolve to sizeof(TUD_HID_REPORT_DESC_MOUSE()) which is always accurate.
 * User overrides CFG_TUD_HID_x_REPORT_DESC_LEN to match a custom report descriptor. */
static const uint8_t _hid_1_report_size_helper[] = {CFG_TUD_HID_1_REPORT_DESC_DEFAULT};
 #ifndef CFG_TUD_HID_1_REPORT_DESC_LEN
  #define CFG_TUD_HID_1_REPORT_DESC_LEN     ((uint16_t) sizeof(_hid_1_report_size_helper))
 #endif
 #if CFG_TUD_HID_INTERFACES >= 2
static const uint8_t _hid_2_report_size_helper[] = {CFG_TUD_HID_2_REPORT_DESC_DEFAULT};
  #ifndef CFG_TUD_HID_2_REPORT_DESC_LEN
   #define CFG_TUD_HID_2_REPORT_DESC_LEN    ((uint16_t) sizeof(_hid_2_report_size_helper))
  #endif
 #endif
 #define HID_TOTAL_DESC_LEN                 (HID_1_DESC_LEN + HID_2_DESC_LEN)
#else
 #define HID_TOTAL_DESC_LEN                 0
#endif

#define CONFIG_TOTAL_LEN                    (TUD_CONFIG_DESC_LEN + CDC_TOTAL_DESC_LEN + MSC_TOTAL_DESC_LEN + \
                                             HID_TOTAL_DESC_LEN + DFU_DESC_LEN)

/* ========================================================================
 * STRING INDICES
 * Keep class/interface strings in class modules and device strings in core.
 * ======================================================================== */

#define STRID_FIRST_CLASS                   4

#if CFG_TUD_CDC
 #define STRID_CDC_1                        STRID_FIRST_CLASS
 #if CFG_TUD_CDC_PORTS >= 2
  #define STRID_CDC_2                       (STRID_CDC_1 + 1)
  #define STRID_AFTER_CDC                   (STRID_CDC_2 + 1)
 #else
  #define STRID_AFTER_CDC                   (STRID_CDC_1 + 1)
 #endif
#else
 #define STRID_AFTER_CDC                    STRID_FIRST_CLASS
#endif

#if CFG_TUD_MSC
 #define STRID_MSC_1                        STRID_AFTER_CDC
 #define STRID_AFTER_MSC                    (STRID_MSC_1 + 1)
#else
 #define STRID_AFTER_MSC                    STRID_AFTER_CDC
#endif

#if CFG_TUD_HID
 #define STRID_HID_1                        STRID_AFTER_MSC
 #if CFG_TUD_HID_INTERFACES >= 2
  #define STRID_HID_2                       (STRID_HID_1 + 1)
  #define STRID_AFTER_HID                   (STRID_HID_2 + 1)
 #else
  #define STRID_AFTER_HID                   (STRID_HID_1 + 1)
 #endif
#else
 #define STRID_AFTER_HID                    STRID_AFTER_MSC
#endif

#if CFG_TUD_DFU
 #define STRID_DFU_START                    STRID_AFTER_HID
#endif

#define FUNC_ATTRS                          (DFU_ATTR_CAN_UPLOAD | DFU_ATTR_CAN_DOWNLOAD | \
                                             DFU_ATTR_MANIFESTATION_TOLERANT)

uint8_t const desc_configuration[] =
{
    // Config number, interface count, string index, total length, attribute, power in mA
    TUD_CONFIG_DESCRIPTOR(1,
                          ITF_NUM_TOTAL,
                          0,
                          CONFIG_TOTAL_LEN,
                          CFG_TUD_CONFIG_ATTRIBUTES,
                          CFG_TUD_CONFIG_MAX_POWER_MA),

/* ========================================================================
 * CDC CLASS DESCRIPTORS (if configured)
 * ======================================================================== */
#if CFG_TUD_CDC

    // CDC 1: Interface number, string index, EP notification address and size, EP data address (out, in) and size.
    TUD_CDC_DESCRIPTOR(ITF_NUM_CDC_1,
                       STRID_CDC_1,
                       CFG_TUD_CDC_1_NOTIFY_EP,
                       8,
                       CFG_TUD_CDC_1_OUT_EP,
                       CFG_TUD_CDC_1_IN_EP,
                       64),

 #if CFG_TUD_CDC_PORTS >= 2

    // CDC 2: Interface number, string index, EP notification address and size, EP data address (out, in) and size.
    TUD_CDC_DESCRIPTOR(ITF_NUM_CDC_2,
                       STRID_CDC_2,
                       CFG_TUD_CDC_2_NOTIFY_EP,
                       8,
                       CFG_TUD_CDC_2_OUT_EP,
                       CFG_TUD_CDC_2_IN_EP,
                       64),
 #endif
#endif                                 /* CFG_TUD_CDC */

/* ========================================================================
 * MSC CLASS DESCRIPTORS (if configured)
 * ======================================================================== */
#if CFG_TUD_MSC

    // MSC 1: Interface number, string index, EP Out, EP In, EP Size
    TUD_MSC_DESCRIPTOR(ITF_NUM_MSC_1,
                       STRID_MSC_1,
                       CFG_TUD_MSC_1_OUT_EP,
                       CFG_TUD_MSC_1_IN_EP,
                       64),
#endif                                 /* CFG_TUD_MSC */

/* ========================================================================
 * HID CLASS DESCRIPTORS (if configured)
 * ======================================================================== */
#if CFG_TUD_HID
 #if CFG_TUD_HID_INTERFACES >= 1
  #if CFG_TUD_HID_1_OUT_EP_ENABLE

    // HID 1 IN+OUT: Interface, string, protocol, report desc len, EP OUT, EP IN, size, poll interval
    TUD_HID_INOUT_DESCRIPTOR(ITF_NUM_HID_1,
                             STRID_HID_1,
                             CFG_TUD_HID_1_PROTOCOL,
                             CFG_TUD_HID_1_REPORT_DESC_LEN,
                             CFG_TUD_HID_1_EP_OUT,
                             CFG_TUD_HID_1_EP_IN,
                             CFG_TUD_HID_EP_BUFSIZE,
                             CFG_TUD_HID_POLL_INTERVAL_MS),
  #else

    // HID 1 IN only: Interface, string, protocol, report desc len, EP IN, size, poll interval
    TUD_HID_DESCRIPTOR(ITF_NUM_HID_1,
                       STRID_HID_1,
                       CFG_TUD_HID_1_PROTOCOL,
                       CFG_TUD_HID_1_REPORT_DESC_LEN,
                       CFG_TUD_HID_1_EP_IN,
                       CFG_TUD_HID_EP_BUFSIZE,
                       CFG_TUD_HID_POLL_INTERVAL_MS),
  #endif
 #endif

 #if CFG_TUD_HID_INTERFACES >= 2
  #if CFG_TUD_HID_2_OUT_EP_ENABLE

    // HID 2 IN+OUT: Interface, string, protocol, report desc len, EP OUT, EP IN, size, poll interval
    TUD_HID_INOUT_DESCRIPTOR(ITF_NUM_HID_2,
                             STRID_HID_2,
                             CFG_TUD_HID_2_PROTOCOL,
                             CFG_TUD_HID_2_REPORT_DESC_LEN,
                             CFG_TUD_HID_2_EP_OUT,
                             CFG_TUD_HID_2_EP_IN,
                             CFG_TUD_HID_EP_BUFSIZE,
                             CFG_TUD_HID_POLL_INTERVAL_MS),
  #else

    // HID 2 IN only: Interface, string, protocol, report desc len, EP IN, size, poll interval
    TUD_HID_DESCRIPTOR(ITF_NUM_HID_2,
                       STRID_HID_2,
                       CFG_TUD_HID_2_PROTOCOL,
                       CFG_TUD_HID_2_REPORT_DESC_LEN,
                       CFG_TUD_HID_2_EP_IN,
                       CFG_TUD_HID_EP_BUFSIZE,
                       CFG_TUD_HID_POLL_INTERVAL_MS),
  #endif
 #endif
#endif                                 /* CFG_TUD_HID */

/* ========================================================================
 * DFU CLASS DESCRIPTORS (if configured)
 * ======================================================================== */
#if CFG_TUD_DFU

    // Interface number, Alternate count, starting string index, attributes, detach timeout, transfer size
    TUD_DFU_DESCRIPTOR(ITF_NUM_DFU_MODE,
                       ALT_COUNT,
                       STRID_DFU_START,
                       FUNC_ATTRS,
                       1000,
                       CFG_TUD_DFU_XFER_BUFSIZE),
#endif                                 /* CFG_TUD_DFU */
};

TU_VERIFY_STATIC(sizeof(desc_configuration) == CONFIG_TOTAL_LEN, "Incorrect config descriptor size");

// Invoked when received GET CONFIGURATION DESCRIPTOR
// Application return pointer to descriptor
// Descriptor contents must exist long enough for transfer to complete
const uint8_t * tud_descriptor_configuration_cb (uint8_t index) {
    (void) index;                      // for multiple configurations
    return desc_configuration;
}

// --------------------------------------------------------------------+
// BOS Descriptor
// --------------------------------------------------------------------+

/* Microsoft OS 2.0 registry property descriptor
 * Per MS requirements https://msdn.microsoft.com/en-us/library/windows/hardware/hh450799(v=vs.85).aspx
 * device should create DeviceInterfaceGUIDs. It can be done by driver and
 * in case of real PnP solution device should expose MS "Microsoft OS 2.0
 * registry property descriptor". Such descriptor can insert any record
 * into Windows registry per device/configuration/interface. In our case it
 * will insert "DeviceInterfaceGUIDs" multistring property.
 * GUID is freshly generated and should be OK to use.
 * https://developers.google.com/web/fundamentals/native-hardware/build-for-webusb/
 * (Section Microsoft OS compatibility descriptors)
 */

#define BOS_TOTAL_LEN                (TUD_BOS_DESC_LEN + TUD_BOS_MICROSOFT_OS_DESC_LEN)
#define VENDOR_REQUEST_MICROSOFT     1

/* Registry property section is always 132 bytes regardless of subset structure. */
#define MS_OS_20_REG_PROP_LEN        0x84U

/* When DFU is used alongside other classes, Windows loads usbccgp.sys for the
 * composite device (bDeviceClass=0xEF/IAD). Under usbccgp.sys, a device-level
 * Compatible ID is not propagated to individual interfaces. MS OS 2.0
 * Configuration + Function subset headers are required so Windows loads WinUSB
 * specifically for the DFU interface. When DFU is the only class, a device-level
 * Compatible ID applies directly. */
#if CFG_TUD_DFU && (CFG_TUD_CDC || CFG_TUD_MSC || CFG_TUD_HID)
 #define MS_OS_20_USES_SUBSETS       1U
 #define MS_OS_20_FUNC_SUBSET_LEN    (0x08U + 0x14U + MS_OS_20_REG_PROP_LEN) /* 160 = 0xA0 */
 #define MS_OS_20_CONF_SUBSET_LEN    (0x08U + MS_OS_20_FUNC_SUBSET_LEN)      /* 168 = 0xA8 */
 #define MS_OS_20_DESC_LEN           (0x0AU + MS_OS_20_CONF_SUBSET_LEN)      /* 178 = 0xB2 */
#else
 #define MS_OS_20_USES_SUBSETS       0U
 #define MS_OS_20_DESC_LEN           (0x0AU + 0x14U + MS_OS_20_REG_PROP_LEN) /* 162 = 0xA2 */
#endif

// BOS Descriptor is required for webUSB
const uint8_t desc_bos[] =
{
    // total length, number of device caps
    TUD_BOS_DESCRIPTOR(BOS_TOTAL_LEN,              1),

    // Microsoft OS 2.0 descriptor
    TUD_BOS_MS_OS_20_DESCRIPTOR(MS_OS_20_DESC_LEN, 1)
};

const uint8_t * tud_descriptor_bos_cb (void) {
    return desc_bos;
}

const uint8_t desc_ms_os_20[] =
{
    // Set header: length, type, windows version, total length
    U16_TO_U8S_LE(0x000A),                   U16_TO_U8S_LE(MS_OS_20_SET_HEADER_DESCRIPTOR),
    U32_TO_U8S_LE(0x06030000),
    U16_TO_U8S_LE(MS_OS_20_DESC_LEN),

#if MS_OS_20_USES_SUBSETS

    // MS OS 2.0 configuration subset header: scope to configuration index 0
    U16_TO_U8S_LE(0x0008),                   U16_TO_U8S_LE(MS_OS_20_SUBSET_HEADER_CONFIGURATION),
    0x00,                                    0x00,
    U16_TO_U8S_LE(MS_OS_20_CONF_SUBSET_LEN),

    // MS OS 2.0 function subset header: load WinUSB for the DFU interface only
    U16_TO_U8S_LE(0x0008),                   U16_TO_U8S_LE(MS_OS_20_SUBSET_HEADER_FUNCTION),
    (uint8_t) ITF_NUM_DFU_MODE,              0x00,
    U16_TO_U8S_LE(MS_OS_20_FUNC_SUBSET_LEN),
#endif

    // MS OS 2.0 Compatible ID descriptor: length, type, compatible ID, sub compatible ID
    U16_TO_U8S_LE(0x0014),                   U16_TO_U8S_LE(MS_OS_20_FEATURE_COMPATBLE_ID),
    'W',
    'I',                                     'N',
    'U',                                     'S',
    'B',                                     0x00,
    0x00,                                    0x00,
    0x00,                                    0x00,
    0x00,
    0x00,                                    0x00,
    0x00,                                    0x00,                  // sub-compatible

    // MS OS 2.0 Registry property descriptor: length, type
    U16_TO_U8S_LE(MS_OS_20_REG_PROP_LEN),    U16_TO_U8S_LE(MS_OS_20_FEATURE_REG_PROPERTY),
    U16_TO_U8S_LE(0x0007),                   U16_TO_U8S_LE(0x002A), // wPropertyDataType, wPropertyNameLength and PropertyName "DeviceInterfaceGUIDs\0" in UTF-16
    'D',                                     0x00,
    'e',
    0x00,                                    'v',
    0x00,                                    'i',
    0x00,                                    'c',
    0x00,                                    'e',
    0x00,                                    'I',
    0x00,                                    'n',
    0x00,                                    't',
    0x00,                                    'e',
    0x00,
    'r',                                     0x00,
    'f',
    0x00,                                    'a',
    0x00,                                    'c',
    0x00,                                    'e',
    0x00,                                    'G',
    0x00,                                    'U',
    0x00,                                    'I',
    0x00,                                    'D',
    0x00,                                    's',
    0x00,                                    0x00,
    0x00,
    U16_TO_U8S_LE(0x0050),             // wPropertyDataLength
    // bPropertyData: {3E7E0711-DF3B-4158-A32F-E5951B2AB9A1}.
    '{',                                     0x00,
    '3',
    0x00,                                    'E',
    0x00,                                    '7',
    0x00,                                    'E',
    0x00,                                    '0',
    0x00,                                    '7',
    0x00,                                    '1',
    0x00,                                    '1',
    0x00,                                    '-',
    0x00,
    'D',                                     0x00,
    'F',
    0x00,                                    '3',
    0x00,                                    'B',
    0x00,                                    '-',
    0x00,                                    '4',
    0x00,                                    '1',
    0x00,                                    '5',
    0x00,                                    '8',
    0x00,                                    '-',
    0x00,
    'A',                                     0x00,
    '3',
    0x00,                                    '2',
    0x00,                                    'F',
    0x00,                                    '-',
    0x00,                                    'E',
    0x00,                                    '5',
    0x00,                                    '9',
    0x00,                                    '5',
    0x00,                                    '1',
    0x00,
    'B',                                     0x00,
    '2',
    0x00,                                    'A',
    0x00,                                    'B',
    0x00,                                    '9',
    0x00,                                    'A',
    0x00,                                    '1',
    0x00,                                    '}',
    0x00,                                    0x00,
    0x00,                                    0x00,
    0x00
};

TU_VERIFY_STATIC(sizeof(desc_ms_os_20) == MS_OS_20_DESC_LEN, "Incorrect size");

// Invoked when a control transfer occurred on an interface of this class
// Driver response accordingly to the request and the transfer stage (setup/data/ack)
// return false to stall control endpoint (e.g unsupported request)
bool tud_vendor_control_xfer_cb (uint8_t rhport, uint8_t stage, const tusb_control_request_t * request) {
    // nothing to with DATA & ACK stage
    if (stage != CONTROL_STAGE_SETUP)
    {
        return true;
    }

    if (request->bmRequestType_bit.type == TUSB_REQ_TYPE_VENDOR)
    {
        if (request->bRequest == VENDOR_REQUEST_MICROSOFT)
        {
            if (request->wIndex == 7)
            {
                return tud_control_xfer(rhport, request, (void *) (uintptr_t) desc_ms_os_20, MS_OS_20_DESC_LEN);
            }
            else
            {
                return false;
            }
        }
    }

    // stall unknown request
    return false;
}

// --------------------------------------------------------------------+
// String Descriptors
// --------------------------------------------------------------------+

// String Descriptor Index
enum
{
    STRID_LANGID = 0,
    STRID_MANUFACTURER,
    STRID_PRODUCT,
    STRID_SERIAL,
};

// array of pointer to string descriptors
static const char * string_desc_arr[] =
{
    [STRID_LANGID]       = (const char[]) { 0x09, 0x04}, // English (0x0409)
    [STRID_MANUFACTURER] = CFG_TUD_STR_MANUFACTURER,
    [STRID_PRODUCT]      = CFG_TUD_STR_PRODUCT,
    [STRID_SERIAL]       = NULL,
#if CFG_TUD_CDC
    [STRID_CDC_1] = CFG_TUD_CDC_1_STR,
 #if CFG_TUD_CDC_PORTS >= 2
    [STRID_CDC_2] = CFG_TUD_CDC_2_STR,
 #endif
#endif
#if CFG_TUD_MSC
    [STRID_MSC_1] = CFG_TUD_MSC_1_STR,
#endif
#if CFG_TUD_HID
    [STRID_HID_1] = CFG_TUD_HID_1_STR,
 #if CFG_TUD_HID_INTERFACES >= 2
    [STRID_HID_2] = CFG_TUD_HID_2_STR,
 #endif
#endif
#if CFG_TUD_DFU
    [STRID_DFU_START] = CFG_TUD_DFU_ALT_0_STR,
 #if CFG_TUD_DFU_ALT_COUNT >= 2
    [STRID_DFU_START + 1] = CFG_TUD_DFU_ALT_1_STR,
 #endif
 #if CFG_TUD_DFU_ALT_COUNT >= 3
    [STRID_DFU_START + 2] = CFG_TUD_DFU_ALT_2_STR,
 #endif
 #if CFG_TUD_DFU_ALT_COUNT >= 4
    [STRID_DFU_START + 3] = CFG_TUD_DFU_ALT_3_STR,
 #endif
#endif
};

static uint16_t _desc_str[32 + 1];

// Invoked when received GET STRING DESCRIPTOR request
// Application return pointer to descriptor, whose contents must exist long enough for transfer to complete
const uint16_t * tud_descriptor_string_cb (uint8_t index, uint16_t langid) {
    (void) langid;
    size_t chr_count;

    switch (index)
    {
        case STRID_LANGID:
        {
            memcpy(&_desc_str[1], string_desc_arr[0], 2);
            chr_count = 1;
            break;
        }

        case STRID_SERIAL:
        {
            chr_count = ext_usb_get_serial_str(_desc_str + 1, 32);
            break;
        }

        default:
        {
            // Note: the 0xEE index string is a Microsoft OS 1.0 Descriptors.
            // https://docs.microsoft.com/en-us/windows-hardware/drivers/usbcon/microsoft-defined-usb-descriptors

            if (!(index < sizeof(string_desc_arr) / sizeof(string_desc_arr[0])))
            {
                return NULL;
            }

            const char * str = string_desc_arr[index];

            // Cap at max char
            chr_count = strlen(str);
            const size_t max_count = sizeof(_desc_str) / sizeof(_desc_str[0]) - 1; // -1 for string type
            if (chr_count > max_count)
            {
                chr_count = max_count;
            }

            // Convert ASCII string into UTF-16
            for (size_t i = 0; i < chr_count; i++)
            {
                _desc_str[1 + i] = str[i];
            }

            break;
        }
    }

    // first byte is length (including header), second byte is string type
    _desc_str[0] = (uint16_t) ((TUSB_DESC_STRING << 8) | (2 * chr_count + 2));

    return _desc_str;
}
