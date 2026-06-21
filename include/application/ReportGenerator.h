#pragma once
#include "application/StatisticsManager.h"
#include "domain/Dormitory.h"
#include "domain/Restaurant.h"
#include <string>

namespace Application {

class ReportGenerator {
private:
    StatisticsManager* statisticsManager;

public:
    explicit ReportGenerator(StatisticsManager* sm);
    std::string generateOccupancyReport(const Domain::Dormitory& d);
    std::string generateStudentListReport();
    std::string generateMenuReport(const Domain::Restaurant& r);
    bool exportToFile(const std::string& content, const std::string& path);
};

} // namespace Application
