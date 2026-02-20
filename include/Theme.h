#pragma once

#include <winrt/Windows.UI.h>

namespace BB::Themes
{
    // Color palette
    struct Colors
    {
        // Primary colors
        static constexpr auto Primary = winrt::Windows::UI::Color{ 255, 70, 130, 180 };      // Steel Blue
        static constexpr auto PrimaryLight = winrt::Windows::UI::Color{ 255, 100, 149, 237 }; // Cornflower Blue
        static constexpr auto PrimaryDark = winrt::Windows::UI::Color{ 255, 30, 90, 150 };    // Dark Blue

        // Background colors
        static constexpr auto Background = winrt::Windows::UI::Color{ 255, 15, 15, 35 };       // Dark background
        static constexpr auto Surface = winrt::Windows::UI::Color{ 255, 25, 25, 50 };          // Slightly lighter
        static constexpr auto SurfaceLight = winrt::Windows::UI::Color{ 255, 40, 40, 70 };     // Even lighter

        // Text colors
        static constexpr auto TextPrimary = winrt::Windows::UI::Color{ 255, 255, 255, 255 };     // White
        static constexpr auto TextSecondary = winrt::Windows::UI::Color{ 255, 200, 200, 200 };   // Light gray
        static constexpr auto TextTertiary = winrt::Windows::UI::Color{ 255, 150, 150, 150 };    // Medium gray

        // Status colors
        static constexpr auto Success = winrt::Windows::UI::Color{ 255, 76, 175, 80 };      // Green
        static constexpr auto Error = winrt::Windows::UI::Color{ 255, 244, 67, 54 };        // Red
        static constexpr auto Warning = winrt::Windows::UI::Color{ 255, 255, 152, 0 };      // Orange
        static constexpr auto Info = winrt::Windows::UI::Color{ 255, 33, 150, 243 };        // Blue

        // Input colors
        static constexpr auto InputBackground = winrt::Windows::UI::Color{ 255, 50, 50, 80 };   // Input field bg
        static constexpr auto InputBorder = winrt::Windows::UI::Color{ 255, 100, 120, 180 };    // Input border
    };

    // Typography sizes
    struct FontSizes
    {
        static constexpr double H1 = 56.0;
        static constexpr double H2 = 48.0;
        static constexpr double H3 = 40.0;
        static constexpr double Subtitle = 24.0;
        static constexpr double Body = 16.0;
        static constexpr double Caption = 12.0;
    };

    // Spacing
    struct Spacing
    {
        static constexpr double Tiny = 4.0;
        static constexpr double Small = 8.0;
        static constexpr double Medium = 16.0;
        static constexpr double Large = 24.0;
        static constexpr double XLarge = 32.0;
        static constexpr double XXLarge = 48.0;
    };
}
