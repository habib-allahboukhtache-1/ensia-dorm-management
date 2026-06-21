#include "domain/Restaurant.h"

namespace Domain {

Restaurant::Restaurant(int id, std::string name, std::string location, int capacity)
    : id(id), name(name), location(location), capacity(capacity) {}

// Fix 3: addMenu is now an upsert by (date, category).
// When loading from JSON this is called per stored menu — no duplicates exist there.
// When creating a new menu from the UI, it replaces any existing matching entry
// so you can never end up with two menus for the same date+category.
void Restaurant::addMenu(const Menu& m) {
    for (auto& existing : menus) {
        if (existing.getDate() == m.getDate() && existing.getMealType() == m.getMealType()) {
            existing = m; // replace in-place
            return;
        }
    }
    menus.push_back(m); // genuinely new combination
}

Menu* Restaurant::getMenuByDateAndCategory(const std::string& date, Common::MealCategory cat) {
    for (auto& m : menus) {
        if (m.getDate() == date && m.getMealType() == cat) return &m;
    }
    return nullptr;
}

Menu* Restaurant::getTodayMenu() {
    if (menus.empty()) return nullptr;
    return &menus.back();
}

Menu* Restaurant::getMenuByDate(const std::string& d) {
    for (auto& m : menus) {
        if (m.getDate() == d) return &m;
    }
    return nullptr;
}

int Restaurant::nextMealId() const {
    int maxId = 0;
    for (const auto& menu : menus)
        for (const auto& meal : menu.getMeals())
            if (meal.getId() > maxId) maxId = meal.getId();
    return maxId + 1;
}

int Restaurant::getId() const { return id; }
std::string Restaurant::getName() const { return name; }
std::string Restaurant::getLocation() const { return location; }
int Restaurant::getCapacity() const { return capacity; }
const std::vector<Menu>& Restaurant::getMenus() const { return menus; }
std::vector<Menu>& Restaurant::getMenusMutable() { return menus; }

} // namespace Domain
