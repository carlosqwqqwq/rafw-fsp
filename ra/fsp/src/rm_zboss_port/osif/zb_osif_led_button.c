/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/*  PURPOSE: ZBOSS osif LEDs and buttons functions.
 */

#define ZB_TRACE_FILE_ID    21496

#include "zb_common.h"
#include "zb_osif_app_callbacks.h"

#ifdef ZB_USE_BUTTONS

 #include "zb_osif.h"
 #include "zboss_api.h"

static zb_bool_t g_initialized = ZB_FALSE;

void button_generic_handler (zb_uint8_t button_id)
{
#ifdef ZB_USE_SLEEP
    zb_set_bits_within_group_from_isr(TASK_WAKE_BIT);
#endif

    (zb_osif_button_state(button_id)) ? zb_button_on_cb(button_id) : zb_button_off_cb(button_id);
}

void zb_osif_led_button_init (void)
{
    if (!g_initialized)
    {
        led_button_init();
        g_initialized = ZB_TRUE;
    }
}

void zb_osif_led_on (zb_uint8_t led_no)
{
    led_on(led_no);
}

void zb_osif_led_off (zb_uint8_t led_no)
{
    led_off(led_no);
}

zb_bool_t zb_osif_led_level_init (zb_uint8_t led_no)
{
    ZVUNUSED(led_no);

    return ZB_FALSE;
}

void zb_osif_led_on_set_level (zb_uint8_t level)
{
    ZVUNUSED(level);
}

zb_bool_t zb_osif_button_state (zb_uint8_t butt_no)
{
    return get_button_state(butt_no);
}

zb_bool_t zb_setup_buttons_cb (zb_callback_t callback)
{
    /* Do nothing.
     * Return ZB_TRUE if zb_osif_led_button_init() was not called yet, see zb_setup_buttons_cb()
     * documentation.
     */
    ZVUNUSED(callback);

    return !g_initialized;
}

void zb_osif_button_cb (zb_uint8_t arg)
{
    /* Do nothing */
    ZVUNUSED(arg);
}

ZB_WEAK_PRE void ZB_WEAK led_button_init(void)
{

}

ZB_WEAK_PRE void ZB_WEAK led_on(zb_uint8_t led_no)
{
    ZVUNUSED(led_no);
}

ZB_WEAK_PRE void ZB_WEAK led_off(zb_uint8_t led_no)
{
    ZVUNUSED(led_no);
}

ZB_WEAK_PRE zb_bool_t ZB_WEAK get_button_state(zb_uint8_t butt_no)
{
    ZVUNUSED(butt_no);
    return ZB_FALSE;
}

#endif                                 /* ZB_USE_BUTTONS */
