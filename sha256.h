#ifndef SHA256_H
#define SHA256_H

#include <string>
#include <cstdint>

// Self-contained SHA-256 implementation.
// Used to hash the master password so it is NEVER stored in plain text.
class SHA256 {
public:
    static std::string hash(const std::string& input);

private:
    static void transform(uint32_t state[8], const uint8_t block[64]);
};

#endif // SHA256_H
