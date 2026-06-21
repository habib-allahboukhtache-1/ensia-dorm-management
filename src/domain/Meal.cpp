#include "domain/Meal.h"

namespace Domain {

Meal::Meal(int id, std::string name, std::string description, double price, int calories, Common::MealCategory category)
    : id(id), name(name), description(description), price(price), calories(calories), category(category) {}

double Meal::getPrice() const { return price; }

std::string Meal::getInfo() const {
    return name + " - " + description;
}

int Meal::getId() const { return id; }
std::string Meal::getName() const { return name; }
std::string Meal::getDescription() const { return description; }
int Meal::getCalories() const { return calories; }
Common::MealCategory Meal::getCategory() const { return category; }

} // namespace Domain
