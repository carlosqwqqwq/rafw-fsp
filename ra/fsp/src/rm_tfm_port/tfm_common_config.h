/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#ifndef TFM_COMMON_CONFIG_H
#define TFM_COMMON_CONFIG_H

#include "rm_tfm_cfg.h"

#if defined(RM_TFM_PORT_TEST_NO_BL2)
/* Direct-flash test images have no BL2-populated shared boot data. */
 #undef BOOT_DATA_AVAILABLE
#endif

#endif /* TFM_COMMON_CONFIG_H */
