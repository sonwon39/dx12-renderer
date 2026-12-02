@echo off
setlocal
chcp 65001 > nul
clang++ -std=c++17 -O1 sources\*.cpp -luser32 -ld3d12 -ldxgi -ldxguid -o build\app.exe && build\app.exe