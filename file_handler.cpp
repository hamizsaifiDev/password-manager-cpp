#include "file_handler.h"
#include <fstream>
#include <sys/stat.h>

bool FileHandler::writeToFile(const std::string& path, const std::string& content) {
    std::ofstream out(path, std::ios::binary | std::ios::trunc);
    if (!out.is_open()) return false;
    out << content;
    out.close();
    return true;
}

bool FileHandler::readFromFile(const std::string& path, std::string& outContent) {
    std::ifstream in(path, std::ios::binary);
    if (!in.is_open()) return false;
    outContent.assign((std::istreambuf_iterator<char>(in)),
                       std::istreambuf_iterator<char>());
    in.close();
    return true;
}

bool FileHandler::fileExists(const std::string& path) {
    struct stat buffer;
    return (stat(path.c_str(), &buffer) == 0);
}
