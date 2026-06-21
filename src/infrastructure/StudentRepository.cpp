#include "infrastructure/StudentRepository.h"
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>

namespace Infrastructure {

StudentRepository::StudentRepository(FileManager* fm, JsonSerializer* js)
    : fileManager(fm), serializer(js) {
    if (fileManager->fileExists("students.json")) {
        std::string content = fileManager->readFile("students.json");
        if (!content.empty()) {
            QJsonDocument doc = QJsonDocument::fromJson(QByteArray::fromStdString(content));
            if (!doc.isNull() && doc.isArray()) {
                for (const auto& val : doc.array()) {
                    Domain::Student s = serializer->deserializeStudent(val.toObject());
                    data.insert({s.getId(), s});
                    studentRooms[s.getId()] = s.getCurrentRoomId();
                    studentDormitories[s.getId()] = s.getDormitoryId();
                }
            } else {
                corruptionDetected = true;
            }
        }
    }
}

void StudentRepository::saveAll() {
    if (corruptionDetected) return;
    
    QJsonArray arr;
    for (const auto& pair : data) {
        arr.append(serializer->serializeStudent(pair.second));
    }
    QJsonDocument doc(arr);
    fileManager->writeFile("students.json", doc.toJson(QJsonDocument::Indented).toStdString());
}

int StudentRepository::nextId() const {
    if (data.empty()) return 1;
    return data.rbegin()->first + 1; // std::map is sorted → rbegin = max key
}

int StudentRepository::save(Domain::Student& s) {
    // Assign ID if not already set (0 or negative = unset)
    if (s.getId() <= 0) {
        // Use const_cast trick: User::id is set via constructor.
        // Instead, reconstruct with correct ID.
        int id = nextId();
        Domain::Student assigned(id, s.getFullName(), s.getUsername(), s.getPasswordHash(),
                                 s.getEmail(), s.getStudentNumber(), s.getDepartment(),
                                 s.getEnrollmentYear());
        assigned.setCurrentRoomId(s.getCurrentRoomId());
        assigned.setDormitoryId(s.getDormitoryId());
        s = assigned;
    }
    data.insert_or_assign(s.getId(), s);
    studentRooms[s.getId()] = s.getCurrentRoomId();
    studentDormitories[s.getId()] = s.getDormitoryId();
    saveAll();
    return s.getId();
}

std::optional<Domain::Student> StudentRepository::findById(int id) {
    auto it = data.find(id);
    if (it != data.end()) return it->second; // return by value (copy)
    return std::nullopt;
}

std::vector<Domain::Student> StudentRepository::findAll() {
    std::vector<Domain::Student> result;
    result.reserve(data.size());
    for (const auto& pair : data) result.push_back(pair.second);
    return result;
}

bool StudentRepository::update(const Domain::Student& s) {
    auto it = data.find(s.getId());
    if (it == data.end()) return false;
    it->second = s;
    studentRooms[s.getId()] = s.getCurrentRoomId();
    studentDormitories[s.getId()] = s.getDormitoryId();
    saveAll();
    return true;
}

bool StudentRepository::remove(int id) {
    if (data.erase(id) == 0) return false;
    studentRooms.erase(id);
    studentDormitories.erase(id);
    saveAll();
    return true;
}

} // namespace Infrastructure
