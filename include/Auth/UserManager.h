#pragma once

#include <string>
#include <unordered_map>
#include <vector>

namespace BB::Auth
{
    struct User
    {
        std::string username;
        std::string passwordHash;  // In real app, this would be hashed
        std::string email;
        bool isActive = true;
    };

    class UserManager
    {
    public:
        UserManager();

        // Authentication
        bool AuthenticateUser(const std::string& username, const std::string& password);
        
        // User management
        bool RegisterUser(const std::string& username, const std::string& password, const std::string& email = "");
        bool UserExists(const std::string& username) const;
        User* GetUser(const std::string& username);
        
        // Password management
        bool ChangePassword(const std::string& username, const std::string& oldPassword, const std::string& newPassword);
        
        // Utilities
        std::string GetLastErrorMessage() const;
        int GetActiveUserCount() const;

    private:
        std::unordered_map<std::string, User> m_users;
        std::string m_lastError;

        // Helper functions
        std::string HashPassword(const std::string& password) const;
        bool VerifyPassword(const std::string& password, const std::string& hash) const;
        void InitializeDefaultUsers();
    };
}
