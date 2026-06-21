#pragma once
#include "infrastructure/IDormitoryRepository.h"
#include "infrastructure/IRoomRepository.h"
#include "infrastructure/Validator.h"
#include "domain/Dormitory.h"
#include "common/Result.h"
#include <optional>

namespace Application {

class DormitoryService {
private:
    Infrastructure::IDormitoryRepository* dormitoryRepository;
    Infrastructure::IRoomRepository* roomRepository; // needed for cascade checks (Fix 2)
    Infrastructure::Validator* validator;

public:
    DormitoryService(Infrastructure::IDormitoryRepository* repo,
                     Infrastructure::IRoomRepository* roomRepo,
                     Infrastructure::Validator* val);

    Common::Result createDormitory(Domain::Dormitory& d); // Fix 5: id assigned here
    Common::Result updateDormitory(const Domain::Dormitory& d);
    // Fix 2: blocks deletion if dormitory has rooms with active occupants
    Common::Result deleteDormitory(int id);
    double getOccupancyReport(int dormitoryId);
    std::vector<Domain::Dormitory> listAllDormitories() const;
    std::optional<Domain::Dormitory> findDormitoryById(int id) const;
    int nextDormitoryId() const;
};

} // namespace Application
