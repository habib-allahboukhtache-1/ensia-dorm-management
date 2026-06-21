#include "infrastructure/FileManager.h"
#include <fstream>
#include <filesystem>

namespace Infrastructure {

FileManager::FileManager(std::string basePath) : basePath(basePath) {}

std::string FileManager::readFile(const std::string& path) const {
    std::ifstream file(basePath + "/" + path);
    if (!file.is_open()) return "";
    return std::string((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
}

bool FileManager::writeFile(const std::string& path, const std::string& content) const {
    std::string fullPath = basePath + "/" + path;
    
    // If file exists, create a backup before overwriting
    if (std::filesystem::exists(fullPath)) {
        std::filesystem::copy_file(fullPath, fullPath + ".bak", std::filesystem::copy_options::overwrite_existing);
    }
    
    std::ofstream file(fullPath);
    if (!file.is_open()) return false;
    file << content;
    return true;
}

bool FileManager::fileExists(const std::string& path) const {
    return std::filesystem::exists(basePath + "/" + path);
}

bool FileManager::deleteFile(const std::string& path) const {
    return std::filesystem::remove(basePath + "/" + path);
}

bool FileManager::backupExists(const std::string& path) const {
    return std::filesystem::exists(basePath + "/" + path + ".bak");
}

bool FileManager::restoreFromBackup(const std::string& path) const {
    std::string fullPath = basePath + "/" + path;
    std::string backupPath = fullPath + ".bak";
    if (std::filesystem::exists(backupPath)) {
        std::filesystem::copy_file(backupPath, fullPath, std::filesystem::copy_options::overwrite_existing);
        return true;
    }
    return false;
}

} // namespace Infrastructure
