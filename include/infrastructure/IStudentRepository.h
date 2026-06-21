#pragma once
#include <vector>
#include <optional>
#include "domain/Student.h"

namespace Infrastructure {

class IStudentRepository {
public:
    virtual ~IStudentRepository() = default;
    // Returns assigned ID (repository generates it)
    virtual int save(Domain::Student& s) = 0;
    // Returns copy of student; empty optional if not found
    virtual std::optional<Domain::Student> findById(int id) = 0;
    virtual std::vector<Domain::Student> findAll() = 0;
    virtual bool update(const Domain::Student& s) = 0;
    virtual bool remove(int id) = 0;
    // Next available ID (one more than current max, or 1 if empty)
    virtual int nextId() const = 0;
};

} // namespace Infrastructure
