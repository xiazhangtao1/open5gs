/*----------------------------------------------------------------------------------

        版权所有 (C), 2026, 中关村泛联移动通信技术创新应用研究院(泛联院)
Copyright (C), 2026, ZGC Institute of Ubiquitous-X Innovation and Applications(X-NET)

----------------------------------------------------------------------------------
文件名称: ioam_mark_api.h
文件版本: 初稿
文件作者: 赵文军
生成日期: 2026-12-03
功能描述: IOAM用于在中间节点进行Mark的功能函数. 以SDK方式提供给中间设备使用.
修改历史:
 1. 2026-12-03, 赵文军, 新建文件
--------------------------------------------------------------------------------- */

#ifndef __IOAM_MARK_API_H__
#define __IOAM_MARK_API_H__

#include <inttypes.h>


#ifdef __cplusplus
extern "C"{
#endif

/*----------------------------------------------------------------------------------
函数名称: UspIoamMarkSetConfig
功能描述: 设置Ioam工作参数
函数参数: uint32_t ulIoamFlags  启用的IOAM功能列表. 当前仅支持RTT插入, 非0代表启用
          uint16_t usUdpPort    IOAM的UDP报文端口号.  0 for default
返回数值: uint32_t
修改历史:
 1. 2026-12-03, 赵文军, 新生成函数
--------------------------------------------------------------------------------- */
uint32_t UspIoamMarkSetConfig(uint32_t ulIoamFlags, uint16_t usUdpPort);


/*----------------------------------------------------------------------------------
函数名称: UspIoamMarkProc
功能描述: 进行IOAM报文Mark处理
          中间设备对于上行/下行报文均需调用, 且使用同一时间源
函数参数: const char *pcNodeName    设备节点名, 不超过7个字符. 例如"RanUP" "RanRLC" "CoreGi" "CoreGn"
          uint8_t    *pIpPkt        IP报文首地址
          uint64_t    ullTimeInUs   时间戳,单位us
                                    0: 函数会自动获取时戳
                                  非0: 调用者给定时戳, 适用于延迟调用的场景
返回数值: uint32_t
修改历史:
 1. 2026-12-03, 赵文军, 新生成函数
--------------------------------------------------------------------------------- */
uint32_t UspIoamMarkProc(const char *pcNodeName, uint8_t *pIpPkt, uint64_t ullTimeInUs);

#ifdef __cplusplus
}
#endif

#endif /* __IOAM_MARK_API_H__ */
