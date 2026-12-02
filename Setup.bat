@echo off
setlocal
cd /d "%~dp0"

set GEN_DIR=Intermediate/ProjectFiles
set SLN=dx12_renderer.sln

rem 1) Generate VS projects into Intermediate\ProjectFiles
cmake -S . -B "%GEN_DIR%" -G "Visual Studio 17 2022" -A x64
if errorlevel 1 goto error

rem 2) Write a root .sln that points into Intermediate\ProjectFiles
cmake -D "GEN_DIR=%GEN_DIR%" -D "SLN=%SLN%" -P cmake/RootSolution.cmake
if errorlevel 1 goto error

if /I "%~1"=="--no-open" goto :eof
start "" "%SLN%"
goto :eof

:error
pause
exit /b 1
