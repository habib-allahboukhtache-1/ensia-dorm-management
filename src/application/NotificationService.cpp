#include "application/NotificationService.h"

namespace Application {

NotificationService::NotificationService(Infrastructure::Logger* logger) : logger(logger) {}

Domain::Notification NotificationService::send(Domain::User& user, const std::string& message) {
    logger->info("Sending notification to " + user.getUsername() + ": " + message);
    return Domain::Notification(0, message, "now");
}

void NotificationService::broadcast(std::vector<Domain::User*> users, const std::string& message) {
    for (auto* user : users) {
        send(*user, message);
    }
}

} // namespace Application
