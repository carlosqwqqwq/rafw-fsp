/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/*  PURPOSE: ZBOSS osif serial, jtag, uart functions.
 */

#define ZB_TRACE_FILE_ID    21491

#include "zb_common.h"
#include "zb_osif_app_callbacks.h"
#include "zb_osif.h"
#if defined(ZB_NCP_TRANSPORT_ENABLED)
#include "r_uart_api.h"
#endif
#include "common_data.h"

#define LOGGER_SERIAL_PORT           (0U)
#define NCP_TRANSPORT_SERIAL_PORT    (1U)
#define UART_TX_TIMEOUT_MS           (150U)
#ifndef ZBNCP_LL_PKT_SIZE_MAX
  #ifdef NCP_MODE
    #define ZBNCP_LL_PKT_SIZE_MAX    (256u)
  #else
    /* Equal to ZB_TRACE_INTR_BUF_SIZE */
    #define ZBNCP_LL_PKT_SIZE_MAX    (1024u)
  #endif
#endif /* ZBNCP_LL_PKT_SIZE_MAX */

#if defined(ZB_NCP_TRANSPORT_ENABLED)
typedef struct ncpSerialContext_s
{
    SemaphoreHandle_t               txSem;
    zb_osif_uart_byte_received_cb_t byteReceivedCb;
    zb_uint8_t                      txBuf[ZBNCP_LL_PKT_SIZE_MAX];
} ncpSerialContext_t;

static ncpSerialContext_t ncpSerialContext =
{
    .txSem          = NULL,
    .byteReceivedCb = NULL,
    .txBuf          = {0}
};

static void uart_evt_callback (uart_callback_args_t * p_args)
{
    switch (p_args->event)
    {
        case UART_EVENT_RX_CHAR:
        {
            if (NULL != ncpSerialContext.byteReceivedCb)
            {
                ncpSerialContext.byteReceivedCb((zb_uint8_t)p_args->data);
#ifdef ZB_USE_SLEEP
                zb_set_bits_within_group_from_isr(DATA_WAKE_BIT);
#endif
            }

            break;
        }

        case UART_EVENT_TX_COMPLETE:
        {
            if (NULL != ncpSerialContext.txSem)
            {
                BaseType_t x_higher_priority_task_woken = pdFALSE;
                xSemaphoreGiveFromISR(ncpSerialContext.txSem, &x_higher_priority_task_woken);
                portYIELD_FROM_ISR(x_higher_priority_task_woken);
            }
            break;
        }

        default:
        {
            break;
        }
    }
}
#endif /* ZB_NCP_TRANSPORT_ENABLED */

zb_serial_port_t zb_osif_mserial_open (const char * portname, zb_uint32_t speed)
{
    ZVUNUSED(portname);
    ZVUNUSED(speed);

#if defined(ZB_NCP_TRANSPORT_ENABLED) && !defined(NCP_MODE)
    /* The absence of NCP_MODE implies certification tests */
    return zb_osif_mserial_create_pty(NULL, 0);
#else
    trace_init();
    return LOGGER_SERIAL_PORT;
#endif /* ZB_NCP_TRANSPORT_ENABLED && !NCP_MODE */
}

#if defined(ZB_NCP_TRANSPORT_ENABLED)
zb_serial_port_t zb_osif_mserial_create_pty (const char * symlink, zb_uint32_t speed)
{
    ZVUNUSED(symlink);
    ZVUNUSED(speed);
    gp_zboss_port_uart_instance->p_api->open(gp_zboss_port_uart_instance->p_ctrl, gp_zboss_port_uart_instance->p_cfg);
    ncpSerialContext.txSem = xSemaphoreCreateBinary();
    ZB_ASSERT(NULL != ncpSerialContext.txSem);
    xSemaphoreGive(ncpSerialContext.txSem);
    gp_zboss_port_uart_instance->p_api->callbackSet(gp_zboss_port_uart_instance->p_ctrl, uart_evt_callback, NULL, NULL);

    return NCP_TRANSPORT_SERIAL_PORT;
}

