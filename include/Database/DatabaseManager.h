#pragma once

#include <string>
#include <vector>
#include <memory>
#include <unordered_map>

namespace BB::Database
{
    struct UserCredential
    {
        std::string username;
        std::string passwordHash;
        std::string email;
        bool isActive = true;
    };

    class DatabaseManager
    {
    public:
        DatabaseManager(const std::string& dbPath = "users.json");
        ~DatabaseManager() = default;

        // Database operations
        bool Initialize();
        bool IsConnected() const;

        // User operations
        bool CreateUser(const std::string& username, const std::string& passwordHash, const std::string& email = "");
        bool GetUser(const std::string& username, UserCredential& outUser);
        bool UpdateUser(const UserCredential& user);
        bool DeleteUser(const std::string& username);
        bool UserExists(const std::string& username) const;

        // Query operations
        std::vector<UserCredential> GetAllUsers() const;
        int GetUserCount() const;

        // Password operations
        bool UpdatePassword(const std::string& username, const std::string& newPasswordHash);

        // Authentication
        bool AuthenticateUser(const std::string& username, const std::string& password);

        // Persistence
        bool SaveToFile();
        bool LoadFromFile();

        // Error handling
        std::string GetLastError() const;

    private:
        std::unordered_map<std::string, UserCredential> m_users;
        std::string m_dbPath;
        std::string m_lastError;
        bool m_connected = false;

        // Helper functions
        std::string SimpleHashPassword(const std::string& password) const;
        bool SimpleVerifyPassword(const std::string& password, const std::string& hash) const;
        void InitializeDefaultUsers();
    };
}
