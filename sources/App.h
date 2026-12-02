#pragma once

#include <windows.h>
#include <d3d12.h>
#include <dxgi1_6.h>
#include <wrl.h>
#include <cstdio>
#include <string>

class App{
public:
    HWND g_hwnd;
    std::wstring wcName = L"dx12";
    std::wstring windowName = L"dx12-renderer";
    HINSTANCE inst;

    const int W = 1280, H = 720;    
  
public:
    bool InitWindow();
    bool Run();
    bool InitDevice();

public:
    static LRESULT CALLBACK MainProc(HWND hWnd, UINT msg, WPARAM wp, LPARAM lp);
};