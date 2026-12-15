/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/* PURPOSE: Platform specific for Renesas osif SoC
 */

#ifndef ZB_OSIF_RA_H
#define ZB_OSIF_RA_H

#include <string.h>                    /* memcpy */

#include "FreeRTOS.h"
#include "task.h"
#include "message_buffer.h"
#include "semphr.h"
#include "event_groups.h"
#include "timers.h"
#include "zb_types.h"
#include "zb_ringbuffer.h"

#ifdef ZB_HAVE_SERIAL
 #define ZB_HAVE_IOCTX
#endif

#define ZB_VOLATILE
#define ZB_CALLBACK
#define ZB_SDCC_BANKED

/* At ARM all types from 1 to 4 bytes are passed to vararg with casting to 4 bytes */
typedef zb_uint32_t zb_minimal_vararg_t;

#define ZB_MEMCPY     memcpy
#define ZB_MEMSET     memset
#define ZB_MEMMOVE    memmove
#define ZB_MEMCMP     memcmp

#define ZB_BZERO(s, l)    ZB_MEMSET((char *) (s), 0, (l))
#define ZB_BZERO2(s)      ZB_BZERO(s, 2)

#define ZVUNUSED(v)       (void) v

void             zb_osif_init(void);
void             zb_osif_general_init(void);
void             zb_osif_rf_init(void);
ZB_NORETURN void zb_osif_abort(void);
ZB_NORETURN void zb_osif_abort_with_param(zb_uint8_t param);
void             zb_osif_go_idle(void);

#define ZB_PLATFORM_INIT()    zb_osif_init()

void        zb_osif_timer_init(void);
void        zb_timer_enable_stop(void);
void        zb_osif_timer_stop(void);
void        zb_osif_timer_start(void);
zb_bool_t   zb_osif_timer_is_on(void);
zb_uint32_t zb_osif_timer_get(void);
void        zb_osif_delay(zb_uint32_t delay);

#ifdef ZB_ENABLE_HW_WATCHDOG
void zb_osif_wdt_feed(void);

 #define ZB_KICK_HW_WATCHDOG()    zb_osif_wdt_feed()
#else
 #define ZB_KICK_HW_WATCHDOG()
#endif

void zb_osif_serial_int_disable(void);
void zb_osif_serial_int_enable(void);

#define ZB_SERIAL_INT_DISABLE()    zb_osif_serial_int_disable()
#define ZB_SERIAL_INT_ENABLE()     zb_osif_serial_int_enable()

#ifdef ZB_USE_SLEEP
 #define TASK_WAKE_BIT     (1 << 0)    /* Regular task execution after wake-up */
 #define DATA_WAKE_BIT     (1 << 1)    /* Process data on wake-up */
 #define ERROR_WAKE_BIT    (1 << 2)    /* Handle error on wake-up */

void zb_set_bits_within_group_from_isr(zb_uint32_t bitmask);

void        zb_osif_sleep_init(void);
zb_uint32_t zb_osif_sleep(zb_uint32_t sleep_tmo);

#endif                                 /*ZB_USE_SLEEP*/

void        zb_osif_global_lock(void);
void        zb_osif_global_unlock(void);
void        zb_osif_mac_osif_init(void);

#define ZB_START_HW_TIMER()        zb_osif_timer_start()
#define ZB_STOP_HW_TIMER()         zb_osif_timer_stop()
#define ZB_CHECK_TIMER_IS_ON()     zb_osif_timer_is_on()

#define ZB_ENABLE_ALL_INTER()
#define ZB_DISABLE_ALL_INTER()

#define ZB_OSIF_GLOBAL_LOCK()      zb_osif_global_lock()
#define ZB_OSIF_GLOBAL_UNLOCK()    zb_osif_global_unlock()

#define ZB_ABORT    (zb_osif_abort)

#define ZB_GO_IDLE()               zb_osif_go_idle()

#if defined ZB_HAVE_SERIAL

 #define SERIAL_BUF_SIZE    (256)

/*Declare ring buffer for UART/USART operations */
ZB_RING_BUFFER_DECLARE(serial_iobuf, zb_uint8_t, SERIAL_BUF_SIZE);

/*User UART interrupt handler definition*/
typedef void (* zb_osif_uart_user_irq_handler)(void);

