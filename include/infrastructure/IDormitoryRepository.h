#pragma once
#include <vector>
#include <optional>
#include "domain/Dormitory.h"

namespace Infrastructure {

class IDormitoryRepository {
public:
    virtual ~IDormitoryRepository() = default;
    virtual int save(Domain::Dormitory& d) = 0;
    virtual std::optional<Domain::Dormitory> findById(int id) = 0;
    virtual std::vector<Domain::Dormitory> findAll() = 0;
    virtual bool update(const Domain::Dormitory& d) = 0;
    virtual bool remove(int id) = 0;
    virtual int nextId() const = 0;
};

} // namespace Infrastructure
