#pragma once
#include "IRestaurantRepository.h"
#include "FileManager.h"
#include "JsonSerializer.h"
#include <map>

namespace Infrastructure {

class RestaurantRepository : public IRestaurantRepository {
private:
    FileManager* fileManager;
    JsonSerializer* serializer;
    std::map<int, Domain::Restaurant> data;
    bool corruptionDetected = false;

    void saveAll();

public:
    RestaurantRepository(FileManager* fm, JsonSerializer* js);
    int save(Domain::Restaurant& r) override;
    std::optional<Domain::Restaurant> findById(int id) override;
    std::vector<Domain::Restaurant> findAll() override;
    bool update(const Domain::Restaurant& r) override;
    bool remove(int id) override;
    int nextId() const override;
    
    bool isCorrupted() const { return corruptionDetected; }
};

} // namespace Infrastructure
