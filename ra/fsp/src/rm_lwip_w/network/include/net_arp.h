/**
 ****************************************************************************************
 *
 * @file rm_lwip_w/network/include/net_arp.h
 *
 * @brief Define for ARP module
 *
 * Copyright (c) 2023-2024 Renesas Electronics. All rights reserved.
 *
 * This software ("Software") is owned by Renesas Electronics.
 *
 * By using this Software you agree that Renesas Electronics retains all
 * intellectual property and proprietary rights in and to this Software and any
 * use, reproduction, disclosure or distribution of the Software without express
 * written permission or a license agreement from Renesas Electronics is
 * strictly prohibited. This Software is solely for use on or in conjunction
 * with Renesas Electronics products.
 *
 * EXCEPT AS OTHERWISE PROVIDED IN A LICENSE AGREEMENT BETWEEN THE PARTIES, THE
 * SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NON-INFRINGEMENT. EXCEPT AS OTHERWISE
 * PROVIDED IN A LICENSE AGREEMENT BETWEEN THE PARTIES, IN NO EVENT SHALL
 * RENESAS ELECTRONICS BE LIABLE FOR ANY DIRECT, SPECIAL, INDIRECT, INCIDENTAL,
 * OR CONSEQUENTIAL DAMAGES, OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF
 * USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER
 * TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE
 * OF THE SOFTWARE.
 *
 ****************************************************************************************
 */


#ifndef	__RA6WX_ARP_H__
#define	__RA6WX_ARP_H__

#include "FreeRTOS.h"

#include <stdbool.h>

#include "net_common.h"

#include "lwipopts.h"
#include "lwip/opt.h"

#if LWIP_IPV4
#if LWIP_ARP
#include "lwip/etharp.h"
#endif	/*LWIP_ARP*/

#undef RA6WX_ARP_DEBUG
#ifdef RA6WX_ARP_DEBUG
#define ARP_DEBUG_PRINT(...)	printf(__VA_ARGS__)
#else
#define ARP_DEBUG_PRINT(...)
#endif	/*ARP_DEBUG_PRINT*/

struct cmd_arping_param{
	UINT	status;
	ip4_addr_t ipaddr;
	UINT	count;
	UINT	wait;
	UINT	interval;
	int	ping_interface;
};

/**
 *********************************************************************************
 * @brief   Get current ARP request status
 * @return	Current arp_req_send_flag
 *********************************************************************************
 */
UINT get_current_arp_req_status(void);

int arp_request(ip4_addr_t ipaddr, int iface);
int arp_response(int iface, char *dst_ipaddr,  char *dst_macaddr);
int garp_request(int iface, int check_ipconflict);
unsigned int arp_send_for_ip_collision_avoid(int t_static_ip);
UINT print_arp_table(UINT iface);

// Called by reconfig_net
int arp_entry_delete(int iface);
int dhcp_arp_request(int iface, ULONG ipaddr);

UINT ra6w1_arp_create_polling_state_check(UINT iface);
int do_autoarp_check(void);

bool cmd_arping(int argc, char *argv[]);
UINT etharp_exist_defgw_addr(void);
unsigned int etharp_get_mac_from_ip(uint8_t net_if_id, ip4_addr_t * input_ip_addr, uint8_t * eth_addr);
void do_dpm_autoarp_send(void);
void do_set_dpm_ip_net(void);
void save_arp_table(void);
int restore_arp_table(void);
void cleanup_arp_table(void);

#ifdef LWIP_HOOK_FILENAME
#include LWIP_HOOK_FILENAME
#endif

/** arping receive timeout - in milliseconds */
#ifndef ETHARPING_RCV_TIMEO
#define ETHARPING_RCV_TIMEO 1000
#endif

/** arping delay - in milliseconds */
#ifndef ETHARPING_DELAY
#define ETHARPING_DELAY		1000
#endif

/** ARP states */
enum rm_etharp_state {
	ETHARP_STATE_EMPTY = 0,
	ETHARP_STATE_PENDING,
	ETHARP_STATE_STABLE,
	ETHARP_STATE_STABLE_REREQUESTING_1,
	ETHARP_STATE_STABLE_REREQUESTING_2
#if ETHARP_SUPPORT_STATIC_ENTRIES
	, ETHARP_STATE_STATIC
#endif /* ETHARP_SUPPORT_STATIC_ENTRIES */
};
struct rm_etharp_entry {
#if ARP_QUEUEING
	/** Pointer to queue of pending outgoing packets on this ARP entry. */
	struct etharp_q_entry *q;
#else /* ARP_QUEUEING */
	/** Pointer to a single pending outgoing packet on this ARP entry. */
	struct pbuf *q;
#endif /* ARP_QUEUEING */
	ip4_addr_t ipaddr;
	struct netif *netif;
	struct eth_addr ethaddr;
	u16_t ctime;
	u8_t state;
};
/////// end --- move here from etharp.c //////
#endif // !__SUPPORT_IPV6__

#endif	/* __RA6WX_ARP_H__ */

/* EOF */
