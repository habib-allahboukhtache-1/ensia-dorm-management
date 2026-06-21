#pragma once
#include <string>

namespace Infrastructure {

class Logger {
private:
    std::string logFilePath;

public:
    explicit Logger(std::string logFilePath);
    void info(const std::string& message) const;
    void warning(const std::string& message) const;
    void error(const std::string& message) const;
};

} // namespace Infrastructure
