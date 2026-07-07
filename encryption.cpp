#include "encryption.h"
#include "sha256.h"
#include <sstream>
#include <iomanip>

std::string Encryption::hashMasterPassword(const std::string& password) {
    // Salted hash: master password + fixed app salt.
    // In a real product the salt should be random-per-user and stored alongside the hash.
    const std::string salt = "PMS_STATIC_SALT_v1";
    return SHA256::hash(password + salt);
}

std::string Encryption::encryptDecrypt(const std::string& data, const std::string& masterKey) {
    // Derive a longer key stream by repeatedly hashing the master key.
    // This avoids the classic weakness of short repeating XOR keys.
    std::string keyStream;
    std::string seed = SHA256::hash(masterKey);
    while (keyStream.size() < data.size()) {
        seed = SHA256::hash(seed);
        keyStream += seed;
    }

    std::string result(data.size(), '\0');
    for (size_t i = 0; i < data.size(); ++i) {
        result[i] = data[i] ^ keyStream[i];
    }
    return result;
}

std::string Encryption::toHex(const std::string& input) {
    std::ostringstream oss;
    for (unsigned char c : input) {
        oss << std::hex << std::setfill('0') << std::setw(2) << static_cast<int>(c);
    }
    return oss.str();
}

std::string Encryption::fromHex(const std::string& input) {
    std::string result;
    for (size_t i = 0; i + 1 < input.length(); i += 2) {
        std::string byteStr = input.substr(i, 2);
        char byte = static_cast<char>(strtol(byteStr.c_str(), nullptr, 16));
        result += byte;
    }
    return result;
}
