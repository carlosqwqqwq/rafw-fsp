/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/***********************************************************************************************************************
 * Includes
 **********************************************************************************************************************/
#include "r_rsip_primitive.h"
#include "r_rsip_reg.h"
#include "r_rsip_util.h"
#include "r_rsip_sub_func.h"

/***********************************************************************************************************************
 * Functions
 **********************************************************************************************************************/

void r_rsip_func220 (const uint32_t ARG1[], const uint32_t ARG2, uint32_t ARG3[])
{
    r_rsip_func_sub_writereadby4words_blocking(ARG1, ARG3, ARG2);

    r_rsip_func206();
}
