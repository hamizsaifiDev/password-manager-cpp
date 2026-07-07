#include "password_generator.h"
#include <random>
#include <cctype>

std::string PasswordGenerator::generate(int length, bool useSymbols, bool useNumbers) {
    std::string chars = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";
    if (useNumbers) chars += "0123456789";
    if (useSymbols) chars += "!@#$%^&*()-_=+[]{}";

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(0, static_cast<int>(chars.size()) - 1);

    std::string password;
    for (int i = 0; i < length; ++i) {
        password += chars[dist(gen)];
    }
    return password;
}

std::string PasswordGenerator::checkStrength(const std::string& password) {
    bool hasUpper = false, hasLower = false, hasDigit = false, hasSpecial = false;

    for (char c : password) {
        if (isupper(static_cast<unsigned char>(c))) hasUpper = true;
        else if (islower(static_cast<unsigned char>(c))) hasLower = true;
        else if (isdigit(static_cast<unsigned char>(c))) hasDigit = true;
        else hasSpecial = true;
    }

    int score = 0;
    if (password.length() >= 8) score++;
    if (password.length() >= 12) score++;
    if (hasUpper) score++;
    if (hasLower) score++;
    if (hasDigit) score++;
    if (hasSpecial) score++;

    if (score <= 2) return "Weak";
    if (score <= 4) return "Medium";
    return "Strong";
}
