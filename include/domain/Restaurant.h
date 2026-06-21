#pragma once
#include <string>
#include <vector>
#include "Menu.h"

namespace Domain {

class Restaurant {
private:
    int id;
    std::string name;
    std::string location;
    int capacity;
    std::vector<Menu> menus;

public:
    Restaurant(int id, std::string name, std::string location, int capacity);

    // Fix 3: upsert — if a menu for same date+category already exists, replace it.
    // Call this only to create a new empty menu; use addMealToMenu for adding meals.
    void addMenu(const Menu& m);

    // Returns the menu matching date+category, or nullptr if not found.
    Menu* getMenuByDateAndCategory(const std::string& date, Common::MealCategory cat);

    // Legacy helper kept for loading from JSON (no duplicate-check needed there).
    Menu* getTodayMenu();
    Menu* getMenuByDate(const std::string& d); // returns first match by date only

    int getId() const;
    std::string getName() const;
    std::string getLocation() const;
    int getCapacity() const;
    const std::vector<Menu>& getMenus() const;
    std::vector<Menu>& getMenusMutable();

    // Next available meal ID across all menus
    int nextMealId() const;
};

} // namespace Domain
