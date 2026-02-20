#include "pch.h"
#include "../include/Animation/AnimationHelper.h"

using namespace winrt;
using namespace Microsoft::UI::Xaml;
using namespace Microsoft::UI::Xaml::Media;
using namespace Microsoft::UI::Xaml::Media::Animation;

namespace BB::Animation
{
    // Optimized storyboard creation - inline function converted to use helper
    Storyboard AnimationHelper::CreateStoryboard(const UIElement& element, double durationMs)
    {
        Storyboard sb;
        sb.Duration(MsDurationToTimeSpan(durationMs));  // OPTIMIZED: Use inline helper
        return sb;
    }

    void AnimationHelper::ClearAnimationCache()
    {
        // Stub for cache management - WinRT animation objects are managed by the framework.
        // This method is provided for potential future optimizations.
    }

    void AnimationHelper::FadeIn(const UIElement& element, double durationMs)
    {
        auto sb = CreateStoryboard(element, durationMs);

        auto fadeAnimation = DoubleAnimation();
        fadeAnimation.From(box_value(0.0));
        fadeAnimation.To(box_value(1.0));
        fadeAnimation.Duration(sb.Duration());
        fadeAnimation.EasingFunction(QuadraticEase());

        Storyboard::SetTarget(fadeAnimation, element);
        Storyboard::SetTargetProperty(fadeAnimation, L"Opacity");

        sb.Children().Append(fadeAnimation);
        sb.Begin();
    }

    void AnimationHelper::FadeOut(const UIElement& element, double durationMs)
    {
        auto sb = CreateStoryboard(element, durationMs);

        auto fadeAnimation = DoubleAnimation();
        fadeAnimation.From(box_value(1.0));
        fadeAnimation.To(box_value(0.0));
        fadeAnimation.Duration(sb.Duration());
        fadeAnimation.EasingFunction(QuadraticEase());

        Storyboard::SetTarget(fadeAnimation, element);
        Storyboard::SetTargetProperty(fadeAnimation, L"Opacity");

        sb.Children().Append(fadeAnimation);
        sb.Begin();
    }

    void AnimationHelper::SlideInFromRight(const UIElement& element, double durationMs)
    {
        auto sb = CreateStoryboard(element, durationMs);

        // Create transform if it doesn't exist
        auto compositeTransform = CompositeTransform();
        element.RenderTransform(compositeTransform);

        auto slideAnimation = DoubleAnimation();
        slideAnimation.From(box_value(400.0));
        slideAnimation.To(box_value(0.0));
        slideAnimation.Duration(sb.Duration());
        slideAnimation.EasingFunction(CubicEase());

        Storyboard::SetTarget(slideAnimation, compositeTransform);
        Storyboard::SetTargetProperty(slideAnimation, L"TranslateX");

        // Fade in at the same time
        auto fadeAnimation = DoubleAnimation();
        fadeAnimation.From(box_value(0.0));
        fadeAnimation.To(box_value(1.0));
        fadeAnimation.Duration(sb.Duration());
        fadeAnimation.EasingFunction(QuadraticEase());

        Storyboard::SetTarget(fadeAnimation, element);
        Storyboard::SetTargetProperty(fadeAnimation, L"Opacity");

        sb.Children().Append(slideAnimation);
        sb.Children().Append(fadeAnimation);
        sb.Begin();
    }

    void AnimationHelper::SlideOutToLeft(const UIElement& element, double durationMs)
    {
        auto sb = CreateStoryboard(element, durationMs);

        // Create transform if it doesn't exist
        auto compositeTransform = CompositeTransform();
        element.RenderTransform(compositeTransform);

        auto slideAnimation = DoubleAnimation();
        slideAnimation.From(box_value(0.0));
        slideAnimation.To(box_value(-400.0));
        slideAnimation.Duration(sb.Duration());
        slideAnimation.EasingFunction(CubicEase());

        Storyboard::SetTarget(slideAnimation, compositeTransform);
        Storyboard::SetTargetProperty(slideAnimation, L"TranslateX");

        // Fade out at the same time
        auto fadeAnimation = DoubleAnimation();
        fadeAnimation.From(box_value(1.0));
        fadeAnimation.To(box_value(0.0));
        fadeAnimation.Duration(sb.Duration());
        fadeAnimation.EasingFunction(QuadraticEase());

        Storyboard::SetTarget(fadeAnimation, element);
        Storyboard::SetTargetProperty(fadeAnimation, L"Opacity");

        sb.Children().Append(slideAnimation);
        sb.Children().Append(fadeAnimation);
        sb.Begin();
    }

    void AnimationHelper::SlideInFromLeft(const UIElement& element, double durationMs)
    {
        auto sb = CreateStoryboard(element, durationMs);

        auto compositeTransform = CompositeTransform();
        element.RenderTransform(compositeTransform);

        auto slideAnimation = DoubleAnimation();
        slideAnimation.From(box_value(-400.0));
        slideAnimation.To(box_value(0.0));
        slideAnimation.Duration(sb.Duration());
        slideAnimation.EasingFunction(CubicEase());

        Storyboard::SetTarget(slideAnimation, compositeTransform);
        Storyboard::SetTargetProperty(slideAnimation, L"TranslateX");

        auto fadeAnimation = DoubleAnimation();
        fadeAnimation.From(box_value(0.0));
        fadeAnimation.To(box_value(1.0));
        fadeAnimation.Duration(sb.Duration());
        fadeAnimation.EasingFunction(QuadraticEase());

        Storyboard::SetTarget(fadeAnimation, element);
        Storyboard::SetTargetProperty(fadeAnimation, L"Opacity");

        sb.Children().Append(slideAnimation);
        sb.Children().Append(fadeAnimation);
        sb.Begin();
    }

