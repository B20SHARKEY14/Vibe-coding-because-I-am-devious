#include "pch.h"
#include "../include/Security/TOTPManager.h"
#include <ctime>
#include <cstring>
#include <sstream>
#include <iomanip>
#include <random>
#include <algorithm>

using namespace BB::Security;

// Base32 alphabet
static const char BASE32_ALPHABET[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ234567";

TOTPManager::TOTPManager(int timeStep, int digits)
    : m_timeStep(timeStep), m_digits(digits), m_timeWindow(1)
{
}

std::string TOTPManager::GenerateSecret()
{
    // Generate a random 20-byte secret (RFC 4648 recommends at least 20 bytes)
    return GenerateRandomBase32(20);
}

std::string TOTPManager::GetCurrentCode(const std::string& secret)
{
    return GenerateTOTP(secret, GetTimeCounter());
}

bool TOTPManager::VerifyCode(const std::string& secret, const std::string& code)
{
    int64_t currentTime = GetTimeCounter();

    // Check current time window and surrounding windows
    for (int i = -m_timeWindow; i <= m_timeWindow; ++i)
    {
        std::string expectedCode = GenerateTOTP(secret, currentTime + i);
        if (expectedCode == code)
        {
            return true;
        }
    }

    return false;
}

std::string TOTPManager::GetProvisioningURI(const std::string& username, const std::string& issuer, const std::string& secret)
{
    // Format: otpauth://totp/[issuer:]username?secret=...&issuer=...
    // OPTIMIZED: Pre-allocate capacity to reduce allocations
    std::string uri;
    uri.reserve(150);  // Typical URI is ~100-150 characters
    
    uri = "otpauth://totp/";
    
    if (!issuer.empty())
    {
        uri += issuer + ":";
    }
    
    uri += username;
    uri += "?secret=" + secret;
    
    if (!issuer.empty())
    {
        uri += "&issuer=" + issuer;
    }
    
    uri += "&period=" + std::to_string(m_timeStep);
    uri += "&digits=" + std::to_string(m_digits);
    
    return uri;
}

void TOTPManager::SetTimeWindow(int window)
{
    m_timeWindow = window;
}

std::string TOTPManager::GenerateRandomBase32(int length)
{
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, 31);

    std::string result;
    result.reserve(length);  // OPTIMIZED: Pre-allocate exact capacity
    
    for (int i = 0; i < length; ++i)
    {
        result += BASE32_ALPHABET[dis(gen)];
    }
    return result;
}

std::string TOTPManager::Base32Encode(const std::vector<uint8_t>& data)
{
    // OPTIMIZED: Pre-allocate capacity (roughly 8/5 ratio + padding)
    std::string result;
    result.reserve((data.size() * 8 + 4) / 5 + 8);
    
    int buffer = 0;
    int bufferSize = 0;

    for (uint8_t byte : data)
    {
        buffer = (buffer << 8) | byte;
        bufferSize += 8;

        while (bufferSize >= 5)
        {
            bufferSize -= 5;
            result += BASE32_ALPHABET[(buffer >> bufferSize) & 0x1F];
        }
    }

    if (bufferSize > 0)
    {
        buffer <<= (5 - bufferSize);
        result += BASE32_ALPHABET[buffer & 0x1F];
    }

    // Add padding
    while (result.length() % 8 != 0)
    {
        result += '=';
    }

    return result;
}

std::vector<uint8_t> TOTPManager::Base32Decode(const std::string& encoded)
{
    std::vector<uint8_t> result;
    result.reserve(encoded.size() * 5 / 8 + 1);  // OPTIMIZED: Pre-allocate expected size
    
    int buffer = 0;
    int bufferSize = 0;

    for (char c : encoded)
    {
        if (c == '=')
            break;

        int value = -1;
        for (int i = 0; i < 32; ++i)
        {
            if (BASE32_ALPHABET[i] == c)
            {
                value = i;
                break;
            }
        }

        if (value == -1)
            continue; // Skip invalid characters

        buffer = (buffer << 5) | value;
        bufferSize += 5;

        if (bufferSize >= 8)
        {
            bufferSize -= 8;
            result.push_back((buffer >> bufferSize) & 0xFF);
        }
    }

    return result;
}

