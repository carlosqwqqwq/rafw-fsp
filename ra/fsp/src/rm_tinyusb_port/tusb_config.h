/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#ifndef _TUSB_CONFIG_H_
#define _TUSB_CONFIG_H_

#if BSP_CFG_RTOS == 2
 #ifndef CFG_TUSB_OS
  #define CFG_TUSB_OS    OPT_OS_FREERTOS
 #endif
#endif

#if BSP_CFG_RTOS == 0
 #ifndef CFG_TUSB_OS
  #define CFG_TUSB_OS    OPT_OS_NONE
 #endif
#endif

#include "rm_tinyusb_port_cfg.h"
#include "cmsis_compiler.h"

/* ======================================================================
 * PHASE 1: Include class property files
 * These files set RM_TINYUSB_*_CLASS_INCLUDED and CFG_TUD_CDC_PORTS / CFG_TUD_HID_INTERFACES / CFG_TUD_MSC_INTERFACES to the configured counts.
 * ====================================================================== */
#if __has_include("fsp_cfg/tinyusb_cdc_class_cfg.h")
 #include "fsp_cfg/tinyusb_cdc_class_cfg.h"
#elif __has_include("tinyusb_cdc_class_cfg.h")
 #include "tinyusb_cdc_class_cfg.h"
#endif

#if __has_include("fsp_cfg/tinyusb_msc_class_cfg.h")
 #include "fsp_cfg/tinyusb_msc_class_cfg.h"
#elif __has_include("tinyusb_msc_class_cfg.h")
 #include "tinyusb_msc_class_cfg.h"
#endif

#if __has_include("fsp_cfg/tinyusb_dfu_class_cfg.h")
 #include "fsp_cfg/tinyusb_dfu_class_cfg.h"
#elif __has_include("tinyusb_dfu_class_cfg.h")
 #include "tinyusb_dfu_class_cfg.h"
#endif

#if __has_include("fsp_cfg/tinyusb_hid_class_cfg.h")
 #include "fsp_cfg/tinyusb_hid_class_cfg.h"
#elif __has_include("tinyusb_hid_class_cfg.h")
 #include "tinyusb_hid_class_cfg.h"
#endif

/* ======================================================================
 * PHASE 2: Detect class inclusion markers and set CFG_TUD_* to port/interface counts
 * Note: CFG_TUD_CDC, CFG_TUD_MSC, CFG_TUD_DFU must BE the port/interface counts
 * (0 = disabled, 1+ = number of ports/interfaces), not boolean flags.
 * ====================================================================== */

/* CDC Class: set CFG_TUD_CDC to port count (0 if not enabled) */
#ifdef RM_TINYUSB_CDC_CLASS_INCLUDED
 #ifndef CFG_TUD_CDC_PORTS
  #define CFG_TUD_CDC_PORTS    1
 #endif
 #undef  CFG_TUD_CDC
 #define CFG_TUD_CDC           CFG_TUD_CDC_PORTS
#else
 #define CFG_TUD_CDC           0
 #define CFG_TUD_CDC_PORTS     0
#endif

/* MSC Class: set CFG_TUD_MSC to interface count (0 if not enabled) */
#ifdef RM_TINYUSB_MSC_CLASS_INCLUDED
 #ifndef CFG_TUD_MSC_INTERFACES
  #define CFG_TUD_MSC_INTERFACES    1
 #endif
 #if CFG_TUD_MSC_INTERFACES > 1
  #error "rm_tinyusb_port supports 1 MSC interface. Use 1 interface with multiple LUNs."
 #endif
 #undef  CFG_TUD_MSC
 #define CFG_TUD_MSC               CFG_TUD_MSC_INTERFACES
#else
 #define CFG_TUD_MSC               0
 #define CFG_TUD_MSC_INTERFACES    0
#endif

/* DFU Class: set CFG_TUD_DFU to interface count (0 if not enabled, max 1) */
#ifdef RM_TINYUSB_DFU_CLASS_INCLUDED
 #define CFG_TUD_DFU               1
 #ifndef CFG_TUD_DFU_ALT_COUNT
  #define CFG_TUD_DFU_ALT_COUNT    2
 #endif
#else
 #define CFG_TUD_DFU               0
 #ifndef CFG_TUD_DFU_ALT_COUNT
  #define CFG_TUD_DFU_ALT_COUNT    2
 #endif
#endif

/* HID Class: set CFG_TUD_HID to interface count (0 if not enabled) */
#ifdef RM_TINYUSB_HID_CLASS_INCLUDED
 #ifndef CFG_TUD_HID_INTERFACES
  #define CFG_TUD_HID_INTERFACES    1
 #endif
 #undef  CFG_TUD_HID
 #define CFG_TUD_HID                CFG_TUD_HID_INTERFACES
#else
 #define CFG_TUD_HID                0
 #define CFG_TUD_HID_INTERFACES     0
