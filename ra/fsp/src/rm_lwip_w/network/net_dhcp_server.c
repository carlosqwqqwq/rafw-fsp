/**
 ****************************************************************************************
 *
 * @file net_dhcp_server.c
 *
 * @brief DHCP Server module
 *
 * Copyright (c) 2023 Renesas Electronics. All rights reserved.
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
#include "bsp_api.h"

#if CFG_WIFI /* Compile only with WiFi stack */

#include "net_dhcp_server.h"
#include "sys_feature.h"
#include "dhcpserver_options.h"
#include "dhcpserver.h"
#include "lwip/err.h"
#ifdef RM_MAP_PERSISTANT_W
#include "rm_map_persistant_w.h"
#endif

#if !defined (__SUPPORT_IPV6__)
#pragma GCC diagnostic ignored "-Waggregate-return"
#endif // !__SUPPORT_IPV6__

#define IP_ADDRESS(a, b, c, d)    ((((ULONG)a) << 24) | (((ULONG)b) << 16) | (((ULONG)c) << 8) | ((ULONG)d))
#define NX_DHCP_NO_ADDRESS        IP_ADDRESS(0, 0, 0, 0)

#define NX_DHCP_IP_ADDRESS_MAX_LIST_SIZE      10

extern u8_t dhcps_is_running(void);


unsigned int dhcp_server_get_current_dns_ipaddr(unsigned long *dns_ipaddr, const unsigned int iface)
{
#if defined (__SUPPORT_IPV6__)
    (void) dns_ipaddr;
#endif // __SUPPORT_IPV6__

    RA6W1_UNUSED_ARG(iface);

    unsigned int status = ERR_OK;
#if !defined (__SUPPORT_DHCP_SVR__) && !defined (__SUPPORT_P2P__)
    /* No DHCP server is built */
    *dns_ipaddr = 0;
    status = ERR_VAL;
#else
#ifndef __SUPPORT_DHCP_SVR__
    /* Without the Soft-AP DHCP server, only a running Wi-Fi Direct GO provides the DNS address */
    if (!dhcps_is_running()) {
        *dns_ipaddr = 0;
        return ERR_VAL;
    }
#endif /* !__SUPPORT_DHCP_SVR__ */
#if !defined (__SUPPORT_IPV6__)
    ip4_addr_t dns_addr;

    dns_addr = dhcps_dns_getserver();

    *dns_ipaddr = dns_addr.addr;
#endif // !__SUPPORT_IPV6__
#endif /* !__SUPPORT_DHCP_SVR__ && !__SUPPORT_P2P__ */
    return status;
}

unsigned int dhcp_server_get_dns_information(unsigned long *value, const unsigned int iface)
{
#if defined ( __SUPPORT_IPV4__ )
    unsigned int status = ERR_OK;
    unsigned long dns_ip = 0;
    char *nvram_string = NULL;
    ip_addr_t tmp_addr;

#if defined ( __SUPPORT_P2P__ )
    if (get_run_mode() == WIFI_DEVICE_MODE_EXT_P2P || get_run_mode() == WIFI_DEVICE_MODE_EXT_P2P_STATION) {
        *value = DHCP_SERVER_P2P_STRING_DNS_IP;
        return status;
    }
#endif // __SUPPORT_P2P__

#ifdef RM_MAP_PERSISTANT_W
    RM_MAP_PERSISTANT_W_Read_STRING(RM_MAP_PERSISTANT_W_get_ctrl(), ENV_GROUP_SYSCFG, DHCP_SERVER_DNS, &nvram_string);
#endif

    if (!(nvram_string == NULL || strlen(nvram_string) == 0)) {
        ipaddr_aton(nvram_string, &tmp_addr);
        dns_ip = lwip_htonl(ip4_addr_get_u32(ip_2_ip4(&tmp_addr)));
    } else {
        status = dhcp_server_get_current_dns_ipaddr(&dns_ip,  iface);
    }

    *value = dns_ip;

    return status;
#else
    return ERR_VAL;
#endif /* __SUPPORT_IPV4__ */
}

unsigned int is_dhcp_server_running(void)
{
#if !defined (__SUPPORT_DHCP_SVR__) && !defined (__SUPPORT_P2P__)
    return pdFALSE;
#elif defined ( __SUPPORT_IPV4__ ) && defined ( __SUPPORT_IPV6__ )
	return dhcps_is_running();
#elif defined (__SUPPORT_IPV6__)
    return pdFALSE;
#elif defined (__SUPPORT_IPV4__)
    return dhcps_is_running();
#else
    return pdFALSE;
#endif //!__SUPPORT_IPV6__
}

