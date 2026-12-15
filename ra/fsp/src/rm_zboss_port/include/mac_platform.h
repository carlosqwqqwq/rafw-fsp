/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/* PURPOSE: MAC platform definitions Renesas RA Family.
 */

#ifndef MAC_PLATFORM_H
#define MAC_PLATFORM_H

/*
 * That file created from the platforms-dependent part of zb_mac.h.
 * Now zb_mac.h if free from platform-dependent stuff.
 * From the other hand, want to keep platform-specific .h files, like mac_ra.h,
 * the same to simplify merging with all-in-one ZBOSS.
 * So zb_mac.h includes platform-dependent zb_mac.h which includes platform-dependent mac_ra.h
 * And ha some definitions which were under platform ifdef in zb_mac.h
 */

#include "mac_ra.h"

/**
 * Tail size for mac packet
 */
#define ZB_TAIL_SIZE_FOR_RECEIVED_MAC_FRAME    (ZB_MAC_EXTRA_DATA_SIZE) /* 2 */

/**
 * Definitions for extra information size in RX fifo packet. Packet format:
 * 1 byte packet length + N bytes of RX fifo data + M bytes of extra information
 * (LQI, RSSI, at some platforms Frame timer, Superframe counter etc)
 */
#define ZB_MAC_PACKET_LENGTH_SIZE              (1)
#define ZB_MAC_EXTRA_DATA_SIZE                 (2)                      /* rssi & lqi - see ns_pkt_trailer_t */

#endif /* MAC_PLATFORM_H */
