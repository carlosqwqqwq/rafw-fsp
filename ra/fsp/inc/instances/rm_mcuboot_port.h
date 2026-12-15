/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#include "bootutil/image.h"
#include "bootutil/bootutil.h"

#ifndef RM_MCUBOOT_PORT_H
 #define RM_MCUBOOT_PORT_H

 #ifdef __cplusplus
extern "C" {
 #endif

void RM_MCUBOOT_PORT_BootApp(struct boot_rsp * rsp);

 #if RM_MCUBOOT_PORT_CFG_TZ_BOUNDARY_ENABLED
int RM_MCUBOOT_PORT_UpdateTrustZoneBoundary(void);

 #endif

 #if defined(RM_MCUBOOT_PORT_CFG_MPU_ENABLED)
void RM_MCUBOOT_PORT_InitMPU(void);

 #endif

 #ifdef __cplusplus
}
 #endif

#endif
