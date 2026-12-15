/*
* Copyright (c) 2020 - 2026 Renesas Electronics Corporation and/or its affiliates
*
* SPDX-License-Identifier: BSD-3-Clause
*/

#ifndef LWIP_RM_DHCP_H
#define LWIP_RM_DHCP_H
#include "lwip/opt.h"

#if LWIP_DHCP /* don't build if not configured for use in lwipopts.h */

#include "lwip/dhcp.h"
#include "lwip/netif.h"
#include "lwip/udp.h"
#include "lwip/prot/ethernet.h"
#if CFG_PMGR
#include "sleep_mgmt_regs.h"		/* TEMPORY FOR DPM_WAKEUP */
#endif /* CFG_PMGR */

#include <string.h>
#include "lwip/sys.h"

/*
 * Trace of the DPM DHCP decisions: station reconfiguration path, RENEW / DISCOVER / REQUEST attempts,
 * fallbacks and the result. Debug aid only: build with RM_DHCP_DPM_TRACE=1 to enable it.
 */
#if CFG_PMGR
 #ifndef RM_DHCP_DPM_TRACE
  #define RM_DHCP_DPM_TRACE    (0)
 #endif
#else
 #undef RM_DHCP_DPM_TRACE
 #define RM_DHCP_DPM_TRACE     (0)
#endif /* CFG_PMGR */

#if RM_DHCP_DPM_TRACE
 #define DPM_DHCP_TRACE(...)                                \
    do {                                                    \
        printf("[DPM_DHCP %lu] ", (unsigned long) sys_now()); \
        printf(__VA_ARGS__);                                \
    } while (0)

const char * dhcp_state_name(u8_t state);
#else
 #define DPM_DHCP_TRACE(...)    do { } while (0)
#endif /* RM_DHCP_DPM_TRACE */

#if CFG_PMGR
extern int dpm_clr_dhcpc_info(void);
extern int dpm_save_dhcpc_info(void);
extern int dpm_restore_dhcpc_info(void);
#if CFG_WIFI
extern void dpm_discard_dhcpc_lease(struct netif *netif);
#endif /* CFG_WIFI */
#endif /* CFG_PMGR */

/* DHCP time value type */
typedef enum {
	REQUEST_TIMEOUT =   0,
	T0_TIMEOUT,
	T1_TIMEOUT,
	T2_TIMEOUT,
	T1_RENEW_TIME,
	T1_REBIND_TIME,
	LEASE_USED,
	OFFERED_T0_LEASE,
	OFFERED_T1_RENEW,
	OFFERED_T2_REBIND,
	MAX_TIME =  9
} dhcp_time_type_t;

/* To get current DHCP state */
u8_t dhcp_get_state(const struct netif *netif);

/* Report the connection to the AT host when DHCP reaches BOUND, also after a RENEW */
void dhcp_set_report_on_bound(u8_t enable);

void set_debug_dhcpc(u8_t flag);
u8_t get_debug_dhcpc(void);
void dhcp_event_send(u8 event);
void dhcp_state_change(struct dhcp *dhcp, u8_t new_state);
u32_t dhcp_get_timeout_value(const struct netif *netif, int time_type);
void debug_dhcp_msg(struct dhcp * dhcp);
void debug_dhcp_info(const struct netif * netif);
#if DHCP_DOES_ARP_CHECK
void rm_dhcp_arp_reply(struct netif *netif, const ip4_addr_t *addr, struct eth_addr *ethaddr);
#endif

#endif /* LWIP_RM_DHCP_H */
#endif /* LWIP_IPV4 && LWIP_DHCP */
