#pragma once

namespace Common {

enum class UserRole {
    STUDENT,
    ADMINISTRATOR
};

enum class RoomStatus {
    AVAILABLE,
    OCCUPIED,
    MAINTENANCE,
    FULL
};

enum class MealCategory {
    BREAKFAST,
    LUNCH,
    DINNER,
    SNACK
};

} // namespace Common
