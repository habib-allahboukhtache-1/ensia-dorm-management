#pragma once
#include "infrastructure/IRoomRepository.h"
#include "infrastructure/Validator.h"
#include "domain/Room.h"
#include "domain/Dormitory.h"
#include "common/Result.h"
#include <optional>
#include <vector>

namespace Application {

class RoomService {
private:
    Infrastructure::IRoomRepository* roomRepository;
    Infrastructure::Validator* validator;

public:
    RoomService(Infrastructure::IRoomRepository* repo, Infrastructure::Validator* val);

    Common::Result addRoomToDormitory(Domain::Room& r, int dormitoryId); // Fix 5: no Dormitory& needed
    void updateRoomStatus(int roomId, Common::RoomStatus status);
    std::vector<Domain::Room> findAvailableRoomsForDormitory(int dormitoryId);
    std::vector<Domain::Room> listRoomsForDormitory(int dormitoryId) const;
    std::optional<Domain::Room> findRoomById(int id) const;
    int nextRoomId() const;
};

} // namespace Application
