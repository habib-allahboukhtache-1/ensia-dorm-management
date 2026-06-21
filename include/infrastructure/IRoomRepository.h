#pragma once
#include <vector>
#include <optional>
#include "domain/Room.h"
#include "domain/Dormitory.h"

namespace Infrastructure {

class IRoomRepository {
public:
    virtual ~IRoomRepository() = default;
    virtual int save(Domain::Room& r) = 0;
    virtual std::optional<Domain::Room> findById(int id) = 0;
    virtual std::vector<Domain::Room> findByDormitory(int dormitoryId) = 0;
    virtual bool update(const Domain::Room& r) = 0;
    virtual bool remove(int id) = 0;
    virtual int nextId() const = 0;
};

} // namespace Infrastructure
