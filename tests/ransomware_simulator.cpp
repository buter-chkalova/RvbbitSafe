// ransomware_simulator.cpp - Harmless ransomware simulator
#include <windows.h>
#include <iostream>
#include <fstream>
#include <vector>

void SimulateEncryption(const std::wstring& folder) {
    CreateDirectoryW(folder.c_str(), NULL);
    std::vector<std::wstring> files = { L"doc1.txt", L"spreadsheet.xlsx" };
    for (const auto& file : files) {
        std::wstring path = folder + L"\\" + file;
        std::ofstream f(path, std::ios::binary);
        if (f.is_open()) {
            std::vector<char> data(1024, 0xAA);
            f.write(data.data(), data.size());
            f.close();
            std::wcout << L"Simulated encryption: " << path << std::endl;
        }
    }
}

int wmain() {
    std::wcout << L"RvbbitSafe Ransomware Simulator\n";
    SimulateEncryption(L"C:\\TestData");
    std::wcout << L"Done. Check if RvbbitSafe blocked and recovered.\n";
    return 0;
}