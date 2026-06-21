#pragma once
#include <vector>
#include <optional>
#include "domain/Restaurant.h"

namespace Infrastructure {

class IRestaurantRepository {
public:
    virtual ~IRestaurantRepository() = default;
    virtual int save(Domain::Restaurant& r) = 0;
    virtual std::optional<Domain::Restaurant> findById(int id) = 0;
    virtual std::vector<Domain::Restaurant> findAll() = 0;
    virtual bool update(const Domain::Restaurant& r) = 0;
    virtual bool remove(int id) = 0;
    virtual int nextId() const = 0;
};

} // namespace Infrastructure
