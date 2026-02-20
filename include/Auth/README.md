# Authentication System

This directory contains the authentication and user management components for BB-authenticator.

## Components

### UserManager (`UserManager.h/cpp`)

The `UserManager` class handles:
- User credential validation
- User registration
- Password management
- User account state

### Demo Users

The system comes pre-populated with test users for demonstration:

| Username | Password | Email |
|----------|----------|-------|
| `admin` | `admin123` | admin@bb-authenticator.local |
| `demo` | `demo123` | demo@bb-authenticator.local |
| `user` | `password` | user@bb-authenticator.local |

## Usage

### Authenticating a User

```cpp
#include "Auth/UserManager.h"
using namespace BB::Auth;

auto userManager = std::make_shared<UserManager>();
if (userManager->AuthenticateUser("admin", "admin123"))
{
    // User authenticated successfully
}
else
{
    std::string error = userManager->GetLastErrorMessage();
}
```

### Registering a New User

```cpp
bool success = userManager->RegisterUser("newuser", "password123", "user@example.com");
if (!success)
{
    std::string error = userManager->GetLastErrorMessage();
}
```

### Changing Password

```cpp
bool changed = userManager->ChangePassword("admin", "admin123", "newPassword456");
```

### Checking User Existence

```cpp
if (userManager->UserExists("admin"))
{
    // User exists
}
```

## Security Notes

⚠️ **Current Implementation (Demo Only)**:
- Passwords are stored in plain text in memory
- This is **NOT SAFE** for production use
- Credentials are not persisted to disk

### Future Enhancements

1. **Proper Password Hashing**: Implement bcrypt or PBKDF2
2. **Database Integration**: Store users in SQLite or SQL Server
3. **Session Management**: Token-based authentication
4. **Two-Factor Authentication**: TOTP support
5. **Rate Limiting**: Prevent brute force attacks
6. **Password Policy**: Enforce complexity requirements
7. **Account Lockout**: Lock accounts after failed attempts
8. **Audit Logging**: Track login attempts

## Integration

The LoginPage automatically integrates UserManager:

```cpp
// LoginPage.cpp
m_userManager = std::make_shared<BB::Auth::UserManager>();

// On login button click
if (m_userManager->AuthenticateUser(username, password))
{
    // Successful login flow
}
```

## Development Workflow

To add new users during development:

1. Edit `UserManager.cpp`
2. Add entries to `InitializeDefaultUsers()`
3. Rebuild the application

For production deployment, users should be:
- Stored in a secure database
- Managed through user administration interface
- Migrated from any legacy system
