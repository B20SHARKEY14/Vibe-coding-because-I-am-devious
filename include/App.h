#pragma once

#include <winrt/Windows.Foundation.h>
#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Microsoft.UI.Xaml.Controls.h>

namespace winrt
{
    using namespace Windows::Foundation;
    using namespace Microsoft::UI::Xaml;
    using namespace Microsoft::UI::Xaml::Controls;
}

class App
{
public:
    App();
    ~App();

    void Initialize();
    void Run();
    winrt::Window GetWindow() const;

private:
    winrt::Microsoft::UI::Xaml::Application m_app = nullptr;
    winrt::Window m_window = nullptr;
};
