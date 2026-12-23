@echo off
setlocal
cd /d "%~dp0"

where cl.exe >nul 2>&1
if not errorlevel 1 goto msvc
set "DEV=%ProgramFiles%\Microsoft Visual Studio\2022\Community\Common7\Tools\VsDevCmd.bat"
if exist "%DEV%" call "%DEV%" -no_logo -arch=x64
where cl.exe >nul 2>&1
if not errorlevel 1 goto msvc
where g++.exe >nul 2>&1
if not errorlevel 1 goto gcc
echo C++ compiler not found. Please check Visual Studio C++ or g++.
goto failed

:msvc
cl /nologo /EHsc /utf-8 main.cpp /Fe:campus.exe
if errorlevel 1 goto failed
goto run

:gcc
g++ -std=c++11 -finput-charset=UTF-8 -fexec-charset=UTF-8 main.cpp -o campus.exe
if errorlevel 1 goto failed

:run
chcp 65001 >nul
campus.exe
if errorlevel 1 goto failed
exit /b 0

:failed
pause
exit /b 1
