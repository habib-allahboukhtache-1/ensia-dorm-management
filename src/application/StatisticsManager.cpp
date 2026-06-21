#include "application/StatisticsManager.h"

namespace Application {

StatisticsManager::StatisticsManager(Infrastructure::IDormitoryRepository* dr, Infrastructure::IRestaurantRepository* rr, Infrastructure::IStudentRepository* sr)
    : dormitoryRepository(dr), restaurantRepository(rr), studentRepository(sr) {}

double StatisticsManager::calculateOccupancyRate(const Domain::Dormitory& d) {
    if (d.getTotalCapacity() == 0) return 0.0;
    // For a more accurate count, we'd sum currentOccupancy of all rooms in this dorm
    // But since this is a domain entity, we'll use its getOccupancyRate if it has rooms,
    // otherwise just return 0. We'll stick to a simple return for now.
    return d.getOccupancyRate();
}

double StatisticsManager::calculateAveragePrice(const Domain::Menu& menu) {
    auto meals = menu.getMeals();
    if (meals.empty()) return 0.0;
    double total = 0;
    for (const auto& m : meals) {
        total += m.getPrice();
    }
    return total / meals.size();
}

std::map<std::string, int> StatisticsManager::countStudentsByDepartment() {
    std::map<std::string, int> counts;
    auto students = studentRepository->findAll();
    for (const auto& s : students) {
        counts[s.getDepartment()]++;
    }
    return counts;
}

double StatisticsManager::getTotalRevenueEstimate(const Domain::Restaurant& r) {
    // Assumption: Estimated 500 meals served daily per menu.
    // Calculate average price across all menus, then multiply.
    auto menus = r.getMenus();
    if (menus.empty()) return 0.0;
    
    double totalMenuAverages = 0;
    int validMenus = 0;
    for (const auto& menu : menus) {
        double avg = calculateAveragePrice(menu);
        if (avg > 0) {
            totalMenuAverages += avg;
            validMenus++;
        }
    }
    if (validMenus == 0) return 0.0;
    
    double overallAvgPrice = totalMenuAverages / validMenus;
    // 500 estimated servings per day * 30 days
    return overallAvgPrice * 500 * 30;
}

int StatisticsManager::getTotalStudents() {
    return studentRepository->findAll().size();
}

int StatisticsManager::getAssignedStudents() {
    int count = 0;
    for (const auto& s : studentRepository->findAll()) {
        if (s.isAssigned()) count++;
    }
    return count;
}

int StatisticsManager::getActiveMenusToday() {
    int count = 0;
    auto rests = restaurantRepository->findAll();
    for (const auto& r : rests) {
        count += r.getMenus().size();
    }
    return count;
}

double StatisticsManager::getGlobalOccupancyRate() {
    int totalCap = 0;
    for (const auto& d : dormitoryRepository->findAll()) {
        totalCap += d.getTotalCapacity();
    }
    if (totalCap == 0) return 0.0;
    return static_cast<double>(getAssignedStudents()) / totalCap;
}

} // namespace Application
