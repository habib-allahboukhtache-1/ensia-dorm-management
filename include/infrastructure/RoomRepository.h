#pragma once
#include "IRoomRepository.h"
#include "FileManager.h"
#include "JsonSerializer.h"
#include <map>

namespace Infrastructure {

class RoomRepository : public IRoomRepository {
private:
    FileManager* fileManager;
    JsonSerializer* serializer;
    std::map<int, Domain::Room> data;
    std::map<int, int> roomDormitories; // roomId -> dormitoryId
    bool corruptionDetected = false;

    void saveAll();

public:
    RoomRepository(FileManager* fm, JsonSerializer* js);
    int save(Domain::Room& r) override;
    std::optional<Domain::Room> findById(int id) override;
    std::vector<Domain::Room> findByDormitory(int dormitoryId) override;
    bool update(const Domain::Room& r) override;
    bool remove(int id) override;
    int nextId() const override;

    // Helper used by RoomService to set the dormitory association
    void setRoomDormitory(int roomId, int dormitoryId);
    int getRoomDormitory(int roomId) const;
    
    bool isCorrupted() const { return corruptionDetected; }
};

} // namespace Infrastructure
