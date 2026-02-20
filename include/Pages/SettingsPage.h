#pragma once

#include "Page.h"
#include <string>
#include <functional>

namespace BB::Pages
{
    class SettingsPage : public Page
    {
    public:
        SettingsPage();

        winrt::UIElement GetContent() override;
        void OnNavigatedTo() override;
        void OnNavigatedFrom() override;

        void SetOnBackClick(std::function<void()> callback);

    private:
        void BuildUI();

        winrt::Microsoft::UI::Xaml::Controls::StackPanel m_rootPanel = nullptr;
        std::function<void()> m_onBackClick;
    };
}
