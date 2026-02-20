# Database System

This directory contains the persistent data storage layer for BB-authenticator.

## DatabaseManager

The `DatabaseManager` class handles:
- User credential persistence
- User account management
- File-based storage (JSON-like format)
- Data loading and saving

## Storage Format

User credentials are stored in `users.json` with a simple pipe-delimited format:

```
username|passwordHash|email|active
admin|admin123|admin@bb-authenticator.local|1
demo|demo123|demo@bb-authenticator.local|1
user|password|user@bb-authenticator.local|1
```

**Format:** `username|password_hash|email|active_flag`

## Usage Examples

### Initialize Database

```cpp
#include "Database/DatabaseManager.h"
using namespace BB::Database;

auto db = std::make_shared<DatabaseManager>("users.json");
if (!db->Initialize())
{
    std::cerr << "Failed to initialize: " << db->GetLastError();
}
```

### Create User

```cpp
bool success = db->CreateUser("newuser", "hashedPassword", "user@example.com");
if (!success)
{
    std::string error = db->GetLastError();
}
```

### Authenticate User

```cpp
if (db->AuthenticateUser("admin", "admin123"))
{
    // User authenticated successfully
}
```

### Get User

```cpp
UserCredential user;
if (db->GetUser("admin", user))
{
    std::cout << "Email: " << user.email << std::endl;
}
```

### Update Password

```cpp
bool changed = db->UpdatePassword("admin", "newHashedPassword");
```

### List All Users

```cpp
auto users = db->GetAllUsers();
for (const auto& user : users)
{
    std::cout << user.username << " - " << user.email << std::endl;
}
```

## Security Notes

⚠️ **Current Implementation (Demonstration):**
- Passwords stored in plain text in file
- No encryption at rest
- File permissions not validated
- **NOT SUITABLE FOR PRODUCTION**

### Production Requirements

1. **Password Hashing**: Use bcrypt, PBKDF2, or Argon2
2. **Database Encryption**: Encrypt entire database file or use encrypted columns
3. **Access Control**: Restrict file permissions (Unix: 0600, Windows: NTFS ACLs)
4. **SQL Injection Prevention**: Use parameterized queries if switching to SQL
5. **Rate Limiting**: Prevent brute force attacks
6. **Audit Logging**: Log all authentication attempts
7. **Backup Strategy**: Secure periodic backups

## Migration Path

Current implementation uses file-based storage. Future enhancements:

1. **SQLite Integration**
   ```
   Database: application.db
   Tables: users, sessions, audit_logs, 2fa_secrets
   ```

2. **SQL Server Integration**
   ```
   For enterprise deployments
   Windows Authentication support
   ```

3. **Password Hashing**
   ```cpp
   // Replace SimpleHashPassword with:
   std::string hash = BCryptHash(password);
   ```

## Data Structure

```cpp
struct UserCredential
{
    std::string username;        // Unique identifier
    std::string passwordHash;    // Hashed password
    std::string email;           // User email address
    bool isActive;               // Account active flag
};
```

## File Operations

### Save to File
- Automatically called after create, update, delete operations
- Overwrites existing file
- Handles file I/O errors gracefully

### Load from File
- Called during Initialize()
- Creates default users if file doesn't exist
- Parses pipe-delimited format
- Reports parsing errors

## Error Handling

All operations return `bool` or optional value with error message accessible via `GetLastError()`:

```cpp
if (!db->CreateUser("test", "pass"))
{
    std::string error = db->GetLastError();
    // error = "User already exists: test"
}
```

## Thread Safety

⚠️ **Current implementation is NOT thread-safe**

For multi-threaded scenarios, wrap database calls with mutex:
```cpp
std::mutex db_mutex;
{
    std::lock_guard<std::mutex> lock(db_mutex);
    db->AuthenticateUser(username, password);
}
```

## Performance Considerations

- **Load time**: O(n) in number of users (small dataset expected)
- **Search time**: O(1) hash map lookup
- **Save time**: O(n) for file write + OS I/O
- For large user bases (>10K), migrate to proper database
