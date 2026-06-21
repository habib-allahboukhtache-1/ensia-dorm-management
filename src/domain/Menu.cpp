#include "domain/Menu.h"
#include <algorithm>

namespace Domain {

Menu::Menu(int id, std::string date, Common::MealCategory mealType)
    : id(id), date(date), mealType(mealType) {}

void Menu::addMeal(const Meal& m) {
    meals.push_back(m);
}

void Menu::removeMeal(int mealId) {
    meals.erase(std::remove_if(meals.begin(), meals.end(), 
        [mealId](const Meal& m) { return m.getId() == mealId; }), meals.end());
}

std::vector<Meal> Menu::getMeals() const {
    return meals;
}

int Menu::getTotalCalories() const {
    int total = 0;
    for (const auto& meal : meals) {
        total += meal.getCalories();
    }
    return total;
}

int Menu::getId() const { return id; }
std::string Menu::getDate() const { return date; }
Common::MealCategory Menu::getMealType() const { return mealType; }

} // namespace Domain
