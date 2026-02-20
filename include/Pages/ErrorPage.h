#pragma once

#include "Page.h"

class ErrorPage : public Page
{
public:
    ErrorPage();
    ~ErrorPage() = default;

    winrt::UIElement GetContent() override;
    void OnNavigatedTo() override;

    void SetOnReturnClick(std::function<void()> callback);
    void SetErrorMessage(const std::string& message);

private:
    void BuildUI();

    winrt::StackPanel m_rootPanel = nullptr;
    winrt::TextBlock m_errorMessageBlock = nullptr;
    std::string m_errorMessage = "Oops! Credentials not found.";
    std::function<void()> m_onReturnClick = nullptr;
};
