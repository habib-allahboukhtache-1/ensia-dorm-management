#pragma once
#include "IDormitoryRepository.h"
#include "FileManager.h"
#include "JsonSerializer.h"
#include <map>

namespace Infrastructure {

class DormitoryRepository : public IDormitoryRepository {
private:
    FileManager* fileManager;
    JsonSerializer* serializer;
    std::map<int, Domain::Dormitory> data;
    bool corruptionDetected = false;

    void saveAll();

public:
    DormitoryRepository(FileManager* fm, JsonSerializer* js);
    int save(Domain::Dormitory& d) override;
    std::optional<Domain::Dormitory> findById(int id) override;
    std::vector<Domain::Dormitory> findAll() override;
    bool update(const Domain::Dormitory& d) override;
    bool remove(int id) override;
    int nextId() const override;
    
    bool isCorrupted() const { return corruptionDetected; }
};

} // namespace Infrastructure
