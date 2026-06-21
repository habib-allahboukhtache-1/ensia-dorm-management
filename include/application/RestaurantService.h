#pragma once
#include "infrastructure/IRestaurantRepository.h"
#include "infrastructure/Validator.h"
#include "domain/Restaurant.h"
#include "domain/Menu.h"
#include "common/Result.h"
#include <optional>
#include <vector>

namespace Application {

class RestaurantService {
private:
    Infrastructure::IRestaurantRepository* restaurantRepository;
    Infrastructure::Validator* validator;

public:
    RestaurantService(Infrastructure::IRestaurantRepository* repo, Infrastructure::Validator* val);
    
    // Fix 6, 7
    Common::Result createMenu(const Domain::Menu& m, int restaurantId);
    Common::Result addMealToMenu(Domain::Meal& meal, int restaurantId, const std::string& date, Common::MealCategory cat);
    
    std::optional<Domain::Menu> getDailyMenu(int restaurantId, const std::string& d);
    std::vector<Domain::Restaurant> listAllRestaurants() const;
    std::optional<Domain::Restaurant> findRestaurantById(int id) const;
};

} // namespace Application
