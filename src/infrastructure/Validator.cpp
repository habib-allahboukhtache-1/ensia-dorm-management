#include "infrastructure/Validator.h"

namespace Infrastructure {

bool Validator::isValidEmail(const std::string& email) const {
    return email.find('@') != std::string::npos;
}

bool Validator::isValidStudentNumber(const std::string& num) const {
    return !num.empty();
}

bool Validator::isNotEmpty(const std::string& value) const {
    return !value.empty();
}

bool Validator::isWithinCapacity(int current, int max) const {
    return current < max;
}

} // namespace Infrastructure
