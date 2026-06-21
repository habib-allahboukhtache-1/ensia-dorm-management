#include "domain/User.h"

namespace Domain {

User::User(int id, std::string fullName, std::string username, std::string passwordHash, std::string email, Common::UserRole role)
    : id(id), fullName(fullName), username(username), passwordHash(passwordHash), email(email), role(role) {}

bool User::login(const std::string& username, const std::string& password) const {
    return this->username == username && this->passwordHash == password;
}

void User::logout() {
}

void User::changePassword(const std::string& newPassword) {
    this->passwordHash = newPassword;
}

int User::getId() const { return id; }
std::string User::getFullName() const { return fullName; }
std::string User::getUsername() const { return username; }
std::string User::getEmail() const { return email; }
std::string User::getPasswordHash() const { return passwordHash; }

} // namespace Domain
