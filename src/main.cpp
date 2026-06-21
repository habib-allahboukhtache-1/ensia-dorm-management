#include <QApplication>
#include <QFile>
#include <QMessageBox>
#include "presentation/MainWindow.h"
#include "infrastructure/Logger.h"
#include "infrastructure/FileManager.h"
#include "infrastructure/JsonSerializer.h"
#include "infrastructure/Validator.h"
#include "infrastructure/StudentRepository.h"
#include "infrastructure/DormitoryRepository.h"
#include "infrastructure/RoomRepository.h"
#include "infrastructure/RestaurantRepository.h"
#include "application/StudentService.h"
#include "application/DormitoryService.h"
#include "application/RoomService.h"
#include "application/RestaurantService.h"
#include "application/AllocationService.h"
#include "application/NotificationService.h"
#include "application/StatisticsManager.h"
#include "application/ReportGenerator.h"

int main(int argc, char *argv[]) {
    QApplication a(argc, argv);
    
    QFile styleFile(":/styles.qss");
    if (styleFile.open(QFile::ReadOnly)) {
        a.setStyleSheet(QLatin1String(styleFile.readAll()));
    }
    
    auto* logger = new Infrastructure::Logger("app.log");
    auto* fileManager = new Infrastructure::FileManager("data");
    auto* serializer = new Infrastructure::JsonSerializer();
    auto* validator = new Infrastructure::Validator();
    
    auto* studentRepo = new Infrastructure::StudentRepository(fileManager, serializer);
    if (studentRepo->isCorrupted()) {
        logger->error("Failed to parse students.json. Corruption detected.");
        if (fileManager->backupExists("students.json")) {
            if (QMessageBox::warning(nullptr, "Data Corruption", "Could not load students.json — file may be corrupted. Restore from students.json.bak?", QMessageBox::Yes | QMessageBox::No) == QMessageBox::Yes) {
                fileManager->restoreFromBackup("students.json");
                delete studentRepo;
                studentRepo = new Infrastructure::StudentRepository(fileManager, serializer);
            }
        } else {
            QMessageBox::warning(nullptr, "Data Corruption", "Could not load students.json — file may be corrupted. Save operations are blocked.");
        }
    }

    auto* dormitoryRepo = new Infrastructure::DormitoryRepository(fileManager, serializer);
    if (dormitoryRepo->isCorrupted()) {
        logger->error("Failed to parse dormitories.json. Corruption detected.");
        if (fileManager->backupExists("dormitories.json")) {
            if (QMessageBox::warning(nullptr, "Data Corruption", "Could not load dormitories.json — file may be corrupted. Restore from dormitories.json.bak?", QMessageBox::Yes | QMessageBox::No) == QMessageBox::Yes) {
                fileManager->restoreFromBackup("dormitories.json");
                delete dormitoryRepo;
                dormitoryRepo = new Infrastructure::DormitoryRepository(fileManager, serializer);
            }
        } else {
            QMessageBox::warning(nullptr, "Data Corruption", "Could not load dormitories.json — file may be corrupted. Save operations are blocked.");
        }
    }

    auto* roomRepo = new Infrastructure::RoomRepository(fileManager, serializer);
    if (roomRepo->isCorrupted()) {
        logger->error("Failed to parse rooms.json. Corruption detected.");
        if (fileManager->backupExists("rooms.json")) {
            if (QMessageBox::warning(nullptr, "Data Corruption", "Could not load rooms.json — file may be corrupted. Restore from rooms.json.bak?", QMessageBox::Yes | QMessageBox::No) == QMessageBox::Yes) {
                fileManager->restoreFromBackup("rooms.json");
                delete roomRepo;
                roomRepo = new Infrastructure::RoomRepository(fileManager, serializer);
            }
        } else {
            QMessageBox::warning(nullptr, "Data Corruption", "Could not load rooms.json — file may be corrupted. Save operations are blocked.");
        }
    }

    auto* restaurantRepo = new Infrastructure::RestaurantRepository(fileManager, serializer);
    if (restaurantRepo->isCorrupted()) {
        logger->error("Failed to parse restaurants.json. Corruption detected.");
        if (fileManager->backupExists("restaurants.json")) {
            if (QMessageBox::warning(nullptr, "Data Corruption", "Could not load restaurants.json — file may be corrupted. Restore from restaurants.json.bak?", QMessageBox::Yes | QMessageBox::No) == QMessageBox::Yes) {
                fileManager->restoreFromBackup("restaurants.json");
                delete restaurantRepo;
                restaurantRepo = new Infrastructure::RestaurantRepository(fileManager, serializer);
            }
        } else {
            QMessageBox::warning(nullptr, "Data Corruption", "Could not load restaurants.json — file may be corrupted. Save operations are blocked.");
        }
    }
    
    auto* studentService = new Application::StudentService(studentRepo, validator);
    auto* dormitoryService = new Application::DormitoryService(dormitoryRepo, roomRepo, validator);
    auto* roomService = new Application::RoomService(roomRepo, validator);
    auto* restaurantService = new Application::RestaurantService(restaurantRepo, validator);
    auto* notificationService = new Application::NotificationService(logger);
    auto* allocationService = new Application::AllocationService(roomRepo, studentRepo, notificationService);
    auto* statisticsManager = new Application::StatisticsManager(dormitoryRepo, restaurantRepo, studentRepo);
    auto* reportGenerator = new Application::ReportGenerator(statisticsManager);

    // Data hydration is no longer needed since we use ID lookups instead of raw pointers.


    Presentation::MainWindow w(studentService, dormitoryService, roomService, restaurantService, allocationService, statisticsManager);
    w.resize(1280, 800);
    w.show();

    int result = a.exec();

    delete reportGenerator; delete statisticsManager; delete allocationService;
    delete notificationService; delete restaurantService; delete roomService;
    delete dormitoryService; delete studentService; delete restaurantRepo;
    delete roomRepo; delete dormitoryRepo; delete studentRepo; delete validator;
    delete serializer; delete fileManager; delete logger;

    return result;
}
