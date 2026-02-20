#include "pch.h"
#include "../include/Pages/DashboardPage.h"
#include "../include/Theme.h"

using namespace winrt;
using namespace Microsoft::UI::Xaml;
using namespace Microsoft::UI::Xaml::Controls;
using namespace BB::Themes;

DashboardPage::DashboardPage()
{
    BuildUI();
}

void DashboardPage::BuildUI()
{
    // Root grid with background
    Grid rootGrid;
    rootGrid.Background(SolidColorBrush(Colors::Background));

    m_rootPanel = StackPanel();
    m_rootPanel.Spacing(Spacing::Large);
    m_rootPanel.Padding({ Spacing::XLarge, Spacing::Large, Spacing::XLarge, Spacing::Large });

    // Header
    TextBlock headerBlock;
    headerBlock.Text(L"Dashboard");
    headerBlock.FontSize(FontSizes::H1);
    headerBlock.FontWeight(Windows::UI::Text::FontWeights::SemiBold());
    headerBlock.Foreground(SolidColorBrush(Colors::TextPrimary));
    m_rootPanel.Children().Append(headerBlock);

    // Welcome message
    TextBlock welcomeBlock;
    std::string welcomeMsg = "Welcome back, " + m_username + "!";
    welcomeBlock.Text(winrt::to_hstring(welcomeMsg));
    welcomeBlock.FontSize(FontSizes::Body);
    welcomeBlock.Foreground(SolidColorBrush(Colors::TextSecondary));
    m_rootPanel.Children().Append(welcomeBlock);

    // Info section separator
    TextBlock separator1;
    separator1.Height(Spacing::Large);
    m_rootPanel.Children().Append(separator1);

    // User Info Card
    TextBlock userInfoTitle;
    userInfoTitle.Text(L"User Information");
    userInfoTitle.FontSize(FontSizes::Subtitle);
    userInfoTitle.FontWeight(Windows::UI::Text::FontWeights::SemiBold());
    userInfoTitle.Foreground(SolidColorBrush(Colors::Primary));
    m_rootPanel.Children().Append(userInfoTitle);

    // Username display
    TextBlock usernameDisplay;
    std::string userDisplay = "Username: " + m_username;
    usernameDisplay.Text(winrt::to_hstring(userDisplay));
    usernameDisplay.FontSize(FontSizes::Body);
    usernameDisplay.Foreground(SolidColorBrush(Colors::TextTertiary));
    usernameDisplay.Margin({ Spacing::Medium, 0, 0, Spacing::Small });
    m_rootPanel.Children().Append(usernameDisplay);

    // Session status
    TextBlock sessionStatus;
    sessionStatus.Text(L"Status: Active Session");
    sessionStatus.FontSize(FontSizes::Body);
    sessionStatus.Foreground(SolidColorBrush(Colors::Success));
    sessionStatus.Margin({ Spacing::Medium, 0, 0, 0 });
    m_rootPanel.Children().Append(sessionStatus);

    // Separator
    TextBlock separator2;
    separator2.Height(Spacing::XLarge);
    m_rootPanel.Children().Append(separator2);

    // Action buttons section
    TextBlock actionsTitle;
    actionsTitle.Text(L"Actions");
    actionsTitle.FontSize(FontSizes::Subtitle);
    actionsTitle.FontWeight(Windows::UI::Text::FontWeights::SemiBold());
    actionsTitle.Foreground(SolidColorBrush(Colors::Primary));
    m_rootPanel.Children().Append(actionsTitle);

    // Settings button
    Button settingsButton;
    settingsButton.Content(box_value(L"⚙ Settings"));
    settingsButton.FontSize(FontSizes::Body);
    settingsButton.Padding({ Spacing::Large, Spacing::Medium, Spacing::Large, Spacing::Medium });
    settingsButton.HorizontalAlignment(HorizontalAlignment::Stretch);
    settingsButton.Margin({ 0, Spacing::Small, 0, Spacing::Small });
    settingsButton.Background(SolidColorBrush(Colors::Primary));
    settingsButton.Foreground(SolidColorBrush(Colors::TextPrimary));

    settingsButton.Click([this](IInspectable const&, RoutedEventArgs const&)
    {
        if (m_onSettingsClick)
        {
            m_onSettingsClick();
        }
    });

    m_rootPanel.Children().Append(settingsButton);

    // Logout button
    Button logoutButton;
    logoutButton.Content(box_value(L"🚪 Logout"));
    logoutButton.FontSize(FontSizes::Body);
    logoutButton.Padding({ Spacing::Large, Spacing::Medium, Spacing::Large, Spacing::Medium });
    logoutButton.HorizontalAlignment(HorizontalAlignment::Stretch);
    logoutButton.Background(SolidColorBrush(Colors::Error));
    logoutButton.Foreground(SolidColorBrush(Colors::TextPrimary));

    logoutButton.Click([this](IInspectable const&, RoutedEventArgs const&)
    {
        if (m_onLogoutClick)
        {
            m_onLogoutClick();
        }
    });

    m_rootPanel.Children().Append(logoutButton);

    rootGrid.Children().Append(m_rootPanel);
}

winrt::UIElement DashboardPage::GetContent()
{
    Grid rootGrid;
    rootGrid.Background(SolidColorBrush(Colors::Background));
    rootGrid.Children().Append(m_rootPanel);
    return rootGrid;
}

void DashboardPage::OnNavigatedTo()
{
    // Called when page is shown
}

void DashboardPage::OnNavigatedFrom()
{
    // Called when page is hidden
}

void DashboardPage::SetUsername(const std::string& username)
{
    m_username = username;
    BuildUI();
}

void DashboardPage::SetOnSettingsClick(std::function<void()> callback)
{
    m_onSettingsClick = callback;
}

void DashboardPage::SetOnLogoutClick(std::function<void()> callback)
{
    m_onLogoutClick = callback;
}
