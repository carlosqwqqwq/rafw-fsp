/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#ifndef RM_TINYUSB_PORT_H
#define RM_TINYUSB_PORT_H

#include "bsp_api.h"
#include "r_usb_device_w.h"
#include "tusb_types.h"

/* Common macro for FSP header files. There is also a corresponding FSP_FOOTER macro at the end of this file. */
FSP_HEADER

/**********************************************************************************************************************
 * Public Function Prototypes
 **********************************************************************************************************************/
fsp_err_t rm_tinyusb_port_device_instance_set(usbd_instance_t * p_instance);

tusb_speed_t rm_tinyusb_port_get_speed(void);

/* Common macro for FSP header files. There is also a corresponding FSP_HEADER macro at the top of this file. */
FSP_FOOTER

#endif
