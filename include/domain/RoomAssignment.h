#pragma once
#include <string>

namespace Domain {

class RoomAssignment {
private:
    int id;
    std::string assignedDate;
    std::string releaseDate;
    bool active;

public:
    RoomAssignment(int id, std::string assignedDate, std::string releaseDate, bool active);

    void close();
    bool isActive() const;
    int getDuration() const;

    int getId() const;
    std::string getAssignedDate() const;
    std::string getReleaseDate() const;
};

} // namespace Domain