#endif

/* ======================================================================
 * PHASE 3: CDC Configuration (if enabled)
 * ====================================================================== */
#if (CFG_TUD_CDC)
 #ifndef CFG_TUD_CDC_NOTIFY
  #define CFG_TUD_CDC_NOTIFY         1
 #endif

/* CDC FIFO sizes (RA6B1 is FS-only, 64-byte HW FIFOs) */
 #ifndef CFG_TUD_CDC_RX_BUFSIZE
  #define CFG_TUD_CDC_RX_BUFSIZE     64
 #endif
 #ifndef CFG_TUD_CDC_TX_BUFSIZE
  #define CFG_TUD_CDC_TX_BUFSIZE     64
 #endif
 #ifndef CFG_TUD_CDC_EP_BUFSIZE
  #define CFG_TUD_CDC_EP_BUFSIZE     64
 #endif

/* Auto-assign CDC endpoint addresses.
 * RA6B1 has EP1-4 TX (IN) and EP1-4 RX (OUT).
 * CDC N uses TX(2N-1) for notification, TX(2N)+RX(2N) for data.
 *   CDC 1: notify=EP1 IN (0x81), data_in=EP2 IN (0x82), data_out=EP2 OUT (0x02)
 *   CDC 2: notify=EP3 IN (0x83), data_in=EP4 IN (0x84), data_out=EP4 OUT (0x04)
 * With 2 CDC ports all 4 TX endpoints are used; MSC cannot be combined.
 */
 #define CFG_TUD_CDC_1_NOTIFY_EP     0x81
 #define CFG_TUD_CDC_1_IN_EP         0x82
 #define CFG_TUD_CDC_1_OUT_EP        0x02

 #if CFG_TUD_CDC_PORTS >= 2
  #define CFG_TUD_CDC_2_NOTIFY_EP    0x83
  #define CFG_TUD_CDC_2_IN_EP        0x84
  #define CFG_TUD_CDC_2_OUT_EP       0x04
 #endif

#endif                                 /* CFG_TUD_CDC */

/* ======================================================================
 * PHASE 4: MSC Configuration (if enabled)
 * ====================================================================== */
#if (CFG_TUD_MSC)

/* MSC endpoint buffer size (must match or exceed block size for ramdisk)
 * RA6B1 ramdisk uses 512-byte blocks; set buffer to match
 */
 #ifndef CFG_TUD_MSC_EP_BUFSIZE
  #define CFG_TUD_MSC_EP_BUFSIZE    512
 #endif

/* Auto-assign MSC endpoint addresses starting after CDC allocations.
 * CDC uses EP1-2 (1 CDC) or EP1-4 (2 CDC) for TX; MSC picks up what remains.
 * MSC N uses TX(base+N) IN and RX(base+N) OUT where base = 2*CFG_TUD_CDC_PORTS.
 *
 * With 0 CDC: MSC 1-4 use EP1-4 (TX 0x81-0x84, RX 0x01-0x04)
 * With 1 CDC: MSC 1-2 use EP3-4 (TX 0x83-0x84, RX 0x03-0x04)
 * With 2 CDC: no TX endpoints remain — MSC cannot be used
 */
 #if CFG_TUD_CDC_PORTS == 0
  #define CFG_TUD_MSC_1_IN_EP       0x81
  #define CFG_TUD_MSC_1_OUT_EP      0x01
  #define CFG_TUD_MSC_2_IN_EP       0x82
  #define CFG_TUD_MSC_2_OUT_EP      0x02
  #define CFG_TUD_MSC_3_IN_EP       0x83
  #define CFG_TUD_MSC_3_OUT_EP      0x03
  #define CFG_TUD_MSC_4_IN_EP       0x84
  #define CFG_TUD_MSC_4_OUT_EP      0x04
 #elif CFG_TUD_CDC_PORTS == 1
  #define CFG_TUD_MSC_1_IN_EP       0x83
  #define CFG_TUD_MSC_1_OUT_EP      0x03
  #define CFG_TUD_MSC_2_IN_EP       0x84
  #define CFG_TUD_MSC_2_OUT_EP      0x04
 #else
  #error "MSC cannot be used with 2 CDC ports: all TX endpoints are taken by CDC"
 #endif

#endif                                 /* CFG_TUD_MSC */

/* ======================================================================
 * PHASE 5: HID Configuration (if enabled)
 * ====================================================================== */
#if (CFG_TUD_HID)

