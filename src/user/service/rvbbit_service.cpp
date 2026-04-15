// rvbbit_service.cpp - Main RvbbitSafe Windows Service
#include <windows.h>
#include <iostream>
#include <thread>
#include "../../common/rvbbit_common.h"
#include "../neuro_symbolic_engine/engine_core.cpp"
#include "../llm_deception_engine/llm_inference.cpp"
#include "../blockchain_comm/federated_learning.cpp"

SERVICE_STATUS gSvcStatus;
SERVICE_STATUS_HANDLE gSvcStatusHandle;
HANDLE gStopEvent = NULL;
NeuroSymbolicEngine gEngine;
LlmDeceptionEngine gDeception;
FederatedLearningClient gFLClient;

VOID WINAPI SvcMain(DWORD dwArgc, LPTSTR* lpszArgv);
DWORD WINAPI SvcCtrlHandler(DWORD dwControl, DWORD dwEventType, LPVOID lpEventData, LPVOID lpContext);

int wmain(int argc, wchar_t* argv[]) {
    SERVICE_TABLE_ENTRYW DispatchTable[] = {
        { const_cast<LPWSTR>(RVBBIT_SERVICE_NAME), SvcMain },
        { NULL, NULL }
    };
    if (!StartServiceCtrlDispatcherW(DispatchTable)) {
        LogInfo(L"Service failed to start. Error: " + std::to_wstring(GetLastError()));
    }
    return 0;
}

VOID WINAPI SvcMain(DWORD dwArgc, LPTSTR* lpszArgv) {
    gSvcStatusHandle = RegisterServiceCtrlHandlerExW(RVBBIT_SERVICE_NAME, SvcCtrlHandler, NULL);
    if (!gSvcStatusHandle) return;

    gSvcStatus.dwServiceType = SERVICE_WIN32_OWN_PROCESS;
    gSvcStatus.dwCurrentState = SERVICE_START_PENDING;
    SetServiceStatus(gSvcStatusHandle, &gSvcStatus);

    gStopEvent = CreateEventW(NULL, TRUE, FALSE, NULL);
    if (!gStopEvent) {
        gSvcStatus.dwCurrentState = SERVICE_STOPPED;
        SetServiceStatus(gSvcStatusHandle, &gSvcStatus);
        return;
    }

    gEngine.Initialize();
    gDeception.Initialize();
    gFLClient.ConnectToMesh();

    gSvcStatus.dwCurrentState = SERVICE_RUNNING;
    SetServiceStatus(gSvcStatusHandle, &gSvcStatus);

    while (WaitForSingleObject(gStopEvent, 100) == WAIT_TIMEOUT) {
        // Main service loop: monitor, analyze, respond.
    }

    gSvcStatus.dwCurrentState = SERVICE_STOPPED;
    SetServiceStatus(gSvcStatusHandle, &gSvcStatus);
}

DWORD WINAPI SvcCtrlHandler(DWORD dwControl, DWORD dwEventType, LPVOID lpEventData, LPVOID lpContext) {
    switch (dwControl) {
    case SERVICE_CONTROL_STOP:
        gSvcStatus.dwCurrentState = SERVICE_STOP_PENDING;
        SetServiceStatus(gSvcStatusHandle, &gSvcStatus);
        SetEvent(gStopEvent);
        return NO_ERROR;
    default:
        return ERROR_CALL_NOT_IMPLEMENTED;
    }
}