void usage_dhcpd(void)
{
    printf("\nUsage: DHCP Server\n");

    printf("\x1b[93m" "Name" "\x1b[0m\n");
    printf("\tdhcpd - DHCP Server\n");

    printf("\x1b[93m" "SYNOPSIS" "\x1b[0m\n");
    printf("\tdhcpd [OPTION]...\n");

    printf("\x1b[93m" "DESCRIPTION" "\x1b[0m\n");
    printf("\tDHCP Server\n");

#if defined ( __SUPPORT_P2P__ )
    if (get_run_mode() != WIFI_DEVICE_MODE_EXT_P2P && get_run_mode() != WIFI_DEVICE_MODE_EXT_P2P_STATION && get_run_mode() != WIFI_DEVICE_MODE_EXT_P2P_GO) 
#endif // __SUPPORT_P2P__
    {

        printf("\t\x1b[93m" "boot [on|off]" "\x1b[0m\n");
        printf("\t\tSelect a DHCP server running flag.\n");

        printf("\t\x1b[93m" "start" "\x1b[0m\n");
        printf("\t\tStart DHCP Server\n");

        printf("\t\x1b[93m" "stop" "\x1b[0m\n");
        printf("\t\tStop DHCP Server\n");

        printf("\t\x1b[93m" "range <Start IP ADDRESS> <END IP Address>" "\x1b[0m\n");
        printf("\t\tSet range of IP address list. The max IP Address list size is %d.\n",
                DHCP_IP_ADDRESS_MAX_LIST_SIZE);

        printf("\t\x1b[93m" "lease_time <Integer>" "\x1b[0m\n");
        printf("\t\tSet client lease time(min %d sec. ~ max %d sec.)\n", MIN_DHCP_SERVER_LEASE_TIME, MAX_DHCP_SERVER_LEASE_TIME);

#if defined ( __SUPPORT_MESH_PORTAL__ ) || defined (__SUPPORT_MESH__)
        printf("\t\x1b[93m" "dns <IP Address>" "\x1b[0m\n");
        printf("\t\tSet DNS information for DHCP Server (MESH Mode Only)\n");
#endif // __SUPPORT_MESH_PORTAL__ || __SUPPORT_MESH__
    }

    printf("\t\x1b[93m" "status" "\x1b[0m\n");
    printf("\t\tDisplay status of DHCP Server\n");

    printf("\t\x1b[93m" "lease [1|0]=Print Unassign Flag" "\x1b[0m\n");
    printf("\t\tDispaly IP Lease Table\n");

#if defined (__UNUSED_CODE__)
#if defined ( __SUPPORT_IPV6__ )
    printf("\t\x1b[93m" "-6" "\x1b[0m\n");
    printf("\t\tDHCPv6 Server Commands\n");
    printf("\t\tex) dhcpd -6 start\n");
    printf("\t\t    dhcpd -6 stop\n");
    printf("\t\t    dhcpd -6 range  <Start IPv6 ADDRESS> <END IPv6 Address>\n");
#if defined ( __SUPPORT_MESH_PORTAL__ ) || defined ( __SUPPORT_MESH__ )
    printf("\t\t    dhcpd -6 dns <IPv6 Address>\n");
#endif // __SUPPORT_MESH_PORTAL__ || __SUPPORT_MESH__
    printf("\t\t    dhcpd -6 status\n");
#endif    // __SUPPORT_IPV6__
#endif /* __UNUSED_CODE__ */

    printf("\t\x1b[93m" "help" "\x1b[0m\n");
    printf("\t\tDisplay help\n");

    return ;
}

int setDHCPServerBootStart(int flag)
{
    int ret;

    if (flag) {
        /* DHCP Server ON */
#ifdef RM_MAP_PERSISTANT_W
        ret = RM_MAP_PERSISTANT_W_Write_INT(RM_MAP_PERSISTANT_W_get_ctrl(), ENV_GROUP_SYSCFG,
                                          "USEDHCPD", pdTRUE);
#endif
    } else {
        /* DHCP Server OFF */
#ifdef RM_MAP_PERSISTANT_W
        ret =  RM_MAP_PERSISTANT_W_Erase(RM_MAP_PERSISTANT_W_get_ctrl(), ENV_GROUP_SYSCFG, "USEDHCPD");
#endif
    }

    return ret;
}

int getDHCPServerBootStart(void)
{
    int flag = 0;
#ifdef RM_MAP_PERSISTANT_W
    RM_MAP_PERSISTANT_W_Read_INT(RM_MAP_PERSISTANT_W_get_ctrl(), ENV_GROUP_SYSCFG,
                               "USEDHCPD", &flag);
#endif

    if (flag == -1) {
        flag = 0;
    }

    return flag;
}

unsigned int get_dhcp_server_state(unsigned int iface, unsigned int ver)
{
    RA6W1_UNUSED_ARG(iface);
    RA6W1_UNUSED_ARG(ver);

    return is_dhcp_server_running();
}
#endif /* CFG_WIFI */

/* EOF */
