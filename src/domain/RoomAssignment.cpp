#include "domain/RoomAssignment.h"

namespace Domain {

RoomAssignment::RoomAssignment(int id, std::string assignedDate, std::string releaseDate, bool active)
    : id(id), assignedDate(assignedDate), releaseDate(releaseDate), active(active) {}

void RoomAssignment::close() {
    active = false;
}

bool RoomAssignment::isActive() const {
    return active;
}

int RoomAssignment::getDuration() const {
    return 0; 
}

int RoomAssignment::getId() const { return id; }
std::string RoomAssignment::getAssignedDate() const { return assignedDate; }
std::string RoomAssignment::getReleaseDate() const { return releaseDate; }

} // namespace Domain
