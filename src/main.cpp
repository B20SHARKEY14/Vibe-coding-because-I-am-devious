#include "pch.h"
#include "../include/App.h"

int WINAPI WinMain(HINSTANCE, HINSTANCE, PSTR, int)
{
    // Initialize WinRT
    winrt::init_apartment();
    
    // Create and run application
    App app;
    app.Initialize();
    app.Run();
    
    // Run message loop
    MSG msg = {};
    while (GetMessage(&msg, nullptr, 0, 0))
    {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    
    winrt::clear_factory_cache();
    return static_cast<int>(msg.wParam);
}
