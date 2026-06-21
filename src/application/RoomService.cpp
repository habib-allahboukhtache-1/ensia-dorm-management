#include "application/RoomService.h"
#include "infrastructure/RoomRepository.h"

namespace Application {

RoomService::RoomService(Infrastructure::IRoomRepository* repo, Infrastructure::Validator* val)
    : roomRepository(repo), validator(val) {}

Common::Result RoomService::addRoomToDormitory(Domain::Room& r, int dormitoryId) {
    if (!validator->isNotEmpty(r.getRoomNumber())) return Common::Result::fail("Room number cannot be empty");
    if (r.getCapacity() <= 0) return Common::Result::fail("Room capacity must be greater than zero");

    // Fix 5: ID assigned inside save
    roomRepository->save(r);
    
    // Set foreign key
    auto* concreteRepo = dynamic_cast<Infrastructure::RoomRepository*>(roomRepository);
    if (concreteRepo) {
        concreteRepo->setRoomDormitory(r.getId(), dormitoryId);
    }
    
    return Common::Result::success();
}

void RoomService::updateRoomStatus(int roomId, Common::RoomStatus status) {
    auto r = roomRepository->findById(roomId);
    if (r) {
        r->setStatus(status);
        roomRepository->update(*r);
    }
}

std::vector<Domain::Room> RoomService::findAvailableRoomsForDormitory(int dormitoryId) {
    std::vector<Domain::Room> available;
    auto rooms = roomRepository->findByDormitory(dormitoryId);
    for (const auto& r : rooms) {
        if (r.isAvailable()) {
            available.push_back(r);
        }
    }
    return available;
}

std::vector<Domain::Room> RoomService::listRoomsForDormitory(int dormitoryId) const {
    return roomRepository->findByDormitory(dormitoryId);
}

std::optional<Domain::Room> RoomService::findRoomById(int id) const {
    return roomRepository->findById(id);
}

int RoomService::nextRoomId() const {
    return roomRepository->nextId();
}

} // namespace Application
