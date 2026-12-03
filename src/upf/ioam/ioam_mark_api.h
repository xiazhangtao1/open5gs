#ifndef IOAM_RTT_MARK_API_H
#define IOAM_RTT_MARK_API_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

extern uint32_t g_ulIoamFlag;
extern uint16_t g_usIoamUdpPort;

uint32_t IoamMarkProc(const char *pcNodeName, uint8_t *pIpPkt);
uint32_t IoamMarkProcEx(const char *pcNodeName, uint8_t *pIpPkt,
        uint64_t ullTimeInUs);

#ifdef __cplusplus
}
#endif

#endif /* IOAM_RTT_MARK_API_H */
