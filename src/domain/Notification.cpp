#include "domain/Notification.h"

namespace Domain {

Notification::Notification(int id, std::string message, std::string createdAt)
    : id(id), message(message), createdAt(createdAt), read(false) {}

void Notification::markAsRead() {
    read = true;
}

std::string Notification::getMessage() const { return message; }
int Notification::getId() const { return id; }
std::string Notification::getCreatedAt() const { return createdAt; }
bool Notification::isRead() const { return read; }

} // namespace Domain
