#include "pch.h"
#include "../include/App.h"
#include "../include/MainWindow.h"

using namespace winrt;
using namespace Microsoft::UI::Xaml;

App::App()
{
}

App::~App()
{
}

void App::Initialize()
{
    // Create the XAML application
    m_app = Application();
}

void App::Run()
{
    // Create main window
    MainWindow mainWindow;
    m_window = mainWindow.GetWindow();
    m_window.Activate();
}

winrt::Window App::GetWindow() const
{
    return m_window;
}
