#include "infrastructure/RestaurantRepository.h"
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>

namespace Infrastructure {

RestaurantRepository::RestaurantRepository(FileManager* fm, JsonSerializer* js)
    : fileManager(fm), serializer(js) {
    if (fileManager->fileExists("restaurants.json")) {
        std::string content = fileManager->readFile("restaurants.json");
        if (!content.empty()) {
            QJsonDocument doc = QJsonDocument::fromJson(QByteArray::fromStdString(content));
            if (!doc.isNull() && doc.isArray()) {
                for (const auto& val : doc.array()) {
                    Domain::Restaurant r = serializer->deserializeRestaurant(val.toObject());
                    data.insert({r.getId(), r});
                }
            } else {
                corruptionDetected = true;
            }
        }
    }
    if (data.empty()) {
        Domain::Restaurant r(1, "Nexus Dining Hall", "Central Campus", 500);
        data.insert({1, r});
        saveAll();
    }
}

void RestaurantRepository::saveAll() {
    if (corruptionDetected) return;

    QJsonArray arr;
    for (const auto& pair : data) {
        arr.append(serializer->serializeRestaurant(pair.second));
    }
    fileManager->writeFile("restaurants.json", QJsonDocument(arr).toJson(QJsonDocument::Indented).toStdString());
}

int RestaurantRepository::nextId() const {
    if (data.empty()) return 1;
    return data.rbegin()->first + 1;
}

int RestaurantRepository::save(Domain::Restaurant& r) {
    if (r.getId() <= 0) {
        int id = nextId();
        Domain::Restaurant assigned(id, r.getName(), r.getLocation(), r.getCapacity());
        for (const auto& m : r.getMenus()) assigned.addMenu(m);
        r = assigned;
    }
    data.insert_or_assign(r.getId(), r);
    saveAll();
    return r.getId();
}

std::optional<Domain::Restaurant> RestaurantRepository::findById(int id) {
    auto it = data.find(id);
    if (it != data.end()) return it->second;
    return std::nullopt;
}

std::vector<Domain::Restaurant> RestaurantRepository::findAll() {
    std::vector<Domain::Restaurant> result;
    result.reserve(data.size());
    for (const auto& pair : data) result.push_back(pair.second);
    return result;
}

bool RestaurantRepository::update(const Domain::Restaurant& r) {
    auto it = data.find(r.getId());
    if (it == data.end()) return false;
    it->second = r;
    saveAll();
    return true;
}

bool RestaurantRepository::remove(int id) {
    if (data.erase(id) == 0) return false;
    saveAll();
    return true;
}

} // namespace Infrastructure
