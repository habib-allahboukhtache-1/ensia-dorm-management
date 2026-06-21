#pragma once
#include <string>
#include <vector>
#include "Dormitory.h"
#include "Restaurant.h"

namespace Domain {

class University {
private:
    int id;
    std::string name;
    std::string address;
    std::vector<Dormitory> dormitories;
    std::vector<Restaurant> restaurants;

public:
    University(int id, std::string name, std::string address);

    void addDormitory(const Dormitory& d);
    void addRestaurant(const Restaurant& r);
    std::vector<Dormitory*> getAllDormitories();
    std::vector<Restaurant*> getAllRestaurants();

    int getId() const;
    std::string getName() const;
    std::string getAddress() const;
};

} // namespace Domain
