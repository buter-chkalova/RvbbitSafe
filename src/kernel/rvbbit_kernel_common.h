// rvbbit_kernel_common.h - Common definitions for kernel drivers
#pragma once
#include <ntddk.h>

#define RVBBIT_PORT_NAME L"\\RvbbitSafePort"

typedef enum _ALERT_TYPE {
    ALERT_ENTROPY,
    ALERT_CANARY,
    ALERT_BYOVD
} ALERT_TYPE;

BOOLEAN RvbbitIsHighEntropyWrite(PFILE_OBJECT FileObject, ULONG BytesWritten);
BOOLEAN RvbbitIsCanaryFile(PUNICODE_STRING FileName);
VOID RvbbitSendAlertToService(PFILE_OBJECT FileObject, ALERT_TYPE AlertType);
VOID RvbbitTerminateProcessByFileObject(PFILE_OBJECT FileObject);