#include "pch.h"
#include "../include/Database/DatabaseManager.h"
#include <fstream>
#include <sstream>
#include <algorithm>

using namespace BB::Database;

DatabaseManager::DatabaseManager(const std::string& dbPath)
    : m_dbPath(dbPath), m_connected(false)
{
}

bool DatabaseManager::Initialize()
{
    try
    {
        // Try to load from existing file
        if (!LoadFromFile())
        {
            // If file doesn't exist, initialize with default users
            InitializeDefaultUsers();
            SaveToFile();
        }
        m_connected = true;
        m_lastError = "";
        return true;
    }
    catch (const std::exception& e)
    {
        m_lastError = std::string("Database initialization failed: ") + e.what();
        m_connected = false;
        return false;
    }
}

bool DatabaseManager::IsConnected() const
{
    return m_connected;
}

void DatabaseManager::InitializeDefaultUsers()
{
    // Add default test users - OPTIMIZED: Reserve capacity for expected users
    m_users.reserve(10);
    m_users.emplace("admin", UserCredential{"admin", "admin123", "admin@bb-authenticator.local", true});
    m_users.emplace("demo", UserCredential{"demo", "demo123", "demo@bb-authenticator.local", true});
    m_users.emplace("user", UserCredential{"user", "password", "user@bb-authenticator.local", true});
}

bool DatabaseManager::CreateUser(const std::string& username, const std::string& passwordHash, const std::string& email)
{
    if (username.empty() || passwordHash.empty())
    {
        m_lastError = "Username and password cannot be empty";
        return false;
    }

    if (UserExists(username))
    {
        m_lastError = "User already exists: " + username;
        return false;
    }

    // OPTIMIZED: Use emplace instead of direct assignment
    m_users.emplace(username, UserCredential{username, passwordHash, email, true});
    SaveToFile();
    m_lastError = "";
    return true;
}

bool DatabaseManager::GetUser(const std::string& username, UserCredential& outUser)
{
    auto it = m_users.find(username);
    if (it != m_users.end())
    {
        outUser = it->second;
        m_lastError = "";
        return true;
    }
    m_lastError = "User not found: " + username;
    return false;
}

bool DatabaseManager::UpdateUser(const UserCredential& user)
{
    auto it = m_users.find(user.username);
    if (it != m_users.end())
    {
        m_users[user.username] = user;
        SaveToFile();
        m_lastError = "";
        return true;
    }
    m_lastError = "User not found: " + user.username;
    return false;
}

bool DatabaseManager::DeleteUser(const std::string& username)
{
    auto it = m_users.find(username);
    if (it != m_users.end())
    {
        m_users.erase(it);
        SaveToFile();
        m_lastError = "";
        return true;
    }
    m_lastError = "User not found: " + username;
    return false;
}

bool DatabaseManager::UserExists(const std::string& username) const
{
    return m_users.find(username) != m_users.end();
}

std::vector<UserCredential> DatabaseManager::GetAllUsers() const
{
    std::vector<UserCredential> users;
    users.reserve(m_users.size());  // OPTIMIZED: Pre-allocate capacity
    
    for (const auto& pair : m_users)
    {
        if (pair.second.isActive)
        {
            users.push_back(pair.second);
        }
    }
    return users;
}

int DatabaseManager::GetUserCount() const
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

bool DatabaseManager::UpdatePassword(const std::string& username, const std::string& newPasswordHash)
{
    auto it = m_users.find(username);
    if (it != m_users.end())
    {
        it->second.passwordHash = newPasswordHash;
        SaveToFile();
        m_lastError = "";
        return true;
    }
    m_lastError = "User not found: " + username;
    return false;
}

bool DatabaseManager::AuthenticateUser(const std::string& username, const std::string& password)
{
    auto it = m_users.find(username);
    if (it == m_users.end())
    {
        m_lastError = "User not found: " + username;
        return false;
    }

    if (!it->second.isActive)
    {
        m_lastError = "User account is inactive";
        return false;
    }

    // Simple verification (in production, use bcrypt or similar)
    if (SimpleVerifyPassword(password, it->second.passwordHash))
    {
        m_lastError = "";
        return true;
    }

    m_lastError = "Invalid password";
    return false;
}

bool DatabaseManager::SaveToFile()
{
    try
    {
        std::ofstream file(m_dbPath);
        if (!file.is_open())
        {
            m_lastError = "Cannot open file for writing: " + m_dbPath;
            return false;
        }

        // OPTIMIZED: Reserve buffer capacity for output stream
        file.rdbuf()->pubsetbuf(nullptr, 4096);

        // Simple format: username|password|email|active
        for (const auto& pair : m_users)
        {
            const auto& user = pair.second;
            file << user.username << "|"
                 << user.passwordHash << "|"
                 << user.email << "|"
                 << (user.isActive ? "1" : "0") << "\n";
        }

        file.close();
        m_lastError = "";
        return true;
    }
    catch (const std::exception& e)
    {
        m_lastError = std::string("Failed to save database: ") + e.what();
        return false;
    }
}

bool DatabaseManager::LoadFromFile()
{
    try
    {
        std::ifstream file(m_dbPath);
        if (!file.is_open())
        {
            // File doesn't exist yet, which is fine
            return false;
        }

        m_users.clear();
        m_users.reserve(10);  // OPTIMIZED: Pre-allocate typical capacity
        
        std::string line;
        line.reserve(256);  // OPTIMIZED: Reserve capacity for line buffer

        while (std::getline(file, line))
        {
            if (line.empty())
                continue;

            // Parse: username|password|email|active
            std::istringstream iss(line);
            std::string username, password, email, activeStr;
            
            // OPTIMIZED: Reserve capacity for string parsing
            username.reserve(32);
            password.reserve(64);
            email.reserve(64);
            activeStr.reserve(1);

            if (std::getline(iss, username, '|') &&
                std::getline(iss, password, '|') &&
                std::getline(iss, email, '|') &&
                std::getline(iss, activeStr, '|'))
            {
                m_users.emplace(username, UserCredential{
                    std::move(username),
                    std::move(password),
                    std::move(email),
                    activeStr == "1"
                });
            }
        }

        file.close();
        m_lastError = "";
        return true;
    }
    catch (const std::exception& e)
    {
        m_lastError = std::string("Failed to load database: ") + e.what();
        return false;
    }
}

std::string DatabaseManager::SimpleHashPassword(const std::string& password) const
{
    // TODO: Replace with proper hashing (bcrypt, PBKDF2, etc.)
    return password;
}

bool DatabaseManager::SimpleVerifyPassword(const std::string& password, const std::string& hash) const
{
    // TODO: Replace with proper verification
    return password == hash;
}

std::string DatabaseManager::GetLastError() const
{
    return m_lastError;
}
