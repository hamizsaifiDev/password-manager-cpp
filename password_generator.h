#ifndef PASSWORD_GENERATOR_H
#define PASSWORD_GENERATOR_H

#include <string>

class PasswordGenerator {
public:
    // Generates a cryptographically-reasonable random password.
    static std::string generate(int length = 12, bool useSymbols = true, bool useNumbers = true);

    // Returns "Weak", "Medium", or "Strong" based on length + character variety.
    static std::string checkStrength(const std::string& password);
};

#endif // PASSWORD_GENERATOR_H
