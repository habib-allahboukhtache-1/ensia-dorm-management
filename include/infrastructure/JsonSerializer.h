#pragma once
#include <QJsonObject>
#include <QJsonArray>
#include "domain/Student.h"
#include "domain/Room.h"
#include "domain/Dormitory.h"
#include "domain/Restaurant.h"
#include "domain/Menu.h"
#include "domain/Meal.h"
#include "domain/RoomAssignment.h"

namespace Infrastructure {

class JsonSerializer {
public:
    // Student
    QJsonObject serializeStudent(const Domain::Student& s) const;
    Domain::Student deserializeStudent(const QJsonObject& obj) const;

    // Room
    QJsonObject serializeRoom(const Domain::Room& r, int dormitoryId = -1) const;
    Domain::Room deserializeRoom(const QJsonObject& obj) const;

    // RoomAssignment
    QJsonObject serializeRoomAssignment(const Domain::RoomAssignment& ra) const;
    Domain::RoomAssignment deserializeRoomAssignment(const QJsonObject& obj) const;

    // Dormitory
    QJsonObject serializeDormitory(const Domain::Dormitory& d) const;
    Domain::Dormitory deserializeDormitory(const QJsonObject& obj) const;

    // Restaurant
    QJsonObject serializeRestaurant(const Domain::Restaurant& r) const;
    Domain::Restaurant deserializeRestaurant(const QJsonObject& obj) const;

    // Menu
    QJsonObject serializeMenu(const Domain::Menu& m) const;
    Domain::Menu deserializeMenu(const QJsonObject& obj) const;

    // Meal
    QJsonObject serializeMeal(const Domain::Meal& m) const;
    Domain::Meal deserializeMeal(const QJsonObject& obj) const;
};

} // namespace Infrastructure
