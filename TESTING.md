# RvbbitSafe Alpha Testing Guide

Thank you for participating in the alpha testing of RvbbitSafe! This guide will help you set up a safe environment and test the core defenses.

## ⚠️ Critical Safety Warning
This is an **alpha research prototype**. It includes kernel drivers. **NEVER** test it on your primary machine. Use a dedicated virtual machine or test hardware only.

## Test Environment Setup
1.  **VM**: Create a Windows 11 VM (Build 26100+) with at least 4 GB RAM and 2 CPU cores.
2.  **Enable VBS/HVCI**: In an Admin PowerShell, run: `Set-ItemProperty -Path "HKLM:\System\CurrentControlSet\Control\DeviceGuard" -Name "EnableVirtualizationBasedSecurity" -Value 1` and reboot.
3.  **Disable Secure Boot (for driver testing)**: In the VM settings, temporarily disable Secure Boot to allow loading test-signed drivers.
4.  **Install Dependencies**: Visual C++ Redistributables and .NET Runtime.

## Deployment Steps
1.  Download the `RvbbitSafe-alpha.zip` from the [Releases](https://github.com/YourUsername/RvbbitSafe/releases) page.
2.  Extract to `C:\RvbbitSafe`.
3.  Run `deploy_full.ps1` as Administrator. It will install the drivers and start the service.

## Testing the Defenses
1.  **Run the Ransomware Simulator**: Execute `tests/ransomware_simulator.exe`.
2.  **Observe**: The simulator will attempt to encrypt dummy files in `C:\TestData`. RvbbitSafe should terminate the process and display an alert.
3.  **Check Recovery**: After the simulation, check the `C:\TestData` folder. The original files should be instantly recovered.

## Reporting Issues
Please report any bugs or false positives on our GitHub Issues page. Include your Windows build number and steps to reproduce.