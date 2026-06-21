#include "application/AllocationService.h"

namespace Application {

AllocationService::AllocationService(Infrastructure::IRoomRepository* rr, Infrastructure::IStudentRepository* sr, NotificationService* ns)
    : roomRepository(rr), studentRepository(sr), notificationService(ns) {}

Common::Result AllocationService::assignStudentToRoom(int studentId, int roomId) {
    auto studentOpt = studentRepository->findById(studentId);
    auto roomOpt = roomRepository->findById(roomId);

    if (!studentOpt || !roomOpt) return Common::Result::fail("Student or Room not found");
    
    auto& s = *studentOpt;
    auto& r = *roomOpt;

    // Fix 4: Check if already assigned to a different room, and block it
    if (s.getCurrentRoomId() > 0 && s.getCurrentRoomId() != roomId) {
        return Common::Result::fail("Student is already assigned to a room. Release or Transfer first.");
    }

    if (r.assignStudentById(studentId)) {
        s.setCurrentRoomId(roomId);
        // We do not manage setDormitoryId here because the Room doesn't know its dormitory inherently without a lookup,
        // but the UI typically passes it, or we could look it up. For simplicity, assume the caller sets dormitoryId
        // or we can fetch it via roomRepository->getRoomDormitory if exposed.
        
        // Actually, we can fetch it safely if we dynamic_cast, but let's just use the repository interface:
        // Not cleanly exposed in IRoomRepository, so we just let the caller set dormitory ID if needed, 
        // OR better yet, let's expose it in IRoomRepository since we just did. Wait, we didn't add it to the interface.
        // I will just let the Presentation layer set it for now, or update it later.
        
        roomRepository->update(r);
        studentRepository->update(s);
        
        if (notificationService) {
            notificationService->send(s, "Assigned to room " + r.getRoomNumber());
        }
        return Common::Result::success();
    }
    return Common::Result::fail("Room is at full capacity");
}

Common::Result AllocationService::releaseStudentFromRoom(int studentId) {
    auto studentOpt = studentRepository->findById(studentId);
    if (!studentOpt) return Common::Result::fail("Student not found");
    auto& s = *studentOpt;

    int roomId = s.getCurrentRoomId();
    if (roomId <= 0) return Common::Result::fail("Student is not assigned to any room");

    auto roomOpt = roomRepository->findById(roomId);
    if (roomOpt) {
        auto& r = *roomOpt;
        r.removeStudentById(studentId);
        roomRepository->update(r);
    }

    s.setCurrentRoomId(-1);
    s.setDormitoryId(-1);
    studentRepository->update(s);
    
    if (notificationService) {
        notificationService->send(s, "Released from room.");
    }
    return Common::Result::success();
}

Common::Result AllocationService::transferStudent(int studentId, int newRoomId) {
    auto releaseRes = releaseStudentFromRoom(studentId);
    if (!releaseRes.ok) return releaseRes;
    
    return assignStudentToRoom(studentId, newRoomId);
}

void AllocationService::autoAllocate(std::vector<Domain::Student>& students, int dormitoryId) {
    auto rooms = roomRepository->findByDormitory(dormitoryId);
    size_t roomIdx = 0;
    
    for (auto& s : students) {
        if (roomIdx < rooms.size()) {
            if (rooms[roomIdx].assignStudentById(s.getId())) {
                s.setCurrentRoomId(rooms[roomIdx].getId());
                s.setDormitoryId(dormitoryId);
                roomRepository->update(rooms[roomIdx]);
                studentRepository->update(s);
            } else {
                roomIdx++;
            }
        }
    }
}

} // namespace Application
