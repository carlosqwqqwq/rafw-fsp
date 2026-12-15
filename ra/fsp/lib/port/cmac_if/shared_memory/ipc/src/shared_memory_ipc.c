/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/**
 **************************************************************************************
 **
 *
 * @file shared_memory_ipc.c
 *
 * @brief This file holds the variable definition of the SHARED_RAM_IPC memory structure
 *
 **************************************************************************************
 **
 */

/****************************************************************************
 *                               Include files
 ****************************************************************************/

/// \cond
#include "shared_memory_ipc.h"
#if BSP_FEATURE_CODE_READY
 #include "pds_config.h"
 #include "pds_types.h"
#endif

/// \endcond

/****************************************************************************
 *          Global variables placed in shared RAM
 ****************************************************************************/

/**
 * Tha variable located in a shared memory section
 */
#if defined(CORTEX_M33)
struct
{
    /*
     * Shared memory buffer used for ipc/mbox operations.
     *
     * shared_data must be the first member of this structure, as it defines the
     * base address on which the macros in hw_sys.h operate.
     */

    /* TODO: Consider removing shared_data. mbox allocates a separate buffer for data exchange
     * see struct mbox_channel_core.
     */
    uint8_t          shared_data[SHARED_BUFFER_SIZE];
    shared_ram_ipc_t shared_ram_ipc;
} g_shared_memory_ipc;

shared_ram_ipc_t * shared_ram_ipc_ptr = &g_shared_memory_ipc.shared_ram_ipc;
uint8_t          * shared_data_ptr    = g_shared_memory_ipc.shared_data;

#endif

/**
 * Allocation of the PDS object
 */
#if BSP_FEATURE_CODE_READY
__PDS_SHARED pds_t                pds;
__PDS_STATISTICS pds_statistics_t pds_statistics;
__PDS_HEAP pds_heap_type          pds_heap_data[PDS_HEAP_SIZE];
#endif
