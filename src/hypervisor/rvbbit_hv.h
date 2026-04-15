// rvbbit_hv.h - Hypervisor Pre-Execution Control Header
#pragma once
#include <windows.h>
#include <WinHvPlatform.h>

#ifdef __cplusplus
extern "C" {
#endif

HRESULT RvbbitHvInitialize(VOID);
HRESULT RvbbitHvVerifyProcess(WHV_PARTITION_HANDLE Partition, UINT32 VpIndex);
VOID RvbbitHvCleanup(VOID);

#ifdef __cplusplus
}
#endif