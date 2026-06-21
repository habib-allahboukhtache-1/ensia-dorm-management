#pragma once
#include "IStudentRepository.h"
#include "FileManager.h"
#include "JsonSerializer.h"
#include <map>

namespace Infrastructure {

class StudentRepository : public IStudentRepository {
private:
    FileManager* fileManager;
    JsonSerializer* serializer;
    std::map<int, Domain::Student> data;
    std::map<int, int> studentRooms;      // studentId -> roomId (-1 = unassigned)
    std::map<int, int> studentDormitories; // studentId -> dormId (-1 = unassigned)
    bool corruptionDetected = false;

    void saveAll();

public:
    StudentRepository(FileManager* fm, JsonSerializer* js);
    int save(Domain::Student& s) override;
    std::optional<Domain::Student> findById(int id) override;
    std::vector<Domain::Student> findAll() override;
    bool update(const Domain::Student& s) override;
    bool remove(int id) override;
    int nextId() const override;
    
    bool isCorrupted() const { return corruptionDetected; }
};

} // namespace Infrastructure
