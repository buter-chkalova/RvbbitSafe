@echo off
echo Building RvbbitSafe for Windows x64...

:: Set up Visual Studio environment
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat"

:: Build user-mode components (simulated with cl.exe)
cd ..\src\user\service
cl /EHsc /Fe:rvbbit_service.exe rvbbit_service.cpp /I..\..\.. /link
cd ..\neuro_symbolic_engine
cl /EHsc /Fe:engine_core.exe engine_core.cpp /I..\..\.. /link

echo Build completed (kernel drivers require WDK and must be built separately).