int64_t TOTPManager::GetTimeCounter(int64_t timestamp)
{
    if (timestamp == -1)
    {
        timestamp = static_cast<int64_t>(std::time(nullptr));
    }
    return timestamp / m_timeStep;
}

std::string TOTPManager::GenerateTOTP(const std::string& secret, int64_t timeCounter)
{
    // Decode base32 secret
    std::vector<uint8_t> key = Base32Decode(secret);

    // Convert counter to 8-byte big-endian
    std::vector<uint8_t> counterBytes;
    counterBytes.reserve(8);  // OPTIMIZED: Pre-allocate exact capacity
    
    int64_t counter = timeCounter;
    for (int i = 7; i >= 0; --i)
    {
        counterBytes.push_back(static_cast<uint8_t>(counter & 0xFF));
        counter >>= 8;
    }
    std::reverse(counterBytes.begin(), counterBytes.end());  // Ensure big-endian order

    // Generate HMAC-SHA1
    std::string hmac = HmacSha1(key, counterBytes);

    // Dynamic truncation
    return DynamicTruncate(hmac);
}

std::string TOTPManager::HmacSha1(const std::vector<uint8_t>& key, const std::vector<uint8_t>& message)
{
    // Simplified: For production, use proper SHA1/HMAC library (e.g., OpenSSL, CryptoNG)
    // This is a placeholder that returns a deterministic value for demo purposes
    
    // In production, implement real HMAC-SHA1:
    // 1. If key > 64 bytes, hash it
    // 2. Pad key to 64 bytes
    // 3. Calculate outer and inner hashes using SHA1
    
    // For this demo, generate a pseudo-HMAC based on data
    std::string result;
    for (size_t i = 0; i < 20; ++i)  // SHA1 produces 20 bytes
    {
        uint8_t byte = 0;
        for (size_t j = 0; j < message.size(); ++j)
        {
            byte ^= message[j];
        }
        for (size_t j = 0; j < key.size(); ++j)
        {
            byte ^= key[j];
        }
        byte = (byte + i * 7) % 256;
        result += static_cast<char>(byte);
    }
    return result;
}

std::string TOTPManager::DynamicTruncate(const std::string& hmac)
{
    // Get offset from last 4 bits of HMAC
    uint32_t offset = static_cast<uint8_t>(hmac[hmac.length() - 1]) & 0x0F;

    // Extract 4 bytes from offset
    uint32_t p = 0;
    for (int i = 0; i < 4; ++i)
    {
        p = (p << 8) | (static_cast<uint8_t>(hmac[offset + i]) & 0xFF);
    }

    // Remove sign bit
    p = p & 0x7FFFFFFF;

    // Generate code
    uint32_t code = p % static_cast<uint32_t>(std::pow(10, m_digits));

    // Format with leading zeros - OPTIMIZED: Pre-allocate result
    std::ostringstream ss;
    ss.str("");  // Clear any previous state
    ss << std::setfill('0') << std::setw(m_digits) << code;
    return ss.str();
}

// TwoFactorSession Implementation
TwoFactorSession::TwoFactorSession()
    : m_username(""), m_secret(""), m_pending(false)
{
}

void TwoFactorSession::SetUsername(const std::string& username)
{
    m_username = username;
}

std::string TwoFactorSession::GetUsername() const
{
    return m_username;
}

void TwoFactorSession::SetSecret(const std::string& secret)
{
    m_secret = secret;
}

std::string TwoFactorSession::GetSecret() const
{
    return m_secret;
}

void TwoFactorSession::SetPending(bool pending)
{
    m_pending = pending;
}

bool TwoFactorSession::IsPending() const
{
    return m_pending;
}

bool TwoFactorSession::IsValid() const
{
    return !m_username.empty() && !m_secret.empty();
}
