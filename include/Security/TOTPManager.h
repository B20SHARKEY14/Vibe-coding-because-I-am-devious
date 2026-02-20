#pragma once

#include <string>
#include <cstdint>
#include <vector>

namespace BB::Security
{
    class TOTPManager
    {
    public:
        TOTPManager(int timeStep = 30, int digits = 6);

        // Generate secret key for new 2FA setup
        std::string GenerateSecret();

        // Get current TOTP code
        std::string GetCurrentCode(const std::string& secret);

        // Verify TOTP code (with time window tolerance)
        bool VerifyCode(const std::string& secret, const std::string& code);

        // Get provisioning URI for QR code generation
        std::string GetProvisioningURI(const std::string& username, const std::string& issuer, const std::string& secret);

        // Set tolerance window (number of timesteps to check before/after current)
        void SetTimeWindow(int window);

    private:
        int m_timeStep;  // Time step in seconds (default: 30)
        int m_digits;    // Number of digits in code (default: 6)
        int m_timeWindow; // Time window for verification (default: 1)

        // Helper functions
        std::string GenerateRandomBase32(int length);
        std::string Base32Encode(const std::vector<uint8_t>& data);
        std::vector<uint8_t> Base32Decode(const std::string& encoded);
        std::string GenerateTOTP(const std::string& secret, int64_t timeCounter);
        int64_t GetTimeCounter(int64_t timestamp = -1) const;
        std::string HmacSha1(const std::vector<uint8_t>& key, const std::vector<uint8_t>& message);
        std::string DynamicTruncate(const std::string& hmac);
    };

    // Helper class for 2FA session management
    class TwoFactorSession
    {
    public:
        TwoFactorSession();

        void SetUsername(const std::string& username);
        std::string GetUsername() const;

        void SetSecret(const std::string& secret);
        std::string GetSecret() const;

        void SetPending(bool pending);
        bool IsPending() const;

        bool IsValid() const;

    private:
        std::string m_username;
        std::string m_secret;
        bool m_pending = false;
    };
}
