#pragma once
#include <string>
#include <vector>
#include "common/Enums.h"
#include "RoomAssignment.h"

namespace Domain {

// Room no longer holds raw Student* pointers. It stores occupant IDs only.
// This eliminates dangling-pointer risk when students are updated/removed
// from the repository while a Room object still exists in memory.
class Room {
private:
    int id;
    std::string roomNumber;
    int capacity;
    int currentOccupancy;
    Common::RoomStatus status;
    std::vector<RoomAssignment> assignments;
    std::vector<int> occupantIds; // IDs only — resolve via StudentRepository when needed

public:
    Room(int id, std::string roomNumber, int capacity, int currentOccupancy, Common::RoomStatus status);

    bool isAvailable() const;

    // Assign/remove by student ID (no raw pointers crossing layers)
    bool assignStudentById(int studentId);
    bool removeStudentById(int studentId);

    Common::RoomStatus getStatus() const;
    void setStatus(Common::RoomStatus s);

    int getId() const;
    std::string getRoomNumber() const;
    int getCapacity() const;
    int getCurrentOccupancy() const;
    void addAssignment(const RoomAssignment& ra);
    std::vector<RoomAssignment> getAssignments() const;
    const std::vector<int>& getOccupantIds() const;

    bool hasOccupant(int studentId) const;
};

} // namespace Domain
