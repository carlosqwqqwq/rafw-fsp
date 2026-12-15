/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

/* PURPOSE: MAC definitions Renesas osif SoC.
 */

#ifndef MAC_RA_H
#define MAC_RA_H

#include <stddef.h>
#include "rm_ftdf_api.h"

#define ZB_TRANSCEIVER_START_CHANNEL_NUMBER    (11)
#define ZB_TRANSCEIVER_MAX_CHANNEL_NUMBER      (26)

void mac_osif_hw_init(void);

#define ZB_TRANSCEIVER_INIT_RADIO()
#define ZB_TRANSCEIVER_DEINIT_RADIO()

#define ZB_IS_TRANSPORT_BUSY()                            0

void mac_osif_abort_tx(void);

#define ZB_MAC_TX_ABORT()                                 mac_osif_abort_tx()

void mac_osif_radio_int_disable(void);
void mac_osif_radio_int_enable(void);

#define ZB_RADIO_INT_DISABLE()                            mac_osif_radio_int_disable()
#define ZB_RADIO_INT_ENABLE()                             mac_osif_radio_int_enable()

#define ZB_MAC_SET_TRANS_INT()                            (TRANS_CTX().interrupt_flag = 1)
#define ZB_MAC_CLEAR_TRANS_INT()                          (TRANS_CTX().interrupt_flag = 0)
#define ZB_MAC_GET_TRANS_INT_FLAG()                       (TRANS_CTX().interrupt_flag)

#define ZB_MAC_READ_INT_STATUS_REG()   /* already done by int handler */

#define ZB_MAC_GET_RX_INT_STATUS_BIT()                    TRANS_CTX().rx_int
#define ZB_MAC_GET_TX_INT_STATUS_BIT()                    TRANS_CTX().tx_int

#define ZB_MAC_SET_RX_INT_STATUS_BIT()                    TRANS_CTX().rx_int = 1
#define ZB_MAC_SET_TX_INT_STATUS_BIT()                    TRANS_CTX().tx_int = 1

#define ZB_MAC_CLEAR_RX_INT_STATUS_BIT()                  TRANS_CTX().rx_int = 0
#define ZB_MAC_CLEAR_TX_INT_STATUS_BIT()                  (TRANS_CTX().tx_int = TRANS_CTX().tx_status = 0)

#define ZB_TRANS_CHECK_CHANNEL_BUSY_ERROR()               (TRANS_CTX().tx_status == ZB_TRANS_CHANNEL_BUSY_ERROR)
#define ZB_TRANS_CHECK_TX_RETRY_COUNT_EXCEEDED_ERROR()    0
#define ZB_TRANS_CHECK_NO_ACK()                           (TRANS_CTX().tx_status == ZB_TRANS_NO_ACK)

#define ZB_TRANSCEIVER_SET_COORD_SHORT_ADDR(addr)
#define ZB_TRANSCEIVER_SET_COORD_EXT_ADDR(addr)

void zb_transceiver_set_pan_coord(zb_bool_t pan_coord);

#define ZB_TRANSCEIVER_SET_PAN_COORDINATOR(pan_coord)    zb_transceiver_set_pan_coord((zb_bool_t) pan_coord)

void       mac_osif_src_match_set_pending_bit_short_addr(zb_uint16_t addr, zb_bool_t value);
zb_uint8_t mac_osif_src_match_del_short_addr(zb_uint16_t addr);
zb_uint8_t mac_osif_src_match_add_ieee_addr(zb_ieee_addr_t addr);
zb_uint8_t mac_osif_src_match_del_ieee_addr(zb_ieee_addr_t addr);
void       zb_transceiver_src_match_tbl_drop(void);

#define ZB_TRANSCEIVER_SRC_MATCH_SHORT_SET_PENDING_BIT(short_addr, value) \
    mac_osif_src_match_set_pending_bit_short_addr(short_addr, value)

/* RM_FTDF API doesn't provide separate interface to add short address into the source table.
 * It has just RM_FTDF_SourceMatchShortAddressPendingBitAdd which add the whole tuple
 * (short_addr and pending bit) to the CMAC source matching structures. So, any putting/clearing the pb
 * from the stack add short address explicitly
 */
#define ZB_TRANSCEIVER_SRC_MATCH_ADD_SHORT_ADDR(index, short_addr)    (MAC_SUCCESS)

#define ZB_TRANSCEIVER_SRC_MATCH_DELETE_SHORT_ADDR(index, short_addr) \
    mac_osif_src_match_del_short_addr(short_addr)

#define ZB_TRANSCEIVER_SRC_MATCH_ADD_IEEE_ADDR(index, ieee_addr) \
    mac_osif_src_match_add_ieee_addr(ieee_addr)

#define ZB_TRANSCEIVER_SRC_MATCH_DELETE_IEEE_ADDR(index, ieee_addr) \
    mac_osif_src_match_del_ieee_addr(ieee_addr)

#define ZB_TRANSCEIVER_SRC_MATCH_TBL_DROP() \
    zb_transceiver_src_match_tbl_drop()

#define ZB_TRANSCEIVER_SRC_MATCH_IEEE_SET_PENDING_BIT_FOR_ASSOCIATION(ieee_addr, pending) \
    ((pending) ? mac_osif_src_match_add_ieee_addr(ieee_addr) : mac_osif_src_match_del_ieee_addr(ieee_addr))

/* Don't send the empty data frame afrer low-level RX. Decide what to do later, during the DATA.Request processing. */
#define ZB_MAC_TRANS_PENDING_BIT()    ZB_FALSE

