#ifndef ENCRYPTION_H
#define ENCRYPTION_H

#include <string>

// Encryption utilities.
// NOTE: This uses a key-derived repeating XOR/stream cipher built on top of
// SHA-256. It is good enough for a portfolio project to demonstrate the
// concept of "never store plain text passwords", but for production use
// you'd swap this out for a vetted library like OpenSSL's AES-256-GCM.
class Encryption {
public:
    // Encrypts/decrypts data using a key stream derived from the master password.
    // XOR is symmetric, so the same function does both operations.
    static std::string encryptDecrypt(const std::string& data, const std::string& masterKey);

    // Converts raw bytes to a hex string so they are safe to store in a text file.
    static std::string toHex(const std::string& input);

    // Converts a hex string back to raw bytes.
    static std::string fromHex(const std::string& input);

    // Hashes the master password (one-way, cannot be reversed).
    static std::string hashMasterPassword(const std::string& password);
};

#endif // ENCRYPTION_H
