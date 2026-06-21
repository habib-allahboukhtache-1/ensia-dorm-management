#include "domain/Administrator.h"

namespace Domain {

Administrator::Administrator(int id, std::string fullName, std::string username, std::string passwordHash, std::string email,
                             std::string employeeId, int accessLevel)
    : User(id, fullName, username, passwordHash, email, Common::UserRole::ADMINISTRATOR),
      employeeId(employeeId), accessLevel(accessLevel) {}

Common::UserRole Administrator::getRole() const {
    return Common::UserRole::ADMINISTRATOR;
}

void Administrator::manageStudents() {
}

void Administrator::manageDormitories() {
}

std::string Administrator::getEmployeeId() const { return employeeId; }
int Administrator::getAccessLevel() const { return accessLevel; }

} // namespace Domain
