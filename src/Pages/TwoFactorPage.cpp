#include "pch.h"
#include "../include/Pages/TwoFactorPage.h"
#include "../include/Theme.h"

using namespace winrt;
using namespace Microsoft::UI::Xaml;
using namespace Microsoft::UI::Xaml::Controls;
using namespace BB::Themes;
using namespace BB::Pages;

TwoFactorPage::TwoFactorPage()
    : m_totp(std::make_shared<BB::Security::TOTPManager>())
{
    BuildUI();
}

void TwoFactorPage::BuildUI()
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
    titleBlock.Text(L"Two-Factor Authentication");
    titleBlock.FontSize(FontSizes::H2);
    titleBlock.FontWeight(Windows::UI::Text::FontWeights::SemiBold());
    titleBlock.Foreground(SolidColorBrush(Colors::TextPrimary));
    titleBlock.Margin({ 0, 0, 0, Spacing::Large });
    m_rootPanel.Children().Append(titleBlock);

    // Description
    TextBlock descBlock;
    descBlock.Text(L"Enter the 6-digit code from your authenticator app");
    descBlock.FontSize(FontSizes::Body);
    descBlock.Foreground(SolidColorBrush(Colors::TextSecondary));
    descBlock.TextWrapping(TextWrapping::Wrap);
    descBlock.Margin({ 0, 0, 0, Spacing::Large });
    m_rootPanel.Children().Append(descBlock);

    // Code Label
    TextBlock codeLabel;
    codeLabel.Text(L"Authentication Code");
    codeLabel.FontSize(FontSizes::Body);
    codeLabel.Foreground(SolidColorBrush(Colors::TextSecondary));
    codeLabel.Margin({ 0, Spacing::Medium, 0, Spacing::Small });
    m_rootPanel.Children().Append(codeLabel);

    // Code Input
    m_codeBox = TextBox();
    m_codeBox.PlaceholderText(L"000000");
    m_codeBox.Height(Spacing::XXLarge);
    m_codeBox.FontSize(FontSizes::Body);
    m_codeBox.Padding({ Spacing::Medium, Spacing::Small, Spacing::Medium, Spacing::Small });
    m_codeBox.Background(SolidColorBrush(Colors::InputBackground));
    m_codeBox.Foreground(SolidColorBrush(Colors::TextPrimary));
    m_codeBox.MaxLength(6);
    m_codeBox.InputScope(Microsoft::UI::Xaml::Input::InputScopeNameValue::NumericPin);
    m_rootPanel.Children().Append(m_codeBox);

    // Info text
    TextBlock infoBlock;
    infoBlock.Text(L"Code refreshes every 30 seconds");
    infoBlock.FontSize(FontSizes::Caption);
    infoBlock.Foreground(SolidColorBrush(Colors::TextTertiary));
    infoBlock.Margin({ 0, Spacing::Small, 0, Spacing::Large });
    m_rootPanel.Children().Append(infoBlock);

    // Verify Button
    Button verifyButton;
    verifyButton.Content(box_value(L"Verify"));
    verifyButton.FontSize(FontSizes::Body);
    verifyButton.Padding({ Spacing::XLarge, Spacing::Large, Spacing::XLarge, Spacing::Large });
    verifyButton.HorizontalAlignment(HorizontalAlignment::Stretch);
    verifyButton.Background(SolidColorBrush(Colors::Primary));
    verifyButton.Foreground(SolidColorBrush(Colors::TextPrimary));

    verifyButton.Click([this](IInspectable const&, RoutedEventArgs const&)
    {
        OnVerifyButtonClick();
    });

    m_rootPanel.Children().Append(verifyButton);

    // Spacer
    TextBlock spacer;
    spacer.Height(Spacing::Small);
    m_rootPanel.Children().Append(spacer);

    // Cancel Button
    Button cancelButton;
    cancelButton.Content(box_value(L"Cancel"));
    cancelButton.FontSize(FontSizes::Body);
    cancelButton.Padding({ Spacing::XLarge, Spacing::Large, Spacing::XLarge, Spacing::Large });
    cancelButton.HorizontalAlignment(HorizontalAlignment::Stretch);
    cancelButton.Background(SolidColorBrush(Colors::InputBackground));
    cancelButton.Foreground(SolidColorBrush(Colors::TextSecondary));

    cancelButton.Click([this](IInspectable const&, RoutedEventArgs const&)
    {
        m_codeBox.Text(L"");
        if (m_onCancelClick)
        {
            m_onCancelClick();
        }
    });

    m_rootPanel.Children().Append(cancelButton);

    rootGrid.Children().Append(m_rootPanel);
}

void TwoFactorPage::OnVerifyButtonClick()
{
    std::string code = winrt::to_string(m_codeBox.Text());

    if (code.empty() || code.length() != 6)
    {
        // Show error - code must be 6 digits
        return;
    }

    if (m_onVerifyClick)
    {
        m_onVerifyClick(code);
    }
}

winrt::UIElement TwoFactorPage::GetContent()
{
    Grid rootGrid;
    rootGrid.Background(SolidColorBrush(Colors::Background));
    rootGrid.Children().Append(m_rootPanel);
    return rootGrid;
}

void TwoFactorPage::OnNavigatedTo()
{
    // Clear code input when page is shown
    m_codeBox.Text(L"");
}

void TwoFactorPage::OnNavigatedFrom()
{
    // Cleanup
}

void TwoFactorPage::SetUsername(const std::string& username)
{
    m_username = username;
}

void TwoFactorPage::SetOnVerifyClick(std::function<void(std::string)> callback)
{
    m_onVerifyClick = callback;
}

void TwoFactorPage::SetOnCancelClick(std::function<void()> callback)
{
    m_onCancelClick = callback;
}
