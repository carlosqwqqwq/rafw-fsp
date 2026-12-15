/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#ifndef BSP_PREFERRED_REG_VALUES_H
#define BSP_PREFERRED_REG_VALUES_H

/***********************************************************************************************************************
 * Includes   <System Includes> , "Project Includes"
 **********************************************************************************************************************/

#include "bsp_pd.h"

/*******************************************************************************************************************//**
 * @addtogroup BSP_MCU
 *
 * @{
 **********************************************************************************************************************/

/** Common macro for FSP header files. There is also a corresponding FSP_FOOTER macro at the end of this file. */
FSP_HEADER

/***********************************************************************************************************************
 * Typedef definitions
 **********************************************************************************************************************/

/* "Default Trim" preferred value: applied only when the Configuration Script has no trim for the register. */
typedef struct st_bsp_preferred_trim
{
    uint32_t reg_address;
    uint32_t mask;
    uint32_t value;
} bsp_preferred_trim_t;

/***********************************************************************************************************************
 * Exported global functions (to be accessed by other files)
 **********************************************************************************************************************/

void bsp_set_preferred_reg_values(bsp_power_domain_t power_domain);
void bsp_set_preferred_reg_values_not_in_cs(void);

/** @} (end addtogroup BSP_MCU) */

/** Common macro for FSP header files. There is also a corresponding FSP_HEADER macro at the top of this file. */
FSP_FOOTER

#endif
