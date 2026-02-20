#pragma once

#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Microsoft.UI.Xaml.Controls.h>
#include <winrt/Windows.Foundation.h>
#include <memory>

namespace winrt
{
    using namespace Windows::Foundation;
    using namespace Microsoft::UI::Xaml;
    using namespace Microsoft::UI::Xaml::Controls;
}

class PageManager;
class Page;

class MainWindow
{
public:
    MainWindow();
    ~MainWindow();

    winrt::Window GetWindow() const;

private:
    void InitializeWindow();
    void SetupUI();
    void SetupPages();
    void NavigateToPage(const std::string& pageName);

    winrt::Window m_window = nullptr;
    winrt::Grid m_rootGrid = nullptr;
    std::shared_ptr<PageManager> m_pageManager = nullptr;
};
