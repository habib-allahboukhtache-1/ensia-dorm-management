#include "domain/University.h"

namespace Domain {

University::University(int id, std::string name, std::string address)
    : id(id), name(name), address(address) {}

void University::addDormitory(const Dormitory& d) {
    dormitories.push_back(d);
}

void University::addRestaurant(const Restaurant& r) {
    restaurants.push_back(r);
}

std::vector<Dormitory*> University::getAllDormitories() {
    std::vector<Dormitory*> result;
    for (auto& d : dormitories) {
        result.push_back(&d);
    }
    return result;
}

std::vector<Restaurant*> University::getAllRestaurants() {
    std::vector<Restaurant*> result;
    for (auto& r : restaurants) {
        result.push_back(&r);
    }
    return result;
}

int University::getId() const { return id; }
std::string University::getName() const { return name; }
std::string University::getAddress() const { return address; }

} // namespace Domain
