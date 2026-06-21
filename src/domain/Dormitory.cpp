#include "domain/Dormitory.h"
#include <algorithm>

namespace Domain {

Dormitory::Dormitory(int id, std::string name, std::string address, int totalCapacity)
    : id(id), name(name), address(address), totalCapacity(totalCapacity) {}

void Dormitory::addRoom(const Room& r) {
    rooms.push_back(r);
}

void Dormitory::removeRoom(int roomId) {
    rooms.erase(std::remove_if(rooms.begin(), rooms.end(), 
        [roomId](const Room& r) { return r.getId() == roomId; }), rooms.end());
}

std::vector<Room*> Dormitory::getAvailableRooms() {
    std::vector<Room*> available;
    for (auto& room : rooms) {
        if (room.isAvailable()) {
            available.push_back(&room);
        }
    }
    return available;
}

Domain::Room* Dormitory::findRoom(int roomId) {
    for (auto& room : rooms) {
        if (room.getId() == roomId) {
            return &room;
        }
    }
    return nullptr;
}

double Dormitory::getOccupancyRate() const {
    if (totalCapacity == 0) return 0.0;
    int current = 0;
    for (const auto& room : rooms) {
        current += room.getCurrentOccupancy();
    }
    return static_cast<double>(current) / totalCapacity;
}

int Dormitory::getId() const { return id; }
std::string Dormitory::getName() const { return name; }
std::string Dormitory::getAddress() const { return address; }
int Dormitory::getTotalCapacity() const { return totalCapacity; }
const std::vector<Room>& Dormitory::getRooms() const { return rooms; }

} // namespace Domain
