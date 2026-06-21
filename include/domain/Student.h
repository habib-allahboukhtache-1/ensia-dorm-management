#pragma once
#include "User.h"
#include <string>

namespace Domain {

// Student stores its room/dormitory assignment as IDs only.
// No raw pointer cross-references — look up via repository when needed.
class Student : public User {
private:
    std::string studentNumber;
    std::string department;
    int enrollmentYear;
    int currentRoomId;    // -1 = not assigned
    int dormitoryId;      // -1 = not assigned

public:
    Student(int id, std::string fullName, std::string username, std::string passwordHash,
            std::string email, std::string studentNumber, std::string department, int enrollmentYear);

    Common::UserRole getRole() const override;

    int getCurrentRoomId() const;
    void setCurrentRoomId(int roomId);

    int getDormitoryId() const;
    void setDormitoryId(int dormId);

    // Convenience helpers
    bool isAssigned() const;

    std::string getStudentNumber() const;
    std::string getDepartment() const;
    int getEnrollmentYear() const;
};

} // namespace Domain
