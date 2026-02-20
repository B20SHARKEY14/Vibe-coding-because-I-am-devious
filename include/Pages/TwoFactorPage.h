#pragma once

#include "Page.h"
#include "../Security/TOTPManager.h"
#include <functional>
#include <memory>

namespace BB::Pages
{
    class TwoFactorPage : public Page
    {
    public:
        TwoFactorPage();

        winrt::UIElement GetContent() override;
        void OnNavigatedTo() override;
        void OnNavigatedFrom() override;

        void SetUsername(const std::string& username);
        void SetOnVerifyClick(std::function<void(std::string)> callback);
        void SetOnCancelClick(std::function<void()> callback);

    private:
        void BuildUI();
        void OnVerifyButtonClick();

        winrt::Microsoft::UI::Xaml::Controls::StackPanel m_rootPanel = nullptr;
        winrt::Microsoft::UI::Xaml::Controls::TextBox m_codeBox = nullptr;
        std::string m_username;
        std::shared_ptr<BB::Security::TOTPManager> m_totp;
        std::function<void(std::string)> m_onVerifyClick;
        std::function<void()> m_onCancelClick;
    };
}
