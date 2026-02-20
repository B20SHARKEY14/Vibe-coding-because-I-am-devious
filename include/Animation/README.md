# Page Animation System

This directory contains the animation and transition effects for BB-authenticator page navigation.

## AnimationHelper

The `AnimationHelper` class provides smooth animations for UI elements:

### Fade Animations

```cpp
#include "Animation/AnimationHelper.h"
using namespace BB::Animation;

// Fade in element over 300ms
AnimationHelper::FadeIn(element, 300);

// Fade out element over 300ms
AnimationHelper::FadeOut(element, 300);
```

### Slide Animations

```cpp
// Slide in from right (with fade)
AnimationHelper::SlideInFromRight(element, 400);

// Slide out to left (with fade)
AnimationHelper::SlideOutToLeft(element, 400);

// Slide in from left (with fade)
AnimationHelper::SlideInFromLeft(element, 400);

// Slide out to right (with fade)
AnimationHelper::SlideOutToRight(element, 400);
```

### Scale Animations

```cpp
// Scale in (grow from 80% to 100% with fade)
AnimationHelper::ScaleIn(element, 300);

// Scale out (shrink from 100% to 80% with fade)
AnimationHelper::ScaleOut(element, 300);
```

## Page Transitions

When navigating between pages, the system automatically applies animations:

**Default Navigation Flow:**
- Current page fades out / slides out
- New page fades in / slides in with slight delay

**Animation Timing:**
- Most transitions: 400ms
- Quick transitions: 300ms
- Gives smooth, professional feel without being distracting

## Animation Easing

All animations use easing functions for natural motion:

| Animation Type | Easing Function |
|---|---|
| Fade | QuadraticEase (smooth acceleration/deceleration) |
| Slide | CubicEase (more pronounced easing) |
| Scale | QuadraticEase (subtle scaling effect) |

## Animation Guidelines

1. **Keep it subtle** - Animations should enhance, not distract
2. **Consistent timing** - Use 300-400ms for most transitions
3. **Easing matters** - Easing functions make animations feel natural
4. **Combined effects** - Fade + Slide or Fade + Scale creates depth
5. **User expectations** - Animations should match navigation direction

## Future Enhancements

- [ ] Page transition presets (forward, backward)
- [ ] Staggered animations for multiple elements
- [ ] Animation callbacks/completion events
- [ ] Parallax effects
- [ ] Connected animations
- [ ] Physics-based animations
