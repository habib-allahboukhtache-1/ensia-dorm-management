#include "domain/Student.h"

namespace Domain {

Student::Student(int id, std::string fullName, std::string username, std::string passwordHash,
                 std::string email, std::string studentNumber, std::string department, int enrollmentYear)
    : User(id, fullName, username, passwordHash, email, Common::UserRole::STUDENT),
      studentNumber(studentNumber), department(department), enrollmentYear(enrollmentYear),
      currentRoomId(-1), dormitoryId(-1) {}

Common::UserRole Student::getRole() const {
    return Common::UserRole::STUDENT;
}

int Student::getCurrentRoomId() const { return currentRoomId; }
void Student::setCurrentRoomId(int roomId) { currentRoomId = roomId; }

int Student::getDormitoryId() const { return dormitoryId; }
void Student::setDormitoryId(int dormId) { dormitoryId = dormId; }

bool Student::isAssigned() const { return currentRoomId > 0; }

std::string Student::getStudentNumber() const { return studentNumber; }
std::string Student::getDepartment() const { return department; }
int Student::getEnrollmentYear() const { return enrollmentYear; }

} // namespace Domain
