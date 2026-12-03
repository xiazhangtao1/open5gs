/* SPDX-License-Identifier: AGPL-3.0-or-later */

#include <netinet/in.h>

#include "mark.h"
#include "ioam_mark_api.h"

#define IPV4_HEADER_LEN     20
#define IPV4_FRAGMENT_MASK  0x3fff  /* MF and fragment offset */
#define UDP_HEADER_LEN      8

static uint16_t read_be16(const uint8_t *data)
{
    return ((uint16_t)data[0] << 8) | data[1];
}

void upf_ioam_init(void)
{
    (void)UspIoamMarkSetConfig(1, 0);
}

bool upf_ioam_is_ipv4_udp(const uint8_t *ip, size_t len)
{
    uint16_t ip_len;
    uint16_t udp_len;

    /* The SDK locates UDP immediately after the base IPv4 header. */
    if (!ip || len < IPV4_HEADER_LEN + UDP_HEADER_LEN || ip[0] != 0x45 ||
        ip[9] != IPPROTO_UDP || (read_be16(ip + 6) & IPV4_FRAGMENT_MASK))
        return false;

    ip_len = read_be16(ip + 2);
    if (ip_len > len || ip_len < IPV4_HEADER_LEN + UDP_HEADER_LEN)
        return false;

    udp_len = read_be16(ip + IPV4_HEADER_LEN + 4);
    return udp_len >= UDP_HEADER_LEN && udp_len <= ip_len - IPV4_HEADER_LEN;
}

void upf_ioam_mark(const char *node_name, uint8_t *ip, size_t len)
{
    if (!upf_ioam_is_ipv4_udp(ip, len))
        return;

    (void)UspIoamMarkProc(node_name, ip, 0);
}
