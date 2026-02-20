# Two-Factor Authentication (2FA)

This directory contains the 2FA implementation using Time-based One-Time Password (TOTP).

## Overview

BB-authenticator supports TOTP-based 2FA, compatible with:
- Google Authenticator
- Microsoft Authenticator
- Authy
- FreeOTP
- And any RFC 4226 compatible authenticator app

## TOTPManager

The `TOTPManager` class handles:
- Secret key generation
- TOTP code generation
- TOTP code verification
- Provisioning URI generation for QR codes

## Usage Examples

### Generate 2FA Secret

```cpp
#include "Security/TOTPManager.h"
using namespace BB::Security;

TOTPManager totp;
std::string secret = totp.GenerateSecret();
// secret = "JBSWY3DPEBLW64TMMESSCBW5C5K2OJ3D" (example)
```

### Get Provisioning URI for QR Code

```cpp
std::string uri = totp.GetProvisioningURI(
    "user@example.com",
    "BB-authenticator",
    secret
);
// uri = "otpauth://totp/BB-authenticator:user%40example.com?secret=..."
// Generate QR code from this URI
```

### Verify TOTP Code

```cpp
std::string userCode = "123456";
if (totp.VerifyCode(secret, userCode))
{
    // Code is valid, authenticate user
}
else
{
    // Code is invalid
}
```

### Get Current Code (for testing)

```cpp
std::string currentCode = totp.GetCurrentCode(secret);
// Returns current 6-digit code
// Code changes every 30 seconds
```

## 2FA Flow

```
1. User enables 2FA
   └─ Generate secret
   └─ Display QR code (provisioning URI)
   └─ User scans QR code with authenticator app

2. User confirms 2FA setup
   └─ User enters code from authenticator
   └─ Verify code
   └─ Save secret in database
   └─ Display backup codes (future feature)

3. User logs in (with 2FA enabled)
   └─ User enters username/password
   └─ Show 2FA code entry page
   └─ User enters code from authenticator
   └─ Verify code
   └─ Complete login
```

## Implementation Notes

### RFC 4226 Compliance

- Time-based variant (TOTP)
- 6-digit codes
- 30-second time step
- HMAC-SHA1 hashing
- Dynamic truncation

### Code Generation

```cpp
secret = "JBSWY3DPEBLW64TMMESSCBW5C5K2OJ3D"
time = 2026-02-19 14:30:45 UTC
timeCounter = 2026-02-19 14:30:00 / 30 = ...
output = "123456" (example)
```

Codes are valid for ~30 seconds, with ±1 time window tolerance for clock skew.

### Time Window

For security, verification allows for time skew:
- Current time window: ✓ Valid
- ±1 time window: ✓ Valid (default tolerance)
- ±2+ time windows: ✗ Invalid

Adjust with `SetTimeWindow(3)` for more tolerance if needed.

## Security Considerations

### Current Implementation (Demo)

⚠️ **LIMITATIONS:**
- HMAC-SHA1 is simplified (not cryptographically secure for production)
- No backup codes
- No recovery keys
- Codes not rate-limited
- No brute-force protection

### Production Requirements

1. **Proper HMAC-SHA1**: Use OpenSSL, CryptoNG, or equivalent
2. **Backup Codes**: Generate and store recovery codes
3. **Rate Limiting**: Limit verification attempts
4. **Secure Storage**: Encrypt secrets at rest
5. **Account Recovery**: Implement recovery process
6. **Device Verification**: Trust and manage verified devices
7. **Audit Logging**: Track 2FA events

### Secret Storage

Store secrets in database:
```sql
CREATE TABLE user_2fa_secrets (
    user_id INTEGER PRIMARY KEY,
    secret TEXT NOT NULL,
    enabled BOOLEAN DEFAULT 0,
    backup_codes TEXT,
    created_at TIMESTAMP,
    last_used_at TIMESTAMP
);
```

### QR Code Generation

Provisioning URI format:
```
otpauth://totp/issuer:username?secret=JBSWY3DPEBLW64TMMESSCBW5C5K2OJ3D&issuer=bb-authenticator
```

Generate QR code from URI using:
- Web: `https://qr-server.com/api/render-qr` 
- Desktop: zint library, QR Code libraries
- Mobile: Built-in QR generation

## Session Management

```cpp
TwoFactorSession session;
session.SetUsername("user@example.com");
session.SetSecret(userSecret);
session.SetPending(true);

// Check if session is valid
if (session.IsValid()) {
    // Complete login
}
```

## Testing

### Test Vectors

Use these known TOTP values for testing:

```
Secret: JBSWY3DPEBLW64TMMESSCBW5C5K2OJ3D
Time:   59 seconds from epoch
Code:   287082

Secret: JBSWY3DPEBLW64TMMESSCBW5C5K2OJ3D
Time:   1111111109 seconds from epoch
Code:   050471

Secret: JBSWY3DPEBLW64TMMESSCBW5C5K2OJ3D
Time:   1111111111 seconds from epoch
Code:   005924
```

(From RFC 6238 Appendix B)

### With Google Authenticator

1. Manually enter secret into authenticator
2. Compare generated codes
3. Verify within expected time window

## Future Enhancements

- [ ] Backup/recovery codes
- [ ] Device trust/verification
- [ ] WebAuthn/FIDO2 support
- [ ] Push notifications for approval
- [ ] SMS/Email fallback
- [ ] Rate limiting on code entry
- [ ] Account locking after failed attempts
- [ ] Biometric 2FA on supported devices

## References

- RFC 4226: HOTP (HMAC-Based One-Time Password)
- RFC 6238: TOTP (Time-Based One-Time Password)
- RFC 6287: OCRA (OATH Challenge-Response Algorithm)
- [Google Authenticator](https://support.google.com/accounts/answer/1066447)
- [OWASP: Multi-Factor Authentication](https://cheatsheetseries.owasp.org/cheatsheets/Authentication_Cheat_Sheet.html)
