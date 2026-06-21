#include "infrastructure/RoomRepository.h"
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>

namespace Infrastructure {

RoomRepository::RoomRepository(FileManager* fm, JsonSerializer* js)
    : fileManager(fm), serializer(js) {
    if (fileManager->fileExists("rooms.json")) {
        std::string content = fileManager->readFile("rooms.json");
        if (!content.empty()) {
            QJsonDocument doc = QJsonDocument::fromJson(QByteArray::fromStdString(content));
            if (!doc.isNull() && doc.isArray()) {
                for (const auto& val : doc.array()) {
                    QJsonObject obj = val.toObject();
                    Domain::Room r = serializer->deserializeRoom(obj);
                    int id = r.getId();

                    data.insert({id, r});

                    if (obj.contains("dormitoryId")) {
                        roomDormitories[id] = obj["dormitoryId"].toInt();
                    }
                }
            } else {
                corruptionDetected = true;
            }
        }
    }
}

void RoomRepository::saveAll() {
    if (corruptionDetected) return;

    QJsonArray arr;
    for (const auto& pair : data) {
        const auto& r = pair.second;
        arr.append(serializer->serializeRoom(r, getRoomDormitory(r.getId())));
    }
    fileManager->writeFile("rooms.json", QJsonDocument(arr).toJson(QJsonDocument::Indented).toStdString());
}

int RoomRepository::nextId() const {
    if (data.empty()) return 1;
    return data.rbegin()->first + 1;
}

int RoomRepository::save(Domain::Room& r) {
    if (r.getId() <= 0) {
        int id = nextId();
        Domain::Room assigned(id, r.getRoomNumber(), r.getCapacity(), 0, r.getStatus());
        for (const auto& ra : r.getAssignments()) assigned.addAssignment(ra);
        for (int sid : r.getOccupantIds()) assigned.assignStudentById(sid);
        r = assigned;
    }
    data.insert_or_assign(r.getId(), r);
    saveAll();
    return r.getId();
}

std::optional<Domain::Room> RoomRepository::findById(int id) {
    auto it = data.find(id);
    if (it != data.end()) return it->second;
    return std::nullopt;
}

std::vector<Domain::Room> RoomRepository::findByDormitory(int dormitoryId) {
    std::vector<Domain::Room> result;
    for (const auto& pair : data) {
        if (getRoomDormitory(pair.first) == dormitoryId) {
            result.push_back(pair.second);
        }
    }
    return result;
}

bool RoomRepository::update(const Domain::Room& r) {
    auto it = data.find(r.getId());
    if (it == data.end()) return false;
    it->second = r;
    saveAll();
    return true;
}

bool RoomRepository::remove(int id) {
    if (data.erase(id) == 0) return false;
    roomDormitories.erase(id);
    saveAll();
    return true;
}

int RoomRepository::getRoomDormitory(int roomId) const {
    auto it = roomDormitories.find(roomId);
    return (it != roomDormitories.end()) ? it->second : -1;
}

void RoomRepository::setRoomDormitory(int roomId, int dormitoryId) {
    roomDormitories[roomId] = dormitoryId;
    saveAll();
}

} // namespace Infrastructure
