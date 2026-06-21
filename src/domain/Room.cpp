#include "domain/Room.h"
#include <algorithm>

namespace Domain {

Room::Room(int id, std::string roomNumber, int capacity, int currentOccupancy, Common::RoomStatus status)
    : id(id), roomNumber(roomNumber), capacity(capacity), currentOccupancy(currentOccupancy), status(status) {}

bool Room::isAvailable() const {
    return status == Common::RoomStatus::AVAILABLE && currentOccupancy < capacity;
}

bool Room::assignStudentById(int studentId) {
    if (!isAvailable()) return false;
    if (hasOccupant(studentId)) return false; // already here
    occupantIds.push_back(studentId);
    currentOccupancy++;
    if (currentOccupancy >= capacity) {
        status = Common::RoomStatus::FULL;
    }
    return true;
}

bool Room::removeStudentById(int studentId) {
    auto it = std::find(occupantIds.begin(), occupantIds.end(), studentId);
    if (it == occupantIds.end()) return false;
    occupantIds.erase(it);
    currentOccupancy--;
    if (status == Common::RoomStatus::FULL) {
        status = Common::RoomStatus::AVAILABLE;
    }
    return true;
}

bool Room::hasOccupant(int studentId) const {
    return std::find(occupantIds.begin(), occupantIds.end(), studentId) != occupantIds.end();
}

Common::RoomStatus Room::getStatus() const { return status; }
void Room::setStatus(Common::RoomStatus s) { status = s; }

int Room::getId() const { return id; }
std::string Room::getRoomNumber() const { return roomNumber; }
int Room::getCapacity() const { return capacity; }
int Room::getCurrentOccupancy() const { return currentOccupancy; }

void Room::addAssignment(const RoomAssignment& ra) {
    assignments.push_back(ra);
}

std::vector<RoomAssignment> Room::getAssignments() const {
    return assignments;
}

const std::vector<int>& Room::getOccupantIds() const {
    return occupantIds;
}

} // namespace Domain
