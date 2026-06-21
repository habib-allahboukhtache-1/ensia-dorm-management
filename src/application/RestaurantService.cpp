#include "application/RestaurantService.h"

namespace Application {

RestaurantService::RestaurantService(Infrastructure::IRestaurantRepository* repo, Infrastructure::Validator* val)
    : restaurantRepository(repo), validator(val) {}

Common::Result RestaurantService::createMenu(const Domain::Menu& m, int restaurantId) {
    auto r = restaurantRepository->findById(restaurantId);
    if (!r) return Common::Result::fail("Restaurant not found");

    r->addMenu(m); // Fix 3: uses the upsert logic in Domain::Restaurant
    restaurantRepository->update(*r);
    return Common::Result::success();
}

Common::Result RestaurantService::addMealToMenu(Domain::Meal& meal, int restaurantId, const std::string& date, Common::MealCategory cat) {
    if (!validator->isNotEmpty(meal.getName())) return Common::Result::fail("Meal name cannot be empty");
    if (meal.getPrice() < 0) return Common::Result::fail("Meal price cannot be negative");

    auto r = restaurantRepository->findById(restaurantId);
    if (!r) return Common::Result::fail("Restaurant not found");

    auto* existingMenu = r->getMenuByDateAndCategory(date, cat);
    if (!existingMenu) {
        return Common::Result::fail("No menu exists for this date and category");
    }

    // Fix 5: Auto-assign meal ID if needed
    if (meal.getId() <= 0) {
        int nextId = r->nextMealId();
        Domain::Meal assigned(nextId, meal.getName(), meal.getDescription(), meal.getPrice(), meal.getCalories(), meal.getCategory());
        meal = assigned;
    }

    existingMenu->addMeal(meal);
    restaurantRepository->update(*r); // Saves the entire restaurant with updated menu
    
    return Common::Result::success();
}

std::optional<Domain::Menu> RestaurantService::getDailyMenu(int restaurantId, const std::string& d) {
    auto r = restaurantRepository->findById(restaurantId);
    if (r) {
        auto* menu = r->getMenuByDate(d);
        if (menu) return *menu;
    }
    return std::nullopt;
}

std::vector<Domain::Restaurant> RestaurantService::listAllRestaurants() const {
    return restaurantRepository->findAll();
}

std::optional<Domain::Restaurant> RestaurantService::findRestaurantById(int id) const {
    return restaurantRepository->findById(id);
}

} // namespace Application
