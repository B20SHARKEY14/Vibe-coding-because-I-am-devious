#pragma once

#include "Page.h"
#include <string>
#include <functional>

namespace BB::Pages
{
    class DashboardPage : public Page
    {
    public:
        DashboardPage();

        winrt::UIElement GetContent() override;
        void OnNavigatedTo() override;
        void OnNavigatedFrom() override;

        void SetUsername(const std::string& username);
        void SetOnSettingsClick(std::function<void()> callback);
        void SetOnLogoutClick(std::function<void()> callback);

    private:
        void BuildUI();

        winrt::Microsoft::UI::Xaml::Controls::StackPanel m_rootPanel = nullptr;
        std::string m_username;
        std::function<void()> m_onSettingsClick;
        std::function<void()> m_onLogoutClick;
    };
}