    void AnimationHelper::SlideOutToRight(const UIElement& element, double durationMs)
    {
        auto sb = CreateStoryboard(element, durationMs);

        auto compositeTransform = CompositeTransform();
        element.RenderTransform(compositeTransform);

        auto slideAnimation = DoubleAnimation();
        slideAnimation.From(box_value(0.0));
        slideAnimation.To(box_value(400.0));
        slideAnimation.Duration(sb.Duration());
        slideAnimation.EasingFunction(CubicEase());

        Storyboard::SetTarget(slideAnimation, compositeTransform);
        Storyboard::SetTargetProperty(slideAnimation, L"TranslateX");

        auto fadeAnimation = DoubleAnimation();
        fadeAnimation.From(box_value(1.0));
        fadeAnimation.To(box_value(0.0));
        fadeAnimation.Duration(sb.Duration());
        fadeAnimation.EasingFunction(QuadraticEase());

        Storyboard::SetTarget(fadeAnimation, element);
        Storyboard::SetTargetProperty(fadeAnimation, L"Opacity");

        sb.Children().Append(slideAnimation);
        sb.Children().Append(fadeAnimation);
        sb.Begin();
    }

    void AnimationHelper::ScaleIn(const UIElement& element, double durationMs)
    {
        auto sb = CreateStoryboard(element, durationMs);

        auto scaleTransform = ScaleTransform();
        scaleTransform.CenterX(element.DesiredSize().Width / 2);
        scaleTransform.CenterY(element.DesiredSize().Height / 2);
        element.RenderTransform(scaleTransform);

        auto scaleXAnimation = DoubleAnimation();
        scaleXAnimation.From(box_value(0.8));
        scaleXAnimation.To(box_value(1.0));
        scaleXAnimation.Duration(sb.Duration());
        scaleXAnimation.EasingFunction(QuadraticEase());

        Storyboard::SetTarget(scaleXAnimation, scaleTransform);
        Storyboard::SetTargetProperty(scaleXAnimation, L"ScaleX");

        auto scaleYAnimation = DoubleAnimation();
        scaleYAnimation.From(box_value(0.8));
        scaleYAnimation.To(box_value(1.0));
        scaleYAnimation.Duration(sb.Duration());
        scaleYAnimation.EasingFunction(QuadraticEase());

        Storyboard::SetTarget(scaleYAnimation, scaleTransform);
        Storyboard::SetTargetProperty(scaleYAnimation, L"ScaleY");

        auto fadeAnimation = DoubleAnimation();
        fadeAnimation.From(box_value(0.0));
        fadeAnimation.To(box_value(1.0));
        fadeAnimation.Duration(sb.Duration());
        fadeAnimation.EasingFunction(QuadraticEase());

        Storyboard::SetTarget(fadeAnimation, element);
        Storyboard::SetTargetProperty(fadeAnimation, L"Opacity");

        sb.Children().Append(scaleXAnimation);
        sb.Children().Append(scaleYAnimation);
        sb.Children().Append(fadeAnimation);
        sb.Begin();
    }

    void AnimationHelper::ScaleOut(const UIElement& element, double durationMs)
    {
        auto sb = CreateStoryboard(element, durationMs);

        auto scaleTransform = ScaleTransform();
        scaleTransform.CenterX(element.DesiredSize().Width / 2);
        scaleTransform.CenterY(element.DesiredSize().Height / 2);
        element.RenderTransform(scaleTransform);

        auto scaleXAnimation = DoubleAnimation();
        scaleXAnimation.From(box_value(1.0));
        scaleXAnimation.To(box_value(0.8));
        scaleXAnimation.Duration(sb.Duration());
        scaleXAnimation.EasingFunction(QuadraticEase());

        Storyboard::SetTarget(scaleXAnimation, scaleTransform);
        Storyboard::SetTargetProperty(scaleXAnimation, L"ScaleX");

        auto scaleYAnimation = DoubleAnimation();
        scaleYAnimation.From(box_value(1.0));
        scaleYAnimation.To(box_value(0.8));
        scaleYAnimation.Duration(sb.Duration());
        scaleYAnimation.EasingFunction(QuadraticEase());

        Storyboard::SetTarget(scaleYAnimation, scaleTransform);
        Storyboard::SetTargetProperty(scaleYAnimation, L"ScaleY");

        auto fadeAnimation = DoubleAnimation();
        fadeAnimation.From(box_value(1.0));
        fadeAnimation.To(box_value(0.0));
        fadeAnimation.Duration(sb.Duration());
        fadeAnimation.EasingFunction(QuadraticEase());

        Storyboard::SetTarget(fadeAnimation, element);
        Storyboard::SetTargetProperty(fadeAnimation, L"Opacity");

        sb.Children().Append(scaleXAnimation);
        sb.Children().Append(scaleYAnimation);
        sb.Children().Append(fadeAnimation);
        sb.Begin();
    }
}
