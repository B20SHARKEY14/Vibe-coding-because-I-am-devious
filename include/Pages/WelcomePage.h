#pragma once

#include "Page.h"

class WelcomePage : public Page
{
public:
    WelcomePage();
    ~WelcomePage() = default;

    winrt::UIElement GetContent() override;
    void OnNavigatedTo() override;

    void SetOnContinueClick(std::function<void()> callback);

private:
    void BuildUI();

    winrt::StackPanel m_rootPanel = nullptr;
    std::function<void()> m_onContinueClick = nullptr;
};
