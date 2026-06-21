#pragma once
#include <QMainWindow>
#include <QStackedWidget>
#include <QVBoxLayout>
#include <QPushButton>
#include <memory>
#include "domain/User.h"
#include "domain/Student.h"
#include "DashboardWindow.h"
#include "StudentManagementWindow.h"
#include "DormitoryManagementWindow.h"
#include "RestaurantManagementWindow.h"
#include "SettingsWindow.h"
#include "LoginWindow.h"
#include "StudentDashboardWindow.h"
#include "StudentMenuWindow.h"
#include "StudentProfileWindow.h"

namespace Application {
    class StudentService;
    class DormitoryService;
    class RoomService;
    class RestaurantService;
    class AllocationService;
    class StatisticsManager;
}

namespace Presentation {

class MainWindow : public QMainWindow {
    Q_OBJECT
private:
    std::unique_ptr<Domain::User> currentSessionUser;

    // Services
    Application::StudentService* studentService;
    Application::DormitoryService* dormitoryService;
    Application::RoomService* roomService;
    Application::RestaurantService* restaurantService;
    Application::AllocationService* allocationService;
    Application::StatisticsManager* statisticsManager;

    // Login
    LoginWindow* loginWindow;

    // Admin Views
    DashboardWindow* dashboard;
    StudentManagementWindow* studentWindow;
    DormitoryManagementWindow* dormWindow;
    RestaurantManagementWindow* restaurantWindow;
    SettingsWindow* settingsWindow;

    // Student Views
    StudentDashboardWindow* studentDashboard;
    StudentMenuWindow* studentMenuWindow;
    StudentProfileWindow* studentProfileWindow;

    QStackedWidget* stackedWidget;
    QWidget* sidebar;
    QVBoxLayout* sidebarLayout;

    // Main layout container (login vs main app)
    QStackedWidget* rootStack;

public:
    explicit MainWindow(Application::StudentService* studentService,
                        Application::DormitoryService* dormitoryService,
                        Application::RoomService* roomService,
                        Application::RestaurantService* restaurantService,
                        Application::AllocationService* allocationService,
                        Application::StatisticsManager* statisticsManager,
                        QWidget* parent = nullptr);
    void show();

public slots:
    void onLogin(Domain::User* user);
    void onLogout();
    void navigateTo(int index);

private:
    void setupAdminSidebar();
    void setupStudentSidebar();
    void clearSidebar();
};

} // namespace Presentation
