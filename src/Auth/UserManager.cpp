#include "pch.h"
#include "../include/Auth/UserManager.h"
#include <algorithm>

using namespace BB::Auth;

UserManager::UserManager()
{
    InitializeDefaultUsers();
}

void UserManager::InitializeDefaultUsers()
{
    // Add some test users for demonstration
    // Note: In a real application, passwords should be properly hashed using bcrypt, PBKDF2, or similar
    
    m_users["admin"] = {
        "admin",
        "admin123",  // Temporary: plain text for demo (NEVER in production!)
        "admin@bb-authenticator.local",
        true
    };

    m_users["demo"] = {
        "demo",
        "demo123",
        "demo@bb-authenticator.local",
        true
    };

    m_users["user"] = {
        "user",
        "password",
        "user@bb-authenticator.local",
        true
    };
}

bool UserManager::AuthenticateUser(const std::string& username, const std::string& password)
{
    auto it = m_users.find(username);
    
    if (it == m_users.end())
    {
        m_lastError = "User not found: " + username;
        return false;
    }

    const User& user = it->second;

    if (!user.isActive)
    {
        m_lastError = "User account is inactive: " + username;
        return false;
    }

    // For this demo, we do simple string comparison
    // In production, use proper password hashing verification
    if (VerifyPassword(password, user.passwordHash))
    {
        m_lastError = "";
        return true;
    }

    m_lastError = "Invalid password for user: " + username;
    return false;
}

bool UserManager::RegisterUser(const std::string& username, const std::string& password, const std::string& email)
{
    if (username.empty() || password.empty())
    {
        m_lastError = "Username and password cannot be empty";
        return false;
    }

    if (UserExists(username))
    {
        m_lastError = "Username already exists: " + username;
        return false;
    }

    if (password.length() < 6)
    {
        m_lastError = "Password must be at least 6 characters long";
        return false;
    }

    m_users[username] = {
        username,
        HashPassword(password),
        email,
        true
    };

    m_lastError = "";
    return true;
}

bool UserManager::UserExists(const std::string& username) const
{
    return m_users.find(username) != m_users.end();
}

User* UserManager::GetUser(const std::string& username)
{
    auto it = m_users.find(username);
    if (it != m_users.end())
    {
        return &it->second;
    }
    return nullptr;
}

bool UserManager::ChangePassword(const std::string& username, const std::string& oldPassword, const std::string& newPassword)
{
    if (!AuthenticateUser(username, oldPassword))
    {
        m_lastError = "Current password is incorrect";
        return false;
    }

    if (newPassword.length() < 6)
    {
        m_lastError = "New password must be at least 6 characters long";
        return false;
    }

    auto it = m_users.find(username);
    if (it != m_users.end())
    {
        it->second.passwordHash = HashPassword(newPassword);
        m_lastError = "";
        return true;
    }

    m_lastError = "User not found";
    return false;
}

std::string UserManager::GetLastErrorMessage() const
{
    return m_lastError;
}

int UserManager::GetActiveUserCount() const
{
    int count = 0;
    for (const auto& pair : m_users)
    {
        if (pair.second.isActive)
        {
            count++;
        }
    }
    return count;
}

std::string UserManager::HashPassword(const std::string& password) const
{
    // TODO: In production, use proper hashing (bcrypt, PBKDF2, etc.)
    // For now, we'll use a simple approach
    return password;
}

bool UserManager::VerifyPassword(const std::string& password, const std::string& hash) const
{
    // In production, this would use proper password verification
    // For now, simple string comparison
    return password == hash;
}
