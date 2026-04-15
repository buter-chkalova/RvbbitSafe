// rvbbit_utils.cpp - Utility functions
#include "rvbbit_common.h"
#include <iostream>
#include <sddl.h>

void LogInfo(const std::wstring& msg) {
    std::wcout << L"[RvbbitSafe] " << msg << std::endl;
}

bool IsRunningAsSystem() {
    HANDLE hToken = NULL;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &hToken))
        return false;
    DWORD dwSize = 0;
    GetTokenInformation(hToken, TokenUser, NULL, 0, &dwSize);
    if (dwSize == 0) { CloseHandle(hToken); return false; }
    PTOKEN_USER pTokenUser = (PTOKEN_USER)LocalAlloc(LPTR, dwSize);
    if (!GetTokenInformation(hToken, TokenUser, pTokenUser, dwSize, &dwSize)) {
        LocalFree(pTokenUser); CloseHandle(hToken); return false;
    }
    CloseHandle(hToken);
    LPWSTR pSidString = NULL;
    ConvertSidToStringSidW(pTokenUser->User.Sid, &pSidString);
    LocalFree(pTokenUser);
    bool isSystem = (pSidString && wcscmp(pSidString, L"S-1-5-18") == 0);
    LocalFree(pSidString);
    return isSystem;
}