// rvbbit_common.h - Shared definitions for user-mode components
#pragma once
#include <windows.h>
#include <string>
#include <vector>

#define RVBBIT_SERVICE_NAME L"RvbbitSafe"

enum SecurityAction { ALLOW, BLOCK, QUARANTINE };

struct SecurityEvent {
    std::wstring type;
    float severity;
};

struct SecurityDecision {
    SecurityAction action;
    std::wstring reason;
};

struct ProcessBehavior {
    DWORD pid;
    std::vector<float> features;
};