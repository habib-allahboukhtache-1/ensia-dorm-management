#pragma once
#include <string>
#include "common/Enums.h"

namespace Domain {

class User {
protected:
    int id;
    std::string fullName;
    std::string username;
    std::string email;
    Common::UserRole role;

private:
    std::string passwordHash;

public:
    User(int id, std::string fullName, std::string username, std::string passwordHash, std::string email, Common::UserRole role);
    virtual ~User() = default;

    bool login(const std::string& username, const std::string& password) const;
    void logout();
    void changePassword(const std::string& newPassword);
    virtual Common::UserRole getRole() const = 0;

    int getId() const;
    std::string getFullName() const;
    std::string getUsername() const;
    std::string getEmail() const;
    std::string getPasswordHash() const;
};

} // namespace Domain
