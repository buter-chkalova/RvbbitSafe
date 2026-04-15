# deploy_full.ps1 - Deployment script
param([switch]$InstallService = $true)
$ErrorActionPreference = "Stop"
Write-Host "Deploying RvbbitSafe..." -ForegroundColor Cyan

if (-NOT ([Security.Principal.WindowsPrincipal] [Security.Principal.WindowsIdentity]::GetCurrent()).IsInRole([Security.Principal.WindowsBuiltInRole] "Administrator")) {
    Write-Host "Run as Administrator!" -ForegroundColor Red
    exit 1
}

$installDir = "$env:ProgramFiles\RvbbitSafe"
New-Item -ItemType Directory -Force -Path $installDir | Out-Null
Copy-Item "..\src\user\service\rvbbit_service.exe" $installDir -Force -ErrorAction SilentlyContinue

New-Service -Name "RvbbitSafe" -BinaryPathName "$installDir\rvbbit_service.exe" -DisplayName "RvbbitSafe Anti-Ransomware Service" -StartupType Automatic
Start-Service "RvbbitSafe"

Write-Host "Deployment complete." -ForegroundColor Green