#include "pch.h"
#include "../include/Pages/WelcomePage.h"
#include "../include/Theme.h"

using namespace winrt;
using namespace Microsoft::UI::Xaml;
using namespace Microsoft::UI::Xaml::Controls;
using namespace BB::Themes;

WelcomePage::WelcomePage()
{
    BuildUI();
}

void WelcomePage::BuildUI()
{
    // Root grid with background
    Grid rootGrid;
    rootGrid.Background(SolidColorBrush(Colors::Background));

    m_rootPanel = StackPanel();
    m_rootPanel.Spacing(Spacing::Large);
    m_rootPanel.Padding({ Spacing::XLarge, Spacing::XXLarge, Spacing::XLarge, Spacing::XXLarge });
    m_rootPanel.VerticalAlignment(VerticalAlignment::Center);
    m_rootPanel.HorizontalAlignment(HorizontalAlignment::Center);

    // Title
    TextBlock titleBlock;
    titleBlock.Text(L"Welcome to BB-authenticator");
    titleBlock.FontSize(FontSizes::H2);
    titleBlock.FontWeight(Windows::UI::Text::FontWeights::SemiBold());
    titleBlock.TextAlignment(TextAlignment::Center);
    titleBlock.Foreground(SolidColorBrush(Colors::TextPrimary));
    m_rootPanel.Children().Append(titleBlock);

    // Subtitle
    TextBlock subtitleBlock;
    subtitleBlock.Text(L"Secure authentication for your peace of mind");
    subtitleBlock.FontSize(FontSizes::Subtitle);
    subtitleBlock.TextAlignment(TextAlignment::Center);
    subtitleBlock.Foreground(SolidColorBrush(Colors::TextSecondary));
    m_rootPanel.Children().Append(subtitleBlock);

    // Description
    TextBlock descBlock;
    descBlock.Text(L"Get started by clicking continue below");
    descBlock.FontSize(FontSizes::Body);
    descBlock.TextAlignment(TextAlignment::Center);
    descBlock.Foreground(SolidColorBrush(Colors::TextTertiary));
    descBlock.Margin({ Spacing::Small, Spacing::Medium, Spacing::Small, Spacing::Small });
    m_rootPanel.Children().Append(descBlock);

    // Spacer
    TextBlock spacer;
    spacer.Height(Spacing::XLarge);
    m_rootPanel.Children().Append(spacer);

    // Continue Button with improved styling
    Button continueButton;
    continueButton.Content(box_value(L"Continue"));
    continueButton.FontSize(FontSizes::Body);
    continueButton.Padding({ Spacing::XXLarge, Spacing::Large, Spacing::XXLarge, Spacing::Large });
    continueButton.HorizontalAlignment(HorizontalAlignment::Center);
    continueButton.Background(SolidColorBrush(Colors::Primary));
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

winrt::UIElement WelcomePage::GetContent()
{
    Grid rootGrid;
    rootGrid.Background(SolidColorBrush(Colors::Background));
    rootGrid.Children().Append(m_rootPanel);
    return rootGrid;
}

void WelcomePage::OnNavigatedTo()
{
    // Animation or setup when page is shown
}

void WelcomePage::SetOnContinueClick(std::function<void()> callback)
{
    m_onContinueClick = callback;
}
