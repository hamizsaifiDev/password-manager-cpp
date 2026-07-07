#include "vault.h"
#include "encryption.h"
#include "file_handler.h"
#include <iostream>
#include <sstream>
#include <algorithm>
#include <map>

// Field delimiter used when serializing an entry to a single line.
// Kept simple on purpose -- avoid using "|||" or newlines inside your
// site/username/password/category values.
static const std::string FIELD_SEP = "|||";
static const std::string LINE_SEP = "\n";

VaultManager::VaultManager(const std::string& masterKey) : masterKey(masterKey) {}

void VaultManager::addEntry(const std::string& site, const std::string& username,
                             const std::string& password, const std::string& category) {
    entries.push_back({site, username, password, category});
}

bool VaultManager::updateEntry(const std::string& site, const std::string& newPassword) {
    for (auto& e : entries) {
        if (e.site == site) {
            e.password = newPassword;
            return true;
        }
    }
    return false;
}

bool VaultManager::deleteEntry(const std::string& site) {
    auto it = std::remove_if(entries.begin(), entries.end(),
                              [&](const Entry& e) { return e.site == site; });
    if (it == entries.end()) return false;
    entries.erase(it, entries.end());
    return true;
}

const Entry* VaultManager::search(const std::string& site) const {
    for (const auto& e : entries) {
        if (e.site == site) return &e;
    }
    return nullptr;
}

void VaultManager::listAll(bool maskPasswords) const {
    if (entries.empty()) {
        std::cout << "Vault is empty.\n";
        return;
    }

    std::cout << "\n--- Stored Credentials (" << entries.size() << ") ---\n";
    for (size_t i = 0; i < entries.size(); ++i) {
        const auto& e = entries[i];
        std::string shown = maskPasswords ? std::string(e.password.size(), '*') : e.password;
        std::cout << i + 1 << ". [" << e.category << "] " << e.site
                  << " | user: " << e.username
                  << " | pass: " << shown << "\n";
    }
    std::cout << "-----------------------------------\n";
}

void VaultManager::checkDuplicates() const {
    std::map<std::string, std::vector<std::string>> passwordToSites;
    for (const auto& e : entries) {
        passwordToSites[e.password].push_back(e.site);
    }

    bool found = false;
    for (const auto& pair : passwordToSites) {
        if (pair.second.size() > 1) {
            if (!found) {
                std::cout << "\n[!] Duplicate password usage detected:\n";
                found = true;
            }
            std::cout << " - Same password used for: ";
            for (size_t i = 0; i < pair.second.size(); ++i) {
                std::cout << pair.second[i];
                if (i + 1 < pair.second.size()) std::cout << ", ";
            }
            std::cout << "\n";
        }
    }
    if (!found) {
        std::cout << "No duplicate passwords found. Good hygiene!\n";
    }
}

bool VaultManager::saveToFile(const std::string& path) const {
    std::ostringstream oss;
    for (const auto& e : entries) {
        oss << e.site << FIELD_SEP << e.username << FIELD_SEP
            << e.password << FIELD_SEP << e.category << LINE_SEP;
    }

    std::string plain = oss.str();
    std::string encrypted = Encryption::encryptDecrypt(plain, masterKey);
    std::string hexEncoded = Encryption::toHex(encrypted);

    return FileHandler::writeToFile(path, hexEncoded);
}

bool VaultManager::loadFromFile(const std::string& path) {
    if (!FileHandler::fileExists(path)) return false;

    std::string hexEncoded;
    if (!FileHandler::readFromFile(path, hexEncoded)) return false;
    if (hexEncoded.empty()) return true; // empty vault file is fine

    std::string encrypted = Encryption::fromHex(hexEncoded);
    std::string plain = Encryption::encryptDecrypt(encrypted, masterKey);

    entries.clear();
    std::istringstream iss(plain);
    std::string line;
    while (std::getline(iss, line)) {
        if (line.empty()) continue;
        std::vector<std::string> fields;
        size_t pos = 0, prev = 0;
        while ((pos = line.find(FIELD_SEP, prev)) != std::string::npos) {
            fields.push_back(line.substr(prev, pos - prev));
            prev = pos + FIELD_SEP.size();
        }
        fields.push_back(line.substr(prev));

        if (fields.size() == 4) {
            entries.push_back({fields[0], fields[1], fields[2], fields[3]});
        }
    }
    return true;
}
