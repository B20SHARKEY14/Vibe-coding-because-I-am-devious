#pragma once

#include "Page.h"
#include "../Auth/UserManager.h"
#include <memory>

namespace BB::Pages
{
    class LoginPage : public Page
    {
    public:
        LoginPage();
        ~LoginPage() = default;

        winrt::UIElement GetContent() override;
        void OnNavigatedTo() override;

        // OPTIMIZED: Use const references to avoid string copies
        void SetOnLoginClick(std::function<void(const std::string&, const std::string&)> callback);
        void SetOnErrorNavigate(std::function<void()> callback);

        std::string GetUsername() const;
        std::string GetPassword() const;

    private:
        void BuildUI();
        void OnLoginButtonClick();

        winrt::StackPanel m_rootPanel = nullptr;
        winrt::TextBox m_usernameBox = nullptr;
        winrt::PasswordBox m_passwordBox = nullptr;
        // OPTIMIZED: Use const references in callback
        std::function<void(const std::string&, const std::string&)> m_onLoginClick = nullptr;
        std::function<void()> m_onErrorNavigate = nullptr;
        std::shared_ptr<BB::Auth::UserManager> m_userManager;
    };
}
