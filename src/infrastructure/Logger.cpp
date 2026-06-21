#include "infrastructure/Logger.h"
#include <iostream>

namespace Infrastructure {

Logger::Logger(std::string logFilePath) : logFilePath(logFilePath) {}

void Logger::info(const std::string& message) const {
    std::cout << "[INFO] " << message << std::endl;
}

void Logger::warning(const std::string& message) const {
    std::cout << "[WARNING] " << message << std::endl;
}

void Logger::error(const std::string& message) const {
    std::cerr << "[ERROR] " << message << std::endl;
}

} // namespace Infrastructure
