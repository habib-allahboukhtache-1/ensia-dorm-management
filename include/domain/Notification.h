#pragma once
#include <string>

namespace Domain {

class Notification {
private:
    int id;
    std::string message;
    std::string createdAt;
    bool read;

public:
    Notification(int id, std::string message, std::string createdAt);

    void markAsRead();
    std::string getMessage() const;
    
    int getId() const;
    std::string getCreatedAt() const;
    bool isRead() const;
};

} // namespace Domain
