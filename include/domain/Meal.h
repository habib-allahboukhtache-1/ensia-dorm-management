#pragma once
#include <string>
#include "common/Enums.h"

namespace Domain {

class Meal {
private:
    int id;
    std::string name;
    std::string description;
    double price;
    int calories;
    Common::MealCategory category;

public:
    Meal(int id, std::string name, std::string description, double price, int calories, Common::MealCategory category);

    double getPrice() const;
    std::string getInfo() const;

    int getId() const;
    std::string getName() const;
    std::string getDescription() const;
    int getCalories() const;
    Common::MealCategory getCategory() const;
};

} // namespace Domain
