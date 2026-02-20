#pragma once

#include <winrt/Microsoft.UI.Xaml.h>
#include <winrt/Microsoft.UI.Xaml.Media.Animation.h>

namespace BB::Animation
{
    class AnimationHelper
    {
    public:
        // Fade animations
        static void FadeIn(
            winrt::Microsoft::UI::Xaml::UIElement const& element,
            double durationMs = 300);

        static void FadeOut(
            winrt::Microsoft::UI::Xaml::UIElement const& element,
            double durationMs = 300);

        // Slide animations - OPTIMIZED for performance
        static void SlideInFromRight(
            winrt::Microsoft::UI::Xaml::UIElement const& element,
            double durationMs = 400);

        static void SlideOutToLeft(
            winrt::Microsoft::UI::Xaml::UIElement const& element,
            double durationMs = 400);

        static void SlideInFromLeft(
            winrt::Microsoft::UI::Xaml::UIElement const& element,
            double durationMs = 400);

        static void SlideOutToRight(
            winrt::Microsoft::UI::Xaml::UIElement const& element,
            double durationMs = 400);

        // Scale animations
        static void ScaleIn(
            winrt::Microsoft::UI::Xaml::UIElement const& element,
            double durationMs = 300);

        static void ScaleOut(
            winrt::Microsoft::UI::Xaml::UIElement const& element,
            double durationMs = 300);

        // Cache management for performance (optional, manual control)
        static void ClearAnimationCache();

    private:
        // Helper function to create storyboard
        static winrt::Microsoft::UI::Xaml::Media::Animation::Storyboard CreateStoryboard(
            winrt::Microsoft::UI::Xaml::UIElement const& element,
            double durationMs);
        
        // Fast-path helpers to reduce allocations (inline-friendly)
        static inline winrt::Microsoft::UI::Xaml::Media::Animation::TimeSpan MsDurationToTimeSpan(double ms)
        {
            winrt::Microsoft::UI::Xaml::Media::Animation::TimeSpan ts;
            ts.count = static_cast<long long>(ms * 10000);  // Convert ms to 100ns units
            return ts;
        }
    };
}
