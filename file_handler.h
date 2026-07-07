#ifndef FILE_HANDLER_H
#define FILE_HANDLER_H

#include <string>

// Thin wrapper around raw file I/O so vault.cpp doesn't deal with
// fstream directly. Keeps encryption/serialization logic separate
// from disk access.
class FileHandler {
public:
    static bool writeToFile(const std::string& path, const std::string& content);
    static bool readFromFile(const std::string& path, std::string& outContent);
    static bool fileExists(const std::string& path);
};

#endif // FILE_HANDLER_H
