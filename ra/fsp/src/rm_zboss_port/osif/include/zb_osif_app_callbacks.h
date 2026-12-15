/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/* PURPOSE: Application callback declarations for the ZBOSS OSIF.
 */

#ifndef ZB_OSIF_APP_CALLBACKS_H
#define ZB_OSIF_APP_CALLBACKS_H

#include "zb_common.h"

#ifdef ZB_USE_BUTTONS
/* Weak GPIO callback declarations. Provide strong implementations at the application layer. */
ZB_WEAK_PRE zb_bool_t ZB_WEAK get_button_state(zb_uint8_t butt_no);
ZB_WEAK_PRE void ZB_WEAK led_button_init(void);
ZB_WEAK_PRE void ZB_WEAK led_on(zb_uint8_t led_no);
ZB_WEAK_PRE void ZB_WEAK led_off(zb_uint8_t led_no);
#endif

/* Weak logger callback declarations. Provide strong implementations at the application layer. */
#ifdef NCP_MODE
ZB_WEAK_PRE void ZB_WEAK trace_init(void);
ZB_WEAK_PRE void ZB_WEAK trace_put(const zb_uint8_t * buf, zb_short_t len);
ZB_WEAK_PRE void ZB_WEAK trace_set_byte_received_cb(zb_callback_t hnd);
#endif /* NCP_MODE */
ZB_WEAK_PRE void ZB_WEAK trace_flush (void);
ZB_WEAK_PRE void ZB_WEAK trace_flush_until_empty (void);

/* Weak declaration for the app reset callback. The default implementation requests a system reset. */
ZB_WEAK_PRE void ZB_WEAK zb_app_reset(zb_uint8_t param);

#endif /* ZB_OSIF_APP_CALLBACKS_H */