/*UART Receive data callback function definition*/
typedef void (* zb_osif_uart_byte_received_cb_t)(zb_uint8_t byte);

 #ifdef ZB_MACSPLIT_TRANSPORT_SERIAL
  #define UART_TRANSPORT_RX_RB_CAPACITY    (128)
ZB_RING_BUFFER_DECLARE(uart_transport_rx_rb, zb_uint8_t, UART_TRANSPORT_RX_RB_CAPACITY);
 #endif                                /* ZB_MACSPLIT_TRANSPORT_SERIAL */

typedef struct zb_serial_ctx_s
{
    /* 04/02/2018 EE CR:MINOR Move it after tx_buf_cap: align big-to-small struct members. */
    zb_uint8_t inited;
 #if defined ZB_TRACE_OVER_USART || defined ZB_MACSPLIT_TRANSPORT_USERIAL
    serial_iobuf_t                  tx_buf;
    zb_byte_array_t               * p_tx_buf;
    zb_ushort_t                     tx_buf_cap;
    zb_uint8_t                      tx_in_progress;
    zb_osif_uart_byte_received_cb_t byte_received_cb;
 #endif                                /* defined ZB_TRACE_OVER_USART || defined ZB_MACSPLIT_TRANSPORT_USERIAL */
 #ifdef ZB_MACSPLIT_TRANSPORT_SERIAL
    uart_transport_rx_rb_t rx_data_rb;
 #endif
 #if defined ZB_MACSPLIT_TRANSPORT_USERIAL
 #endif                                /* defined ZB_MACSPLIT_TRANSPORT_USERIAL */
} zb_serial_ctx_t;

typedef struct zb_userial_ctx_s
{
    serial_iobuf_t tx_buf;
    zb_uint8_t     inited;
    zb_uint8_t     open;
    zb_uint8_t     tx_in_progress;
    zb_osif_uart_byte_received_cb_t byte_received_cb;
} zb_userial_ctx_t;

typedef struct zb_io_ctx_s
{
    zb_serial_ctx_t serial_ctx;
 #if defined ZB_HAVE_USERIAL || defined ZB_MACSPLIT_TRANSPORT_USERIAL
    zb_userial_ctx_t userial_ctx;
 #endif
 #ifdef ZB_OSIF_SPI_SLAVE
    zb_osif_spi_slave_ctx_t spi_ctx;
 #endif                                /* ZB_OSIF_SPI_SLAVE */
} zb_io_ctx_t;

void zb_osif_trace_flush(void);
void zb_osif_trace_flush_until_empty(void);

 #if defined ZB_TRACE_LEVEL || defined ZB_TRAFFIC_DUMP_ON
  #define ZB_OSIF_SERIAL_FLUSH()    zb_osif_trace_flush()
 #endif

void zb_osif_trace_init(void);
void zb_osif_trace_deinit(void);

#endif                                         /* ZB_HAVE_SERIAL */

#ifdef ZB_USE_OSIF_OTA_ROUTINES
 #define OTA_HEADER_SIZE                  (56) /* sizeof(zb_zcl_ota_upgrade_file_header_t), no optional fields */
 #define OTA_IMAGE_BLOCK_DATA_SIZE_MAX    (60) /* from zb_zcl_ota_upgrade.h */

typedef struct zb_osif_flash_device_s
{
    zb_uint32_t base_address;
    zb_uint32_t img_srv_address;

    /* TODO: these fields are used only for OTA server, may put it under some define... */
    zb_uint8_t ota_file_header[OTA_HEADER_SIZE];
    zb_uint8_t transmit_buffer[OTA_IMAGE_BLOCK_DATA_SIZE_MAX];
} zb_osif_flash_device_t;
#endif

/** @addtogroup special_nordic_functions
 * @{
 */

/**
 * @brief Read IEEE long address from FICR registers.
 *
 * @param[out] ieee_eui64  Pointer to a long address structure to be filled.
 *
 */

void zb_osif_get_ieee_eui64(zb_ieee_addr_t ieee_eui64);

/**
 * @}
 */

void zb_osif_crypto_init(void);
void zb_osif_crypto_deinit(void);

zb_bool_t zb_osif_is_inside_isr(void);

#define ZB_OSIF_IS_INSIDE_ISR()    zb_osif_is_inside_isr()

void zb_osif_radio_api_init(void);

zb_int8_t   zb_osif_getRssi (void);

#endif                                 /* ZB_OSIF_RA_H */
