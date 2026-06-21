#pragma once
#include <string>

namespace Infrastructure {

class FileManager {
private:
    std::string basePath;

public:
    explicit FileManager(std::string basePath);
    std::string readFile(const std::string& path) const;
    bool writeFile(const std::string& path, const std::string& content) const;
    bool fileExists(const std::string& path) const;
    bool deleteFile(const std::string& path) const;
    
    // Backup functionality
    bool backupExists(const std::string& path) const;
    bool restoreFromBackup(const std::string& path) const;
};

} // namespace Infrastructure
