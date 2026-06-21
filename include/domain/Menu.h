#pragma once
#include <vector>
#include <string>
#include "Meal.h"
#include "common/Enums.h"

namespace Domain {

class Menu {
private:
    int id;
    std::string date;
    Common::MealCategory mealType;
    std::vector<Meal> meals;

public:
    Menu(int id, std::string date, Common::MealCategory mealType);

    void addMeal(const Meal& m);
    void removeMeal(int mealId);
    std::vector<Meal> getMeals() const;
    int getTotalCalories() const;

    int getId() const;
    std::string getDate() const;
    Common::MealCategory getMealType() const;
};

} // namespace Domain
