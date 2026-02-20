# Pages System

This directory contains all the pages/screens for BB-authenticator using a navigation-based architecture.

## Architecture Overview

- **Page.h** - Base class for all pages
- **PageManager.h** - Navigation manager for switching between pages
- Individual page files (Welcome, Login, Error, Success)

## Page Structure

### 1. Welcome Page (`WelcomePage.h/cpp`)
**Purpose:** Initial welcome screen with continue button

**Features:**
- Title and subtitle
- Continue button to navigate to login
- Callback system for navigation

**Navigation:**
- Button click → Navigate to `login` page

### 2. Login Page (`LoginPage.h/cpp`)
**Purpose:** User authentication with username and password

**Features:**
- Username text input field
- Password input field
- Login button
- Simple validation (username: "admin", password: "password")

**Navigation:**
- Valid credentials → Navigate to `success` page
- Invalid credentials → Navigate to `error` page

### 3. Error Page (`ErrorPage.h/cpp`)
**Purpose:** Display error when authentication fails

**Features:**
- Error icon (emoji)
- Customizable error message
- "Try Again" button

**Navigation:**
- Try Again button → Navigate back to `login` page

### 4. Success Page (`SuccessPage.h/cpp`)
**Purpose:** Show successful authentication confirmation

**Features:**
- Success icon (emoji ✅)
- Welcome message with username
- Authentication status
- "Continue to Dashboard" button

**Navigation:**
- Continue button → Navigate to `dashboard` page

### 5. Dashboard Page (`DashboardPage.h/cpp`)
**Purpose:** Main app dashboard showing user info and quick actions

**Features:**
- User information card with username and session status
- Settings button (⚙)
- Logout button (🚪)
- Personalized welcome message

**Navigation:**
- Settings button → Navigate to `settings` page
- Logout button → Navigate back to `welcome` page

### 6. Settings Page (`SettingsPage.h/cpp`)
**Purpose:** User preferences and application configuration

**Features:**
- Back button for navigation
- Profile section (Edit Profile, Change Password)
- Security section (2FA, Active Sessions)
- Preferences section (Theme, Language)
- About section (Version info, License)

**Navigation:**
- Back button → Navigate back to `dashboard` page

## Updated Navigation Flow

```
Welcome
   ↓ (Continue)
Login
   ├─ (Valid) → Success
   │              ↓ (Continue)
   │            Dashboard
   │              ├─ ⚙ Settings
   │              │    ↓ (Back)
   │              │  Dashboard
   │              │
   │              └─ 🚪 Logout
   │                   ↓
   │                  Welcome
   │
   └─ (Invalid) → Error
                    ↓ (Try Again)
                  Login
```

### Creating a New Page

1. **Create header file** in `include/Pages/`:
```cpp
#pragma once
#include "Page.h"

class YourPage : public Page
{
public:
    YourPage();
    winrt::UIElement GetContent() override;
    void OnNavigatedTo() override;
    
    void SetCallback(std::function<void()> callback);

private:
    void BuildUI();
    winrt::StackPanel m_rootPanel = nullptr;
};
```

2. **Create implementation** in `src/Pages/`:
```cpp
#include "pch.h"
#include "../include/Pages/YourPage.h"

YourPage::YourPage() { BuildUI(); }

void YourPage::BuildUI() { /* Build your UI */ }

winrt::UIElement YourPage::GetContent() { return m_rootPanel; }
void YourPage::OnNavigatedTo() { /* Setup */ }
```

3. **Register in MainWindow.cpp**:
```cpp
auto yourPage = std::make_shared<YourPage>();
yourPage->SetCallback([this]() { NavigateToPage("other"); });
m_pageManager->RegisterPage("your-page", yourPage);
```

## Navigation Flow

```
Welcome
   ↓ (Continue)
Login
   ├─ (Valid) → Success
   │              ↓ (Continue)
   │            Dashboard
   │              ├─ ⚙ Settings
   │              │    ↓ (Back)
   │              │  Dashboard
   │              │
   │              └─ 🚪 Logout
   │                   ↓
   │                  Welcome
   │
   └─ (Invalid) → Error
                    ↓ (Try Again)
                  Login
```

## Styling Guidelines

- Use modern colors with good contrast
- Center content vertically
- Use emoji for visual feedback (✅ ❌)
- Consistent font sizes:
  - Titles: 48px
  - Subtitles: 20-24px
  - Labels: 16px
  - Body: 14px

## Adding New Features

### Custom Buttons
```cpp
Button button;
button.Content(box_value(L"Button Text"));
button.Click([callback](IInspectable const&, RoutedEventArgs const&) {
    // Handle click
});
m_rootPanel.Children().Append(button);
```

### Custom Text Input
```cpp
TextBox textBox;
textBox.PlaceholderText(L"Hint text");
textBox.Height(40);
m_rootPanel.Children().Append(textBox);
```

### String Conversion
```cpp
// WinRT string to std::string
std::string str = winrt::to_string(textBlock.Text());

// std::string to WinRT string
auto hstr = winrt::to_hstring("Hello");
```

## Future Enhancements

- [ ] Page transitions/animations
- [ ] Password strength indicator
- [ ] Remember me checkbox
- [ ] Two-factor authentication
- [ ] Biometric login
- [x] Dashboard page
- [x] Settings page
- [ ] Session management
- [ ] User registration/signup page
- [ ] Password recovery flow
