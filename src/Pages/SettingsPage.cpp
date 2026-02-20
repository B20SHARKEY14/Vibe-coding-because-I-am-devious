#include "pch.h"
#include "../include/Pages/SettingsPage.h"
#include "../include/Theme.h"

using namespace winrt;
using namespace Microsoft::UI::Xaml;
using namespace Microsoft::UI::Xaml::Controls;
using namespace BB::Themes;

SettingsPage::SettingsPage()
{
    BuildUI();
}

void SettingsPage::BuildUI()
{
    // Root grid with background
    Grid rootGrid;
    rootGrid.Background(SolidColorBrush(Colors::Background));

    m_rootPanel = StackPanel();
    m_rootPanel.Spacing(Spacing::Large);
    m_rootPanel.Padding({ Spacing::XLarge, Spacing::Large, Spacing::XLarge, Spacing::Large });

    // Header with back button
    StackPanel headerPanel;
    headerPanel.Orientation(Orientation::Horizontal);
    headerPanel.Spacing(Spacing::Medium);

    Button backButton;
    backButton.Content(box_value(L"← Back"));
    backButton.FontSize(FontSizes::Body);
    backButton.Padding({ Spacing::Medium, Spacing::Small, Spacing::Medium, Spacing::Small });
    backButton.Background(SolidColorBrush(Colors::InputBackground));
    backButton.Foreground(SolidColorBrush(Colors::TextPrimary));

    backButton.Click([this](IInspectable const&, RoutedEventArgs const&)
    {
        if (m_onBackClick)
        {
            m_onBackClick();
        }
    });

    headerPanel.Children().Append(backButton);

    TextBlock headerTitle;
    headerTitle.Text(L"Settings");
    headerTitle.FontSize(FontSizes::H1);
    headerTitle.FontWeight(Windows::UI::Text::FontWeights::SemiBold());
    headerTitle.Foreground(SolidColorBrush(Colors::TextPrimary));
    headerTitle.VerticalAlignment(VerticalAlignment::Center);

    headerPanel.Children().Append(headerTitle);
    m_rootPanel.Children().Append(headerPanel);

    // Separator
    TextBlock separator1;
    separator1.Height(Spacing::Large);
    m_rootPanel.Children().Append(separator1);

    // Profile section
    TextBlock profileSection;
    profileSection.Text(L"Profile");
    profileSection.FontSize(FontSizes::Subtitle);
    profileSection.FontWeight(Windows::UI::Text::FontWeights::SemiBold());
    profileSection.Foreground(SolidColorBrush(Colors::Primary));
    m_rootPanel.Children().Append(profileSection);

    // Edit profile option
    TextBlock editProfileOption;
    editProfileOption.Text(L"👤 Edit Profile");
    editProfileOption.FontSize(FontSizes::Body);
    editProfileOption.Foreground(SolidColorBrush(Colors::TextSecondary));
    editProfileOption.Margin({ Spacing::Medium, Spacing::Small, 0, Spacing::Small });
    m_rootPanel.Children().Append(editProfileOption);

    // Change password option
    TextBlock changePasswordOption;
    changePasswordOption.Text(L"🔐 Change Password");
    changePasswordOption.FontSize(FontSizes::Body);
    changePasswordOption.Foreground(SolidColorBrush(Colors::TextSecondary));
    changePasswordOption.Margin({ Spacing::Medium, Spacing::Small, 0, Spacing::Small });
    m_rootPanel.Children().Append(changePasswordOption);

    // Separator
    TextBlock separator2;
    separator2.Height(Spacing::Large);
    m_rootPanel.Children().Append(separator2);

    // Security section
    TextBlock securitySection;
    securitySection.Text(L"Security");
    securitySection.FontSize(FontSizes::Subtitle);
    securitySection.FontWeight(Windows::UI::Text::FontWeights::SemiBold());
    securitySection.Foreground(SolidColorBrush(Colors::Primary));
    m_rootPanel.Children().Append(securitySection);

    // Two-factor auth option
    TextBlock twoFactorOption;
    twoFactorOption.Text(L"🔒 Two-Factor Authentication");
    twoFactorOption.FontSize(FontSizes::Body);
    twoFactorOption.Foreground(SolidColorBrush(Colors::TextSecondary));
    twoFactorOption.Margin({ Spacing::Medium, Spacing::Small, 0, Spacing::Small });
    m_rootPanel.Children().Append(twoFactorOption);

    // Session management option
    TextBlock sessionOption;
    sessionOption.Text(L"📱 Active Sessions");
    sessionOption.FontSize(FontSizes::Body);
    sessionOption.Foreground(SolidColorBrush(Colors::TextSecondary));
    sessionOption.Margin({ Spacing::Medium, Spacing::Small, 0, Spacing::Small });
    m_rootPanel.Children().Append(sessionOption);

    // Separator
    TextBlock separator3;
    separator3.Height(Spacing::Large);
    m_rootPanel.Children().Append(separator3);

    // Preferences section
    TextBlock preferencesSection;
    preferencesSection.Text(L"Preferences");
    preferencesSection.FontSize(FontSizes::Subtitle);
    preferencesSection.FontWeight(Windows::UI::Text::FontWeights::SemiBold());
    preferencesSection.Foreground(SolidColorBrush(Colors::Primary));
    m_rootPanel.Children().Append(preferencesSection);

    // Theme option (future)
    TextBlock themeOption;
    themeOption.Text(L"🎨 Theme - Dark Mode (Current)");
    themeOption.FontSize(FontSizes::Body);
    themeOption.Foreground(SolidColorBrush(Colors::TextSecondary));
    themeOption.Margin({ Spacing::Medium, Spacing::Small, 0, Spacing::Small });
    m_rootPanel.Children().Append(themeOption);

    // Language option
    TextBlock languageOption;
    languageOption.Text(L"🌐 Language - English (US)");
    languageOption.FontSize(FontSizes::Body);
    languageOption.Foreground(SolidColorBrush(Colors::TextSecondary));
    languageOption.Margin({ Spacing::Medium, Spacing::Small, 0, Spacing::Small });
    m_rootPanel.Children().Append(languageOption);

    // Separator
    TextBlock separator4;
    separator4.Height(Spacing::XLarge);
    m_rootPanel.Children().Append(separator4);

    // About section
    TextBlock aboutSection;
    aboutSection.Text(L"About");
    aboutSection.FontSize(FontSizes::Subtitle);
    aboutSection.FontWeight(Windows::UI::Text::FontWeights::SemiBold());
    aboutSection.Foreground(SolidColorBrush(Colors::Primary));
    m_rootPanel.Children().Append(aboutSection);

    // Version info
    TextBlock versionInfo;
    versionInfo.Text(L"BB-authenticator v1.0.0");
    versionInfo.FontSize(FontSizes::Body);
    versionInfo.Foreground(SolidColorBrush(Colors::TextTertiary));
    versionInfo.Margin({ Spacing::Medium, Spacing::Small, 0, 0 });
    m_rootPanel.Children().Append(versionInfo);

    // License info
    TextBlock licenseInfo;
    licenseInfo.Text(L"Licensed under GNU General Public License v3.0");
    licenseInfo.FontSize(FontSizes::Caption);
    licenseInfo.Foreground(SolidColorBrush(Colors::TextTertiary));
    licenseInfo.Margin({ Spacing::Medium, Spacing::Small, 0, Spacing::Small });
    m_rootPanel.Children().Append(licenseInfo);

    rootGrid.Children().Append(m_rootPanel);
}

winrt::UIElement SettingsPage::GetContent()
{
    Grid rootGrid;
    rootGrid.Background(SolidColorBrush(Colors::Background));
    rootGrid.Children().Append(m_rootPanel);
    return rootGrid;
}

void SettingsPage::OnNavigatedTo()
{
    // Called when page is shown
}

void SettingsPage::OnNavigatedFrom()
{
    // Called when page is hidden
}

void SettingsPage::SetOnBackClick(std::function<void()> callback)
{
    m_onBackClick = callback;
}
