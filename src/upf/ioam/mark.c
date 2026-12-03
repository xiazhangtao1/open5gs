/* SPDX-License-Identifier: AGPL-3.0-or-later */

#include <netinet/in.h>
#include <pthread.h>

#include "mark.h"
#include "ioam_mark_api.h"

#define IPV4_MIN_HEADER_LEN 20
#define IPV4_FRAGMENT_MASK  0x3fff  /* MF and fragment offset */
#define UDP_HEADER_LEN      8

static pthread_mutex_t ioam_lock = PTHREAD_MUTEX_INITIALIZER;

static uint16_t read_be16(const uint8_t *data)
{
    return ((uint16_t)data[0] << 8) | data[1];
}

void upf_ioam_init(void)
{
    g_usIoamUdpPort = 0;
    g_ulIoamFlag = 1;
}

bool upf_ioam_is_ipv4_udp(const uint8_t *ip, size_t len)
{
    size_t ip_header_len;
    uint16_t ip_len;
    uint16_t udp_len;

    if (!ip || len < IPV4_MIN_HEADER_LEN || (ip[0] >> 4) != 4 ||
        ip[9] != IPPROTO_UDP || (read_be16(ip + 6) & IPV4_FRAGMENT_MASK))
        return false;

    ip_header_len = (ip[0] & 0x0f) * 4;
    ip_len = read_be16(ip + 2);
    if (ip_header_len < IPV4_MIN_HEADER_LEN || ip_len > len ||
        ip_len < ip_header_len + UDP_HEADER_LEN)
        return false;

    udp_len = read_be16(ip + ip_header_len + 4);
    return udp_len >= UDP_HEADER_LEN && udp_len <= ip_len - ip_header_len;
}

void upf_ioam_mark(const char *node_name, uint8_t *ip, size_t len)
{
    if (!upf_ioam_is_ipv4_udp(ip, len))
        return;

    pthread_mutex_lock(&ioam_lock);
    if (g_ulIoamFlag == 1)
        (void)IoamMarkProc(node_name, ip);
    pthread_mutex_unlock(&ioam_lock);
}
