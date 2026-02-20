#include "pch.h"
#include "../include/Pages/SuccessPage.h"
#include "../include/Theme.h"

using namespace winrt;
using namespace Microsoft::UI::Xaml;
using namespace Microsoft::UI::Xaml::Controls;
using namespace BB::Themes;

SuccessPage::SuccessPage()
{
    BuildUI();
}

void SuccessPage::BuildUI()
{
    // Root grid with background
    Grid rootGrid;
    rootGrid.Background(SolidColorBrush(Colors::Background));

    m_rootPanel = StackPanel();
    m_rootPanel.Spacing(Spacing::Large);
    m_rootPanel.Padding({ Spacing::XLarge, Spacing::XXLarge, Spacing::XLarge, Spacing::XXLarge });
    m_rootPanel.VerticalAlignment(VerticalAlignment::Center);
    m_rootPanel.HorizontalAlignment(HorizontalAlignment::Center);

    // Success Icon (using emoji)
    TextBlock successIcon;
    successIcon.Text(L"✅");
    successIcon.FontSize(FontSizes::H1);
    successIcon.TextAlignment(TextAlignment::Center);
    m_rootPanel.Children().Append(successIcon);

    // Title
    TextBlock titleBlock;
    titleBlock.Text(L"Success!");
    titleBlock.FontSize(FontSizes::H2);
    titleBlock.FontWeight(Windows::UI::Text::FontWeights::SemiBold());
    titleBlock.TextAlignment(TextAlignment::Center);
    titleBlock.Foreground(SolidColorBrush(Colors::Success));
    m_rootPanel.Children().Append(titleBlock);

    // Welcome Message
    TextBlock welcomeBlock;
    std::string message = "Welcome, " + m_username + "!";
    welcomeBlock.Text(winrt::to_hstring(message));
    welcomeBlock.FontSize(FontSizes::Subtitle);
    welcomeBlock.TextAlignment(TextAlignment::Center);
    welcomeBlock.Foreground(SolidColorBrush(Colors::TextSecondary));
    m_rootPanel.Children().Append(welcomeBlock);

    // Status Message
    TextBlock statusBlock;
    statusBlock.Text(L"Your authentication was successful.");
    statusBlock.FontSize(FontSizes::Body);
    statusBlock.TextAlignment(TextAlignment::Center);
    statusBlock.Foreground(SolidColorBrush(Colors::TextTertiary));
    statusBlock.Margin({ 0, Spacing::Small, 0, Spacing::Large });
    m_rootPanel.Children().Append(statusBlock);

    // Session info
    TextBlock sessionBlock;
    sessionBlock.Text(L"You are now authenticated and ready to go.");
    sessionBlock.FontSize(FontSizes::Body);
    sessionBlock.TextAlignment(TextAlignment::Center);
    sessionBlock.Foreground(SolidColorBrush(Colors::TextTertiary));
    m_rootPanel.Children().Append(sessionBlock);

    // Spacer
    TextBlock spacer;
    spacer.Height(Spacing::Large);
    m_rootPanel.Children().Append(spacer);

    // Continue Button
    Button continueButton;
    continueButton.Content(box_value(L"Continue to Dashboard"));
    continueButton.FontSize(FontSizes::Body);
    continueButton.Padding({ Spacing::XLarge, Spacing::Large, Spacing::XLarge, Spacing::Large });
    continueButton.HorizontalAlignment(HorizontalAlignment::Center);
    continueButton.Background(SolidColorBrush(Colors::Success));
    continueButton.Foreground(SolidColorBrush(Colors::TextPrimary));

    continueButton.Click([this](IInspectable const&, RoutedEventArgs const&)
    {
        if (m_onContinueClick)
        {
            m_onContinueClick();
        }
    });

    m_rootPanel.Children().Append(continueButton);

    rootGrid.Children().Append(m_rootPanel);
}

winrt::UIElement SuccessPage::GetContent()
{
    Grid rootGrid;
    rootGrid.Background(SolidColorBrush(Colors::Background));
    rootGrid.Children().Append(m_rootPanel);
    return rootGrid;
}

void SuccessPage::OnNavigatedTo()
{
    // Animation or setup when page is shown
}

void SuccessPage::SetOnContinueClick(std::function<void()> callback)
{
    m_onContinueClick = callback;
}

void SuccessPage::SetUsername(const std::string& username)
{
    m_username = username;
    // Rebuild to update message
    BuildUI();
}
