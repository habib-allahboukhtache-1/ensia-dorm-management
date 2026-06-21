#include "infrastructure/JsonSerializer.h"

namespace Infrastructure {

QJsonObject JsonSerializer::serializeStudent(const Domain::Student& s) const {
    QJsonObject obj;
    obj["id"]             = s.getId();
    obj["fullName"]       = QString::fromStdString(s.getFullName());
    obj["username"]       = QString::fromStdString(s.getUsername());
    obj["passwordHash"]   = QString::fromStdString(s.getPasswordHash());
    obj["email"]          = QString::fromStdString(s.getEmail());
    obj["studentNumber"]  = QString::fromStdString(s.getStudentNumber());
    obj["department"]     = QString::fromStdString(s.getDepartment());
    obj["enrollmentYear"] = s.getEnrollmentYear();
    obj["roomId"]         = s.getCurrentRoomId();
    obj["dormitoryId"]    = s.getDormitoryId();
    return obj;
}

Domain::Student JsonSerializer::deserializeStudent(const QJsonObject& obj) const {
    int id               = obj["id"].toInt();
    std::string fullName = obj["fullName"].toString().toStdString();
    std::string username = obj["username"].toString().toStdString();
    std::string passHash = obj["passwordHash"].toString().toStdString();
    std::string email    = obj["email"].toString().toStdString();
    std::string stuNum   = obj["studentNumber"].toString().toStdString();
    std::string dept     = obj["department"].toString().toStdString();
    int year             = obj["enrollmentYear"].toInt();

    Domain::Student s(id, fullName, username, passHash, email, stuNum, dept, year);
    
    s.setCurrentRoomId(obj.contains("roomId") ? obj["roomId"].toInt(-1) : -1);
    s.setDormitoryId(obj.contains("dormitoryId") ? obj["dormitoryId"].toInt(-1) : -1);
    
    return s;
}

QJsonObject JsonSerializer::serializeRoom(const Domain::Room& r, int dormitoryId) const {
    QJsonObject obj;
    obj["id"] = r.getId();
    obj["roomNumber"] = QString::fromStdString(r.getRoomNumber());
    obj["capacity"] = r.getCapacity();
    obj["currentOccupancy"] = r.getCurrentOccupancy();
    obj["status"] = static_cast<int>(r.getStatus());
    
    if (dormitoryId != -1) {
        obj["dormitoryId"] = dormitoryId;
    }
    
    QJsonArray occArr;
    for (int oid : r.getOccupantIds()) {
        occArr.append(oid);
    }
    obj["occupantIds"] = occArr;
    
    QJsonArray assignArr;
    for (const auto& ra : r.getAssignments()) {
        assignArr.append(serializeRoomAssignment(ra));
    }
    obj["assignments"] = assignArr;
    
    return obj;
}

Domain::Room JsonSerializer::deserializeRoom(const QJsonObject& obj) const {
    int id = obj["id"].toInt();
    std::string roomNumber = obj["roomNumber"].toString().toStdString();
    int capacity = obj["capacity"].toInt();
    int occupancy = obj["currentOccupancy"].toInt();
    Common::RoomStatus status = static_cast<Common::RoomStatus>(obj["status"].toInt());
    
    Domain::Room r(id, roomNumber, capacity, occupancy, status);
    
    if (obj.contains("occupantIds") && obj["occupantIds"].isArray()) {
        for (const auto& v : obj["occupantIds"].toArray()) {
            r.assignStudentById(v.toInt());
        }
    }
    
    if (obj.contains("assignments") && obj["assignments"].isArray()) {
        for (const auto& v : obj["assignments"].toArray()) {
            r.addAssignment(deserializeRoomAssignment(v.toObject()));
        }
    }
    
    return r;
}

QJsonObject JsonSerializer::serializeRoomAssignment(const Domain::RoomAssignment& ra) const {
    QJsonObject obj;
    obj["id"]           = ra.getId();
    obj["assignedDate"] = QString::fromStdString(ra.getAssignedDate());
    obj["releaseDate"]  = QString::fromStdString(ra.getReleaseDate());
    obj["active"]       = ra.isActive();
    return obj;
}

Domain::RoomAssignment JsonSerializer::deserializeRoomAssignment(const QJsonObject& obj) const {
    return Domain::RoomAssignment(
        obj["id"].toInt(),
        obj["assignedDate"].toString().toStdString(),
        obj["releaseDate"].toString().toStdString(),
        obj["active"].toBool()
    );
}

QJsonObject JsonSerializer::serializeDormitory(const Domain::Dormitory& d) const {
    QJsonObject obj;
    obj["id"] = d.getId();
    obj["name"] = QString::fromStdString(d.getName());
    obj["address"] = QString::fromStdString(d.getAddress());
    obj["totalCapacity"] = d.getTotalCapacity();
    return obj;
}

Domain::Dormitory JsonSerializer::deserializeDormitory(const QJsonObject& obj) const {
    int id = obj["id"].toInt();
    std::string name = obj["name"].toString().toStdString();
    std::string address = obj["address"].toString().toStdString();
    int capacity = obj["totalCapacity"].toInt();
    return Domain::Dormitory(id, name, address, capacity);
}

QJsonObject JsonSerializer::serializeRestaurant(const Domain::Restaurant& r) const {
    QJsonObject obj;
    obj["id"] = r.getId();
    obj["name"] = QString::fromStdString(r.getName());
    obj["location"] = QString::fromStdString(r.getLocation());
    obj["capacity"] = r.getCapacity();
    
    QJsonArray menusArr;
    for (const auto& m : r.getMenus()) {
        menusArr.append(serializeMenu(m));
    }
    obj["menus"] = menusArr;
    return obj;
}

Domain::Restaurant JsonSerializer::deserializeRestaurant(const QJsonObject& obj) const {
    int id = obj["id"].toInt();
    std::string name = obj["name"].toString().toStdString();
    std::string loc = obj["location"].toString().toStdString();
    int capacity = obj["capacity"].toInt();
    
    Domain::Restaurant r(id, name, loc, capacity);
    
    if (obj.contains("menus") && obj["menus"].isArray()) {
        for (const auto& v : obj["menus"].toArray()) {
            r.addMenu(deserializeMenu(v.toObject()));
        }
    }
    return r;
}

QJsonObject JsonSerializer::serializeMenu(const Domain::Menu& m) const {
    QJsonObject obj;
    obj["id"] = m.getId();
    obj["date"] = QString::fromStdString(m.getDate());
    obj["mealType"] = static_cast<int>(m.getMealType());
    
    QJsonArray mealsArr;
    for (const auto& meal : m.getMeals()) {
        mealsArr.append(serializeMeal(meal));
    }
    obj["meals"] = mealsArr;
    return obj;
}

Domain::Menu JsonSerializer::deserializeMenu(const QJsonObject& obj) const {
    int id = obj["id"].toInt();
    std::string date = obj["date"].toString().toStdString();
    Common::MealCategory type = static_cast<Common::MealCategory>(obj["mealType"].toInt());
    
    Domain::Menu m(id, date, type);
    
    if (obj.contains("meals") && obj["meals"].isArray()) {
        for (const auto& v : obj["meals"].toArray()) {
            m.addMeal(deserializeMeal(v.toObject()));
        }
    }
    return m;
}

QJsonObject JsonSerializer::serializeMeal(const Domain::Meal& m) const {
    QJsonObject obj;
    obj["id"] = m.getId();
    obj["name"] = QString::fromStdString(m.getName());
    obj["description"] = QString::fromStdString(m.getDescription());
    obj["price"] = m.getPrice();
    obj["calories"] = m.getCalories();
    obj["category"] = static_cast<int>(m.getCategory());
    return obj;
}

Domain::Meal JsonSerializer::deserializeMeal(const QJsonObject& obj) const {
    int id = obj["id"].toInt();
    std::string name = obj["name"].toString().toStdString();
    std::string desc = obj["description"].toString().toStdString();
    double price = obj["price"].toDouble();
    int cal = obj["calories"].toInt();
    Common::MealCategory cat = static_cast<Common::MealCategory>(obj["category"].toInt());
    
    return Domain::Meal(id, name, desc, price, cal, cat);
}

} // namespace Infrastructure
