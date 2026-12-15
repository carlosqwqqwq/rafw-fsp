/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#ifndef R_RSIP_ADDR_H
#define R_RSIP_ADDR_H

/***********************************************************************************************************************
 * Macro definitions
 **********************************************************************************************************************/
#ifndef RSIP_BASE
 #define RSIP_PRV_ADDR_BASE    (0x25030000UL)
#else
 #define RSIP_PRV_ADDR_BASE    RSIP_BASE
#endif
#define RSIP_PRV_ADDR_TYPE       (3U)
#define RSIP_PRV_HASH_IP_TYPE    (3U)
#define RSIP_PRV_ADDR_RSIP_E31B         (1U)
#endif                                 /* R_RSIP_ADDR_H */