/* HID endpoint FIFO buffer size (RA6B1 is FS-only, 64-byte HW FIFOs) */
 #ifndef CFG_TUD_HID_EP_BUFSIZE
  #define CFG_TUD_HID_EP_BUFSIZE          64
 #endif

 #ifndef CFG_TUD_HID_POLL_INTERVAL_MS
  #define CFG_TUD_HID_POLL_INTERVAL_MS    10
 #endif

 #ifndef CFG_TUD_HID_1_PROTOCOL
  #define CFG_TUD_HID_1_PROTOCOL          HID_ITF_PROTOCOL_NONE
 #endif

 #ifndef CFG_TUD_HID_1_OUT_EP_ENABLE
  #define CFG_TUD_HID_1_OUT_EP_ENABLE     0
 #endif

 #if CFG_TUD_HID_INTERFACES >= 2
  #ifndef CFG_TUD_HID_2_PROTOCOL
   #define CFG_TUD_HID_2_PROTOCOL         HID_ITF_PROTOCOL_NONE
  #endif
  #ifndef CFG_TUD_HID_2_OUT_EP_ENABLE
   #define CFG_TUD_HID_2_OUT_EP_ENABLE    0
  #endif
 #endif

/* Auto-assign HID endpoint addresses starting after CDC and MSC allocations.
 * r_usb_device_w has 4 non-control endpoint slots (EP1-EP4), shared by all classes.
 * HID N uses EP(base+N-1) where base = 2*CFG_TUD_CDC_PORTS + CFG_TUD_MSC_INTERFACES + 1.
 * IN  endpoint = 0x80 | ep_num
 * OUT endpoint = ep_num (same slot, opposite direction)
 */
 #define CFG_TUD_HID_EP_BASE              (2U * CFG_TUD_CDC_PORTS + CFG_TUD_MSC_INTERFACES + 1U)

 #define CFG_TUD_HID_1_EP_IN              (0x80U | (CFG_TUD_HID_EP_BASE + 0U))
 #define CFG_TUD_HID_1_EP_OUT             (CFG_TUD_HID_EP_BASE + 0U)

 #if CFG_TUD_HID_INTERFACES >= 2
  #define CFG_TUD_HID_2_EP_IN             (0x80U | (CFG_TUD_HID_EP_BASE + 1U))
  #define CFG_TUD_HID_2_EP_OUT            (CFG_TUD_HID_EP_BASE + 1U)
 #endif

#endif                                 /* CFG_TUD_HID */

/* ======================================================================
 * PHASE 6: DFU Configuration (if enabled)
 * ====================================================================== */
#if (CFG_TUD_DFU)

/* RA6B1 is Full-Speed only; endpoint FIFOs are 64 bytes */
 #ifndef CFG_TUD_DFU_XFER_BUFSIZE
  #define CFG_TUD_DFU_XFER_BUFSIZE    64
 #endif

#endif                                 /* CFG_TUD_DFU */

/* ======================================================================
 * Compile-time endpoint budget guard (unconditional — applies to all class combinations)
 * r_usb_device_w provides 4 non-control endpoint slots (EP1–EP4).
 * Endpoint usage: 2 per CDC port + 1 per MSC interface + 1 per HID interface.
 * DFU uses only EP0 and does not consume a slot.
 * ====================================================================== */
#if ((2U * CFG_TUD_CDC_PORTS) + CFG_TUD_MSC_INTERFACES + CFG_TUD_HID_INTERFACES) > 4U
 #error \
    "rm_tinyusb_port: too many USB class endpoints for RA6B1. The USB controller has 4 non-control endpoint slots (EP1-EP4). Current usage: 2xCDC_PORTS + MSC_INTERFACES + HID_INTERFACES exceeds 4."
#endif

/* ======================================================================
 * PHASE 7: Standard TinyUSB Configuration
 * ====================================================================== */

// RHPort number used for device can be defined by board.mk, default to port 0
#ifndef BOARD_TUD_RHPORT
 #define BOARD_TUD_RHPORT       0
#endif

// RHPort max operational speed can defined by board.mk
#ifndef BOARD_TUD_MAX_SPEED
 #define BOARD_TUD_MAX_SPEED    OPT_MODE_DEFAULT_SPEED
#endif

// defined by compiler flags for flexibility
#ifndef CFG_TUSB_MCU
 #error CFG_TUSB_MCU must be defined
#endif

#ifndef CFG_TUSB_DEBUG
 #define CFG_TUSB_DEBUG      0
#endif

// Enable Device stack
#define CFG_TUD_ENABLED      1

// Default is max speed that hardware controller could support with on-chip PHY
#define CFG_TUD_MAX_SPEED    BOARD_TUD_MAX_SPEED

/* USB DMA on some MCUs can only access a specific SRAM region with restriction on alignment.
 * Tinyusb use follows macros to declare transferring memory so that they can be put
 * into those specific section.
 */
#ifndef CFG_TUSB_MEM_SECTION
 #define CFG_TUSB_MEM_SECTION
#endif

#ifndef CFG_TUSB_MEM_ALIGN
 #define CFG_TUSB_MEM_ALIGN        __ALIGNED(4)
#endif

// Device Configuration
#ifndef CFG_TUD_ENDPOINT0_SIZE
 #define CFG_TUD_ENDPOINT0_SIZE    64
#endif

#endif
