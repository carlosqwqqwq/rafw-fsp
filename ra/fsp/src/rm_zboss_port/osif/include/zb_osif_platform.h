/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/* PURPOSE: Header to combine osif dependent files with stack
 */

#ifndef ZB_OSIF_PLATFORM_H
#define ZB_OSIF_PLATFORM_H

#ifndef DOXYGEN

 #define MAIN()    void zb_renesas_main_task(void * vTaskParam)
 #define FAKE_ARGV
 #define ARGV_UNUSED    (ZVUNUSED(vTaskParam))
 #define MAIN_RETURN(v)

#endif                                 /* ndef DOXYGEN */

#include "zb_osif_ra.h"

#endif                                 /* ZB_OSIF_PLATFORM_H */
