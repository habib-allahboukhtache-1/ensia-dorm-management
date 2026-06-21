#include "application/DormitoryService.h"

namespace Application {

DormitoryService::DormitoryService(Infrastructure::IDormitoryRepository* repo,
                                   Infrastructure::IRoomRepository* roomRepo,
                                   Infrastructure::Validator* val)
    : dormitoryRepository(repo), roomRepository(roomRepo), validator(val) {}

Common::Result DormitoryService::createDormitory(Domain::Dormitory& d) {
    if (!validator->isNotEmpty(d.getName())) return Common::Result::fail("Dormitory name cannot be empty");
    if (!validator->isNotEmpty(d.getAddress())) return Common::Result::fail("Address cannot be empty");

    dormitoryRepository->save(d);
    return Common::Result::success();
}

Common::Result DormitoryService::updateDormitory(const Domain::Dormitory& d) {
    if (!validator->isNotEmpty(d.getName())) return Common::Result::fail("Dormitory name cannot be empty");

    if (dormitoryRepository->update(d)) {
        return Common::Result::success();
    }
    return Common::Result::fail("Dormitory not found");
}

Common::Result DormitoryService::deleteDormitory(int id) {
    // Fix 2: Block deletion if any rooms have occupants
    auto rooms = roomRepository->findByDormitory(id);
    for (const auto& r : rooms) {
        if (r.getCurrentOccupancy() > 0) {
            return Common::Result::fail("Cannot delete: dormitory has occupied rooms.");
        }
    }
    
    // Actually safe to delete, also cascade delete the empty rooms
    for (const auto& r : rooms) {
        roomRepository->remove(r.getId());
    }

    if (dormitoryRepository->remove(id)) {
        return Common::Result::success();
    }
    return Common::Result::fail("Failed to delete dormitory");
}

double DormitoryService::getOccupancyReport(int dormitoryId) {
    auto dorm = dormitoryRepository->findById(dormitoryId);
    if (!dorm) return 0.0;
    
    int totalCap = dorm->getTotalCapacity();
    if (totalCap == 0) return 0.0;
    
    int current = 0;
    auto rooms = roomRepository->findByDormitory(dormitoryId);
    for (const auto& r : rooms) {
        current += r.getCurrentOccupancy();
    }
    return static_cast<double>(current) / totalCap;
}

std::vector<Domain::Dormitory> DormitoryService::listAllDormitories() const {
    return dormitoryRepository->findAll();
}

std::optional<Domain::Dormitory> DormitoryService::findDormitoryById(int id) const {
    return dormitoryRepository->findById(id);
}

int DormitoryService::nextDormitoryId() const {
    return dormitoryRepository->nextId();
}

} // namespace Application
