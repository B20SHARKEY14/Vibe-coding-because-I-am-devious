#include "pch.h"
#include "../include/Pages/ErrorPage.h"
#include "../include/Theme.h"

using namespace winrt;
using namespace Microsoft::UI::Xaml;
using namespace Microsoft::UI::Xaml::Controls;
using namespace BB::Themes;

ErrorPage::ErrorPage()
{
    BuildUI();
}

void ErrorPage::BuildUI()
{
    // Root grid with background
    Grid rootGrid;
    rootGrid.Background(SolidColorBrush(Colors::Background));

    m_rootPanel = StackPanel();
    m_rootPanel.Spacing(Spacing::Large);
    m_rootPanel.Padding({ Spacing::XLarge, Spacing::XXLarge, Spacing::XLarge, Spacing::XXLarge });
    m_rootPanel.VerticalAlignment(VerticalAlignment::Center);
    m_rootPanel.HorizontalAlignment(HorizontalAlignment::Center);

    // Error Icon (using emoji)
    TextBlock errorIcon;
    errorIcon.Text(L"❌");
    errorIcon.FontSize(FontSizes::H1);
    errorIcon.TextAlignment(TextAlignment::Center);
    m_rootPanel.Children().Append(errorIcon);

    // Title
    TextBlock titleBlock;
    titleBlock.Text(L"Oops!");
    titleBlock.FontSize(FontSizes::H2);
    titleBlock.FontWeight(Windows::UI::Text::FontWeights::SemiBold());
    titleBlock.TextAlignment(TextAlignment::Center);
    titleBlock.Foreground(SolidColorBrush(Colors::Error));
    m_rootPanel.Children().Append(titleBlock);

    // Error Message
    m_errorMessageBlock = TextBlock();
    m_errorMessageBlock.Text(winrt::to_hstring(m_errorMessage));
    m_errorMessageBlock.FontSize(FontSizes::Subtitle);
    m_errorMessageBlock.TextAlignment(TextAlignment::Center);
    m_errorMessageBlock.TextWrapping(TextWrapping::Wrap);
    m_errorMessageBlock.Foreground(SolidColorBrush(Colors::TextSecondary));
    m_errorMessageBlock.Margin({ 0, Spacing::Medium, 0, Spacing::Large });
    m_rootPanel.Children().Append(m_errorMessageBlock);

    // Additional hint text
    TextBlock hintBlock;
    hintBlock.Text(L"Invalid username or password. Please try again.");
    hintBlock.FontSize(FontSizes::Body);
    hintBlock.TextAlignment(TextAlignment::Center);
    hintBlock.Foreground(SolidColorBrush(Colors::TextTertiary));
    m_rootPanel.Children().Append(hintBlock);

    // Spacer
    TextBlock spacer;
    spacer.Height(Spacing::Large);
    m_rootPanel.Children().Append(spacer);

    // Return Button
    Button returnButton;
    returnButton.Content(box_value(L"Try Again"));
    returnButton.FontSize(FontSizes::Body);
    returnButton.Padding({ Spacing::XLarge, Spacing::Large, Spacing::XLarge, Spacing::Large });
    returnButton.HorizontalAlignment(HorizontalAlignment::Center);
    returnButton.Background(SolidColorBrush(Colors::Error));
    returnButton.Foreground(SolidColorBrush(Colors::TextPrimary));

    returnButton.Click([this](IInspectable const&, RoutedEventArgs const&)
    {
        if (m_onReturnClick)
        {
            m_onReturnClick();
        }
    });

    m_rootPanel.Children().Append(returnButton);

    rootGrid.Children().Append(m_rootPanel);
}

winrt::UIElement ErrorPage::GetContent()
{
    Grid rootGrid;
    rootGrid.Background(SolidColorBrush(Colors::Background));
    rootGrid.Children().Append(m_rootPanel);
    return rootGrid;
}

void ErrorPage::OnNavigatedTo()
{
    // Update error message if changed
    m_errorMessageBlock.Text(winrt::to_hstring(m_errorMessage));
}

void ErrorPage::SetOnReturnClick(std::function<void()> callback)
{
    m_onReturnClick = callback;
}

void ErrorPage::SetErrorMessage(const std::string& message)
{
    m_errorMessage = message;
    if (m_errorMessageBlock)
    {
        m_errorMessageBlock.Text(winrt::to_hstring(m_errorMessage));
    }
}