void zb_osif_mserial_set_byte_received_cb (zb_serial_port_t port_instance, zb_callback_t hnd)
{
    ZVUNUSED(port_instance);
    ncpSerialContext.byteReceivedCb = hnd;
}
#endif /* ZB_NCP_TRANSPORT_ENABLED */

#ifdef ZB_NCP_TRANSPORT_ENABLED
void zb_osif_set_uart_byte_received_cb (zb_callback_t hnd)
{
#ifdef NCP_MODE
    trace_set_byte_received_cb(hnd);
#else
    /* The absence of NCP_MODE implies certification tests */
    zb_osif_mserial_set_byte_received_cb(0, hnd);
#endif /* NCP_MODE */
}
#endif /* ZB_NCP_TRANSPORT_ENABLED */

void zb_osif_mserial_put_bytes (zb_serial_port_t port_instance, const zb_uint8_t * buf, zb_short_t len)
{
#if defined(ZB_NCP_TRANSPORT_ENABLED)
    if (SERIAL_PORT_INVALID == port_instance)
    {
        port_instance = NCP_TRANSPORT_SERIAL_PORT;
    }

    if (NCP_TRANSPORT_SERIAL_PORT == port_instance)
    {
        ZB_ASSERT(len <= (zb_short_t) (sizeof(ncpSerialContext.txBuf) / sizeof(ncpSerialContext.txBuf[0])));
        if (pdTRUE != xSemaphoreTake(ncpSerialContext.txSem, pdMS_TO_TICKS(UART_TX_TIMEOUT_MS)))
        {
            ZB_ASSERT(0);
        }

        /* Creating a TX buffer copy is mandated by write() function documentation:
         * The write buffer is used until write is complete.
         * Do not overwrite write buffer contents until the write is finished.
         */
        ZB_MEMCPY(ncpSerialContext.txBuf, buf, (zb_size_t)len);
        if (FSP_SUCCESS !=
            gp_zboss_port_uart_instance->p_api->write(gp_zboss_port_uart_instance->p_ctrl, ncpSerialContext.txBuf, (zb_uint32_t)len))
        {
            xSemaphoreGive(ncpSerialContext.txSem);
        }

        return;
    }
#endif /* ZB_NCP_TRANSPORT_ENABLED  */

#if !defined(ZB_NCP_TRANSPORT_ENABLED) || defined(NCP_MODE)
    if (LOGGER_SERIAL_PORT == port_instance)
    {
        trace_put(buf, len);
        return;
    }
#endif /* !ZB_NCP_TRANSPORT_ENABLED || NCP_MODE */

    ZB_ASSERT(0);
}

void zb_osif_trace_flush (void)
{
    trace_flush();
}

void zb_osif_trace_flush_until_empty (void)
{
    trace_flush_until_empty();
}

#if defined(ZB_NCP_TRANSPORT_ENABLED)
void zb_osif_serial_int_disable (void)
{
    (void) gp_zboss_port_uart_instance->p_api->receiveSuspend(gp_zboss_port_uart_instance->p_ctrl);
}

void zb_osif_serial_int_enable (void)
{
    (void) gp_zboss_port_uart_instance->p_api->receiveResume(gp_zboss_port_uart_instance->p_ctrl);
}
#endif /* ZB_NCP_TRANSPORT_ENABLED */

ZB_WEAK_PRE void ZB_WEAK trace_flush (void)
{

}

ZB_WEAK_PRE void ZB_WEAK trace_flush_until_empty (void)
{

}

#if defined(ZB_NCP_TRANSPORT_ENABLED)
ZB_WEAK_PRE void ZB_WEAK trace_set_byte_received_cb(zb_callback_t hnd)
{
    ZVUNUSED(hnd);
}
#endif /* ZB_NCP_TRANSPORT_ENABLED */
