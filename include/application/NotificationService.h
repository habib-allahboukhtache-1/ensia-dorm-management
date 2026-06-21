#pragma once
#include "domain/User.h"
#include "domain/Notification.h"
#include "infrastructure/Logger.h"
#include <vector>

namespace Application {

class NotificationService {
private:
    Infrastructure::Logger* logger;

public:
    explicit NotificationService(Infrastructure::Logger* logger);
    Domain::Notification send(Domain::User& user, const std::string& message);
    void broadcast(std::vector<Domain::User*> users, const std::string& message);
};

} // namespace Application
