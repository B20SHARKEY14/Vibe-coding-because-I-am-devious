#pragma once

#include "Page.h"

class SuccessPage : public Page
{
public:
    SuccessPage();
    ~SuccessPage() = default;

    winrt::UIElement GetContent() override;
    void OnNavigatedTo() override;

    void SetOnContinueClick(std::function<void()> callback);
    void SetUsername(const std::string& username);

private:
    void BuildUI();

    winrt::StackPanel m_rootPanel = nullptr;
    std::string m_username = "User";
    std::function<void()> m_onContinueClick = nullptr;
};
