/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#ifndef HW_SCE_MODULE_H
#define HW_SCE_MODULE_H

/* ================================================================================ */
/* ================              Peripheral memory map             ================ */
/* ================================================================================ */

#ifndef RSIP_BASE
 #define SCE_BASE    0x25030000UL
#else
 #define SCE_BASE    RSIP_BASE
#endif

#endif                                 // HW_SCE_MODULE_H
