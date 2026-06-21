#pragma once
#include <string>

namespace Infrastructure {

class Validator {
public:
    bool isValidEmail(const std::string& email) const;
    bool isValidStudentNumber(const std::string& num) const;
    bool isNotEmpty(const std::string& value) const;
    bool isWithinCapacity(int current, int max) const;
};

} // namespace Infrastructure
