#pragma once
#include "User.h"
#include <string>

namespace Domain {

class Administrator : public User {
private:
    std::string employeeId;
    int accessLevel;

public:
    Administrator(int id, std::string fullName, std::string username, std::string passwordHash, std::string email,
                  std::string employeeId, int accessLevel);

    Common::UserRole getRole() const override;
    void manageStudents();
    void manageDormitories();

    std::string getEmployeeId() const;
    int getAccessLevel() const;
};

} // namespace Domain
