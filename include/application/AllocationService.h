#pragma once
#include "infrastructure/IRoomRepository.h"
#include "infrastructure/IStudentRepository.h"
#include "application/NotificationService.h"
#include "domain/Student.h"
#include "domain/Room.h"
#include "domain/RoomAssignment.h"
#include "domain/Dormitory.h"
#include "common/Result.h"

namespace Application {

class AllocationService {
private:
    Infrastructure::IRoomRepository* roomRepository;
    Infrastructure::IStudentRepository* studentRepository;
    NotificationService* notificationService;

public:
    AllocationService(Infrastructure::IRoomRepository* rr, Infrastructure::IStudentRepository* sr, NotificationService* ns);
    
    // Fix 1 & 4: takes IDs instead of raw pointers.
    // Checks if the student is already assigned elsewhere before assigning.
    Common::Result assignStudentToRoom(int studentId, int roomId);
    
    // Fix 1 & 2: takes ID. Used for cascade delete.
    Common::Result releaseStudentFromRoom(int studentId);
    
    Common::Result transferStudent(int studentId, int newRoomId);
    void autoAllocate(std::vector<Domain::Student>& students, int dormitoryId);
};

} // namespace Application
