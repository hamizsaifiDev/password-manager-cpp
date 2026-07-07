#include <iostream>
#include <limits>
#include <chrono>
#include "vault.h"
#include "encryption.h"
#include "password_generator.h"
#include "file_handler.h"

static const std::string VAULT_FILE = "data/vault.dat";
static const std::string MASTER_HASH_FILE = "data/master.hash";
static const int MAX_LOGIN_ATTEMPTS = 3;
static const int AUTO_LOCK_SECONDS = 60; // idle timeout

void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

// Sets up a master password for first-time use, storing only its hash.
std::string setupMasterPassword() {
    std::string password;
    std::cout << "=== First-time Setup ===\n";
    std::cout << "Create a master password: ";
    std::getline(std::cin, password);

    std::string hash = Encryption::hashMasterPassword(password);
    FileHandler::writeToFile(MASTER_HASH_FILE, hash);

    std::cout << "Master password set successfully!\n\n";
    return password;
}

// Verifies login against the stored hash, allowing limited attempts.
bool login(std::string& masterPasswordOut) {
    std::string storedHash;
    FileHandler::readFromFile(MASTER_HASH_FILE, storedHash);

    for (int attempt = 1; attempt <= MAX_LOGIN_ATTEMPTS; ++attempt) {
        std::cout << "Enter master password (" << attempt << "/" << MAX_LOGIN_ATTEMPTS << "): ";
        std::string input;
        std::getline(std::cin, input);

        if (Encryption::hashMasterPassword(input) == storedHash) {
            masterPasswordOut = input;
            std::cout << "Login successful!\n\n";
            return true;
        }
        std::cout << "Incorrect password.\n";
    }
    std::cout << "Too many failed attempts. Exiting for security.\n";
    return false;
}

void printMenu() {
    std::cout << "\n===== Password Manager =====\n";
    std::cout << "1. Add new password\n";
    std::cout << "2. View all passwords\n";
    std::cout << "3. Search password by site\n";
    std::cout << "4. Update password\n";
    std::cout << "5. Delete password\n";
    std::cout << "6. Generate random password\n";
    std::cout << "7. Check duplicate passwords\n";
    std::cout << "8. Save & Exit\n";
    std::cout << "Choice: ";
}

int main() {
    std::cout << "==================================\n";
    std::cout << "   C++ Password Management System\n";
    std::cout << "==================================\n\n";

    std::string masterPassword;

    if (!FileHandler::fileExists(MASTER_HASH_FILE)) {
        masterPassword = setupMasterPassword();
    } else {
        if (!login(masterPassword)) {
            return 1;
        }
    }

    VaultManager vault(masterPassword);
    vault.loadFromFile(VAULT_FILE);

    auto lastActivity = std::chrono::steady_clock::now();
    bool running = true;

    while (running) {
        // Auto-lock check
        auto now = std::chrono::steady_clock::now();
        auto idleSeconds = std::chrono::duration_cast<std::chrono::seconds>(now - lastActivity).count();
        if (idleSeconds > AUTO_LOCK_SECONDS) {
            std::cout << "\n[Vault auto-locked due to inactivity]\n";
            std::string reentry;
            if (!login(reentry) || reentry != masterPassword) {
                std::cout << "Re-authentication failed. Exiting.\n";
                break;
            }
        }
        lastActivity = std::chrono::steady_clock::now();

        printMenu();
        int choice;
        if (!(std::cin >> choice)) {
            clearInput();
            std::cout << "Invalid input.\n";
            continue;
        }
        clearInput();

        switch (choice) {
            case 1: {
                std::string site, username, password, category;
                std::cout << "Site/App name: ";
                std::getline(std::cin, site);
                std::cout << "Username: ";
                std::getline(std::cin, username);
                std::cout << "Password (leave blank to auto-generate): ";
                std::getline(std::cin, password);

                if (password.empty()) {
                    password = PasswordGenerator::generate(12, true, true);
                    std::cout << "Generated password: " << password << "\n";
                }

                std::cout << "Password strength: " << PasswordGenerator::checkStrength(password) << "\n";

                std::cout << "Category (e.g. Social/Banking/Work): ";
                std::getline(std::cin, category);
                if (category.empty()) category = "General";

                vault.addEntry(site, username, password, category);
                std::cout << "Entry added.\n";
                break;
            }
            case 2: {
                std::cout << "Show passwords unmasked? (y/n): ";
                std::string ans;
                std::getline(std::cin, ans);
                vault.listAll(ans != "y" && ans != "Y");
                break;
            }
            case 3: {
                std::string site;
                std::cout << "Enter site name to search: ";
                std::getline(std::cin, site);
                const Entry* e = vault.search(site);
                if (e) {
                    std::cout << "Site: " << e->site << "\nUsername: " << e->username
                              << "\nPassword: " << e->password << "\nCategory: " << e->category << "\n";
                } else {
                    std::cout << "No entry found for \"" << site << "\".\n";
                }
                break;
            }
            case 4: {
                std::string site, newPassword;
                std::cout << "Site to update: ";
                std::getline(std::cin, site);
                std::cout << "New password (leave blank to auto-generate): ";
                std::getline(std::cin, newPassword);
                if (newPassword.empty()) {
                    newPassword = PasswordGenerator::generate(12, true, true);
                    std::cout << "Generated password: " << newPassword << "\n";
                }
                if (vault.updateEntry(site, newPassword)) {
                    std::cout << "Password updated.\n";
                } else {
                    std::cout << "Site not found.\n";
                }
                break;
            }
            case 5: {
                std::string site;
                std::cout << "Site to delete: ";
                std::getline(std::cin, site);
                if (vault.deleteEntry(site)) {
                    std::cout << "Entry deleted.\n";
                } else {
                    std::cout << "Site not found.\n";
                }
                break;
            }
            case 6: {
                int length;
                std::cout << "Password length (default 12): ";
                std::string lenStr;
                std::getline(std::cin, lenStr);
                length = lenStr.empty() ? 12 : std::stoi(lenStr);
                std::string generated = PasswordGenerator::generate(length, true, true);
                std::cout << "Generated: " << generated << "\n";
                std::cout << "Strength: " << PasswordGenerator::checkStrength(generated) << "\n";
                break;
            }
            case 7: {
                vault.checkDuplicates();
                break;
            }
            case 8: {
                vault.saveToFile(VAULT_FILE);
                std::cout << "Vault saved. Goodbye, Hamiz!\n";
                running = false;
                break;
            }
            default:
                std::cout << "Invalid choice.\n";
        }
    }

    return 0;
}
