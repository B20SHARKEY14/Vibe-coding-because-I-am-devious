#pragma once

#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Microsoft.UI.Xaml.Controls.h>

namespace winrt
{
    using namespace Windows::Foundation;
    using namespace Microsoft::UI::Xaml;
    using namespace Microsoft::UI::Xaml::Controls;
}

class PageManager;

class Page
{
public:
    virtual ~Page() = default;
    virtual winrt::UIElement GetContent() = 0;
    virtual void OnNavigatedTo() {}
    virtual void OnNavigatedFrom() {}
};
