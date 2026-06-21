#pragma once
#include <string>
#include <vector>
#include "Room.h"

namespace Domain {

class Dormitory {
private:
    int id;
    std::string name;
    std::string address;
    int totalCapacity;
    std::vector<Room> rooms;

public:
    Dormitory(int id, std::string name, std::string address, int totalCapacity);

    void addRoom(const Room& r);
    void removeRoom(int roomId);
    std::vector<Room*> getAvailableRooms();
    double getOccupancyRate() const;
    Room* findRoom(int roomId);

    int getId() const;
    std::string getName() const;
    std::string getAddress() const;
    int getTotalCapacity() const;
    const std::vector<Room>& getRooms() const;
};

} // namespace Domain
