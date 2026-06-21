#include "application/ReportGenerator.h"
#include <fstream>

namespace Application {

ReportGenerator::ReportGenerator(StatisticsManager* sm) : statisticsManager(sm) {}

std::string ReportGenerator::generateOccupancyReport(const Domain::Dormitory& d) {
    return "Occupancy: " + std::to_string(statisticsManager->calculateOccupancyRate(d));
}

std::string ReportGenerator::generateStudentListReport() {
    return "Student Report Dummy";
}

std::string ReportGenerator::generateMenuReport(const Domain::Restaurant& r) {
    return "Menu Report Dummy";
}

bool ReportGenerator::exportToFile(const std::string& content, const std::string& path) {
    std::ofstream file(path);
    if (!file.is_open()) return false;
    file << content;
    return true;
}

} // namespace Application