/* N/A */
#define ZB_MAC_TRANS_CLEAR_PENDING_BIT()
#define ZB_MAC_TRANS_SET_PENDING_BIT()

void zb_transceiver_set_short_addr(zb_uint16_t addr);

#define ZB_TRANSCEIVER_UPDATE_SHORT_ADDR()    zb_transceiver_set_short_addr(MAC_PIB().mac_short_address)

void zb_transceiver_set_pan_id(zb_uint16_t pan_id);

#define ZB_TRANSCEIVER_SET_PAN_ID(pan_id)     zb_transceiver_set_pan_id(pan_id)

#define ZB_TRANSCEIVER_UPDATE_PAN_ID()        ZB_TRANSCEIVER_SET_PAN_ID(MAC_PIB().mac_pan_id)

/* According to BZ#14383 and J#ZB-72 this workaround is not needed, if it is needed to put
 * transceiver in idle it should be done automatically in the MAC logic. */
#define ZB_MAC_TRANSCEIVER_GO_IDLE()   /* not needed */
#define ZB_MAC_TRANSCEIVER_RESTORE()   /* not needed */

#define ZB_TRANSCEIVER_SET_PROMISCUOUS(promiscuous_mode)

void mac_osif_update_long_mac(void);

#define ZB_TRANSCEIVER_UPDATE_LONGMAC() \
    mac_osif_update_long_mac()

void zb_transceiver_get_energy_level(zb_uint8_t * elev_value);

#define ZB_TRANSCEIVER_GET_ENERGY_LEVEL    (zb_transceiver_get_energy_level)

void mac_osif_start_get_rssi(zb_uint32_t scan_duration_bi);

#define ZB_TRANSCEIVER_START_GET_RSSI(_scan_duration_bi)    mac_osif_start_get_rssi(_scan_duration_bi);

void zb_transceiver_set_channel(zb_uint8_t channel_number);

/* Return code is expected, thus, we need to return 0 */
#define ZB_TRANSCEIVER_SET_CHANNEL(page, channel_number)    (zb_transceiver_set_channel(channel_number), 0)

void mac_osif_send_packet(zb_bufid_t buf, zb_uint8_t wait_type);

#define ZB_TRANS_SEND_FRAME(header_length, buf, wait_type) \
    {                                                      \
        ZB_DUMP_OUTGOING_DATA(buf);                        \
        (void) header_length;                              \
        mac_osif_send_packet((buf), (wait_type));          \
    }

#define ZB_TRANS_REPEAT_SEND_FRAME    ZB_TRANS_SEND_FRAME

void mac_osif_set_accept_ack(zb_uint_t accept_ack);

#define ZB_TRANSCEIVER_ACK_ACCEPT(enable_ack)    mac_osif_set_accept_ack(enable_ack)

void      mac_osif_trans_set_rx_on_off(int rx_on);
zb_bool_t zb_transceiver_get_rx_on_off(void);
zb_bool_t zb_transceiver_get_radio_on_off(void);

#define ZB_TRANSCEIVER_SET_RX_ON_OFF(_rx_on)    mac_osif_trans_set_rx_on_off(_rx_on)
#define ZB_TRANSCEIVER_GET_RX_ON_OFF()          zb_transceiver_get_rx_on_off()
#define ZB_TRANSCEIVER_RADIO_ON_OFF()           zb_transceiver_get_radio_on_off()

#define MAC_TIMER_QUANT_US    (4)
#define ZB_TRANS_GET_TX_TIMESTAMP()             ((zb_time_t)TRANS_CTX().tx_timestamp)

/*PHY tests specific API. Implement for PHY tests only.*/
/*Perform single CCA attempt. Used in TP_154_PHY24_RECEIVER_07 test*/
#define ZB_TRANSCEIVER_PERFORM_CCA(...)         (0)

/*Start continuous transmission. Used in TP_154_PHY24_TRANSMIT_02 test.*/
#define ZB_TRANS_TX_CARRIER_DATA(channel, timeout_bi)

void zb_transceiver_set_auto_ack(zb_bool_t auto_ack);

#define ZB_TRANSCEIVER_ENABLE_AUTO_ACK()          zb_transceiver_set_auto_ack(ZB_TRUE)

void zb_transceiver_set_tx_power(zb_int8_t power);

#define ZB_TRANSCEIVER_SET_TX_POWER(new_power)    zb_transceiver_set_tx_power(new_power)

void zb_transceiver_get_tx_power(zb_int8_t * power);

#define ZB_TRANSCEIVER_GET_TX_POWER(power)        zb_transceiver_get_tx_power(power)

/**Renesas RA Family radio specific API*/

/**
 * Cut transceiver-specific header (length byte)
 */
#define ZB_TRANS_CUT_SPECIFIC_HEADER(zb_buffer)

typedef struct zb_transceiver_ctx_s
{
    ftdf_stack_id_t       stack_id;
    ftdf_rx_frame_param_t params;
    ftdf_callbacks_t      callbacks;

    zb_uint_t     tx_int;
    zb_uint_t     rx_int;
    zb_uint8_t    tx_in_progress;
    zb_uint_t     tx_status;
    zb_uint8_t    interrupt_flag;
    zb_uint8_t    recv_buf_full;
    zb_time_t     tx_timestamp;
    zb_uint_t     failed_tx;
    QueueHandle_t ed_queue;
} zb_transceiver_ctx_t;

#endif                                 /* MAC_RA_H */
