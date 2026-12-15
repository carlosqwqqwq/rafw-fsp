#ifndef RM_MCUBOOT_PORT_FLASH_MAP_NVM_BOUNDARY_H
#define RM_MCUBOOT_PORT_FLASH_MAP_NVM_BOUNDARY_H

#include "bsp_api.h"

#if BSP_MCU_GROUP_RA6B1 || BSP_MCU_GROUP_RA6U1
 #if defined(RM_MCUBOOT_PORT_TEST_FLASH_BOUNDARY)
extern uint32_t g_rm_mcuboot_port_test_nvm_boundary;

static inline uint32_t rm_mcuboot_port_nvm_boundary_get (void)
{
    return g_rm_mcuboot_port_test_nvm_boundary;
}

 #else
static inline uint32_t rm_mcuboot_port_nvm_boundary_get (void)
{
    return SYSB->TZ_NVMB_REG_b.TZ_NVMB;
}

 #endif
#endif

#endif
