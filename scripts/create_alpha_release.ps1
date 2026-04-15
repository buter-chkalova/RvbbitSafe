# create_alpha_release.ps1
$version = "v0.1.0-alpha"
$releaseDir = "RvbbitSafe-$version"
New-Item -ItemType Directory -Force -Path $releaseDir | Out-Null
Copy-Item "..\src\user\service\rvbbit_service.exe" $releaseDir -ErrorAction SilentlyContinue
Copy-Item "..\scripts\deploy_full.ps1" $releaseDir
Copy-Item "..\tests\ransomware_simulator.exe" $releaseDir -ErrorAction SilentlyContinue
Compress-Archive -Path "$releaseDir\*" -DestinationPath "$releaseDir.zip" -Force
Write-Host "Release package: $releaseDir.zip" -ForegroundColor Green