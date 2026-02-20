#include "pch.h"
#include "../include/Pages/LoginPage.h"
#include "../include/Theme.h"

using namespace winrt;
using namespace Microsoft::UI::Xaml;
using namespace Microsoft::UI::Xaml::Controls;
using namespace BB::Themes;
using namespace BB::Pages;

LoginPage::LoginPage()
    : m_userManager(std::make_shared<BB::Auth::UserManager>())
{
    BuildUI();
}

void LoginPage::BuildUI()
{
    // Root grid with background
    Grid rootGrid;
    rootGrid.Background(SolidColorBrush(Colors::Background));

    m_rootPanel = StackPanel();
    m_rootPanel.Spacing(Spacing::Medium);
    m_rootPanel.Padding({ Spacing::XLarge, Spacing::XXLarge, Spacing::XLarge, Spacing::XXLarge });
    m_rootPanel.VerticalAlignment(VerticalAlignment::Center);
    m_rootPanel.HorizontalAlignment(HorizontalAlignment::Center);
    m_rootPanel.MaxWidth(400);

    // Title
    TextBlock titleBlock;
    titleBlock.Text(L"Login");
    titleBlock.FontSize(FontSizes::H2);
    titleBlock.FontWeight(Windows::UI::Text::FontWeights::SemiBold());
    titleBlock.Foreground(SolidColorBrush(Colors::TextPrimary));
    titleBlock.Margin({ 0, 0, 0, Spacing::Large });
    m_rootPanel.Children().Append(titleBlock);

    // Username Label
    TextBlock usernameLabel;
    usernameLabel.Text(L"Username");
    usernameLabel.FontSize(FontSizes::Body);
    usernameLabel.Foreground(SolidColorBrush(Colors::TextSecondary));
    usernameLabel.Margin({ 0, Spacing::Medium, 0, Spacing::Small });
    m_rootPanel.Children().Append(usernameLabel);

    // Username Input
    m_usernameBox = TextBox();
    m_usernameBox.PlaceholderText(L"Enter your username");
    m_usernameBox.Height(Spacing::XXLarge);
    m_usernameBox.FontSize(FontSizes::Body);
    m_usernameBox.Padding({ Spacing::Medium, Spacing::Small, Spacing::Medium, Spacing::Small });
    m_usernameBox.Background(SolidColorBrush(Colors::InputBackground));
    m_usernameBox.Foreground(SolidColorBrush(Colors::TextPrimary));
    m_rootPanel.Children().Append(m_usernameBox);

    // Password Label
    TextBlock passwordLabel;
    passwordLabel.Text(L"Password");
    passwordLabel.FontSize(FontSizes::Body);
    passwordLabel.Foreground(SolidColorBrush(Colors::TextSecondary));
    passwordLabel.Margin({ 0, Spacing::Medium, 0, Spacing::Small });
    m_rootPanel.Children().Append(passwordLabel);

    // Password Input
    m_passwordBox = PasswordBox();
    m_passwordBox.PlaceholderText(L"Enter your password");
    m_passwordBox.Height(Spacing::XXLarge);
    m_passwordBox.Padding({ Spacing::Medium, Spacing::Small, Spacing::Medium, Spacing::Small });
    m_passwordBox.Background(SolidColorBrush(Colors::InputBackground));
    m_passwordBox.Foreground(SolidColorBrush(Colors::TextPrimary));
    m_rootPanel.Children().Append(m_passwordBox);

    // Hint text
    TextBlock hintBlock;
    hintBlock.Text(L"Demo users: admin/admin123, demo/demo123, user/password");
    hintBlock.FontSize(FontSizes::Caption);
    hintBlock.Foreground(SolidColorBrush(Colors::TextTertiary));
    hintBlock.Margin({ 0, Spacing::Small, 0, Spacing::Large });
    m_rootPanel.Children().Append(hintBlock);

    // Login Button
    Button loginButton;
    loginButton.Content(box_value(L"Login"));
    loginButton.FontSize(FontSizes::Body);
    loginButton.Padding({ Spacing::Medium, Spacing::Large, Spacing::Medium, Spacing::Large });
    loginButton.HorizontalAlignment(HorizontalAlignment::Stretch);
    loginButton.Background(SolidColorBrush(Colors::Primary));
    loginButton.Foreground(SolidColorBrush(Colors::TextPrimary));

    loginButton.Click([this](IInspectable const&, RoutedEventArgs const&)
    {
        OnLoginButtonClick();
    });

    m_rootPanel.Children().Append(loginButton);

    rootGrid.Children().Append(m_rootPanel);
}

void LoginPage::OnLoginButtonClick()
{
    if (m_onLoginClick)
    {
        // OPTIMIZED: Use const references to avoid string copies
        const std::string username = winrt::to_string(m_usernameBox.Text());
        const std::string password = winrt::to_string(m_passwordBox.Password());
        
        // Validate using UserManager
        if (username.empty() || password.empty())
        {
            if (m_onErrorNavigate)
            {
                m_onErrorNavigate();
            }
            return;
        }

        // Authenticate against UserManager
        if (m_userManager && m_userManager->AuthenticateUser(username, password))
        {
            m_onLoginClick(username, password);  // Pass by const reference
        }
        else
        {
            if (m_onErrorNavigate)
            {
                m_onErrorNavigate();
            }
        }
    }
}

winrt::UIElement LoginPage::GetContent()
{
    Grid rootGrid;
    rootGrid.Background(SolidColorBrush(Colors::Background));
    rootGrid.Children().Append(m_rootPanel);
    return rootGrid;
}

void LoginPage::OnNavigatedTo()
{
    // Clear fields when navigating to
    m_usernameBox.Text(L"");
    m_passwordBox.Password(L"");
}

void LoginPage::SetOnLoginClick(std::function<void(const std::string&, const std::string&)> callback)
{
    m_onLoginClick = callback;
}

void LoginPage::SetOnErrorNavigate(std::function<void()> callback)
{
    m_onErrorNavigate = callback;
}

std::string LoginPage::GetUsername() const
{
    return winrt::to_string(m_usernameBox.Text());
}

std::string LoginPage::GetPassword() const
{
    return winrt::to_string(m_passwordBox.Password());
}
