#include "App.h"

bool App::InitWindow()
{
    inst = GetModuleHandleW(nullptr);
    
    WNDCLASSW wc={};
    wc.lpfnWndProc = MainProc;
    wc.hInstance = inst;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.lpszClassName = wcName.c_str();
    RegisterClassW(&wc);

    RECT rc = {0, 0, W, H};
    AdjustWindowRect(&rc, WS_OVERLAPPEDWINDOW, FALSE);

    g_hwnd = CreateWindowW(wcName.c_str(), windowName.c_str(), WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, 
        rc.right-rc.left, rc.bottom - rc.top, 
        nullptr, nullptr, inst, nullptr);

    ShowWindow(g_hwnd, SW_SHOW);
    GetClientRect(g_hwnd, &rc);
    printf("client %ld %ld\n", rc.right, rc.bottom);

    return true;
}
bool App::InitDevice(){
    return true;
}

bool App::Run(){
    MSG msg;
    while(PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)){
        if(msg.message == WM_QUIT) return false;
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    
    return true;
}

LRESULT CALLBACK App::MainProc(HWND hWnd, UINT msg, WPARAM wp, LPARAM lp){
    if(msg == WM_DESTROY){
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hWnd, msg, wp, lp);
}

