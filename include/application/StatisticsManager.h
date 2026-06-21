#pragma once
#include "infrastructure/IDormitoryRepository.h"
#include "infrastructure/IRestaurantRepository.h"
#include "infrastructure/IStudentRepository.h"
#include <map>
#include <string>

namespace Application {

class StatisticsManager {
private:
    Infrastructure::IDormitoryRepository* dormitoryRepository;
    Infrastructure::IRestaurantRepository* restaurantRepository;
    Infrastructure::IStudentRepository* studentRepository;

public:
    StatisticsManager(Infrastructure::IDormitoryRepository* dr, Infrastructure::IRestaurantRepository* rr, Infrastructure::IStudentRepository* sr);
    double calculateOccupancyRate(const Domain::Dormitory& d);
    double calculateAveragePrice(const Domain::Menu& menu);
    std::map<std::string, int> countStudentsByDepartment();
    double getTotalRevenueEstimate(const Domain::Restaurant& r);
    int getTotalStudents();
    int getAssignedStudents();
    int getActiveMenusToday();
    double getGlobalOccupancyRate();
};

} // namespace Application
