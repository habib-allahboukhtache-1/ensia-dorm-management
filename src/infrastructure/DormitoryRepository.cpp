#include "infrastructure/DormitoryRepository.h"
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>

namespace Infrastructure {

DormitoryRepository::DormitoryRepository(FileManager* fm, JsonSerializer* js)
    : fileManager(fm), serializer(js) {
    if (fileManager->fileExists("dormitories.json")) {
        std::string content = fileManager->readFile("dormitories.json");
        if (!content.empty()) {
            QJsonDocument doc = QJsonDocument::fromJson(QByteArray::fromStdString(content));
            if (!doc.isNull() && doc.isArray()) {
                for (const auto& val : doc.array()) {
                    Domain::Dormitory d = serializer->deserializeDormitory(val.toObject());
                    data.insert({d.getId(), d});
                }
            } else {
                corruptionDetected = true;
            }
        }
    }
    if (data.empty()) {
        Domain::Dormitory d1(1, "Maalma 3", "Sidi Abdellah", 100);
        Domain::Dormitory d2(2, "Maalma 3", "Sidi Abdellah", 100);
        data.insert({1, d1});
        data.insert({2, d2});
        saveAll();
    }
}

void DormitoryRepository::saveAll() {
    if (corruptionDetected) return;

    QJsonArray arr;
    for (const auto& pair : data) {
        arr.append(serializer->serializeDormitory(pair.second));
    }
    fileManager->writeFile("dormitories.json", QJsonDocument(arr).toJson(QJsonDocument::Indented).toStdString());
}

int DormitoryRepository::nextId() const {
    if (data.empty()) return 1;
    return data.rbegin()->first + 1;
}

int DormitoryRepository::save(Domain::Dormitory& d) {
    if (d.getId() <= 0) {
        int id = nextId();
        Domain::Dormitory assigned(id, d.getName(), d.getAddress(), d.getTotalCapacity());
        d = assigned;
    }
    data.insert_or_assign(d.getId(), d);
    saveAll();
    return d.getId();
}

std::optional<Domain::Dormitory> DormitoryRepository::findById(int id) {
    auto it = data.find(id);
    if (it != data.end()) return it->second;
    return std::nullopt;
}

std::vector<Domain::Dormitory> DormitoryRepository::findAll() {
    std::vector<Domain::Dormitory> result;
    result.reserve(data.size());
    for (const auto& pair : data) result.push_back(pair.second);
    return result;
}

bool DormitoryRepository::update(const Domain::Dormitory& d) {
    auto it = data.find(d.getId());
    if (it == data.end()) return false;
    it->second = d;
    saveAll();
    return true;
}

bool DormitoryRepository::remove(int id) {
    if (data.erase(id) == 0) return false;
    saveAll();
    return true;
}

} // namespace Infrastructure
