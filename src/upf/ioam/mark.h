/* SPDX-License-Identifier: AGPL-3.0-or-later */

#ifndef UPF_IOAM_MARK_H
#define UPF_IOAM_MARK_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

void upf_ioam_init(void);
bool upf_ioam_is_ipv4_udp(const uint8_t *ip, size_t len);
void upf_ioam_mark(const char *node_name, uint8_t *ip, size_t len);

#endif /* UPF_IOAM_MARK_H */
