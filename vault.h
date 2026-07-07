#ifndef VAULT_H
#define VAULT_H

#include <string>
#include <vector>

// Represents a single stored credential.
struct Entry {
    std::string site;
    std::string username;
    std::string password;   // stored decrypted only in memory, never on disk
    std::string category;   // e.g. "Social", "Banking", "Work"
};

class VaultManager {
public:
    explicit VaultManager(const std::string& masterKey);

    void addEntry(const std::string& site, const std::string& username,
                  const std::string& password, const std::string& category);

    bool updateEntry(const std::string& site, const std::string& newPassword);
    bool deleteEntry(const std::string& site);

    const Entry* search(const std::string& site) const;
    void listAll(bool maskPasswords = true) const;
    void checkDuplicates() const;

    bool loadFromFile(const std::string& path);
    bool saveToFile(const std::string& path) const;

    size_t count() const { return entries.size(); }

private:
    std::vector<Entry> entries;
    std::string masterKey; // used to encrypt/decrypt on disk
};

#endif // VAULT_H
