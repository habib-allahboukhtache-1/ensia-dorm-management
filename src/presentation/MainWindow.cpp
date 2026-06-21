#include "presentation/MainWindow.h"
#include <QHBoxLayout>
#include <QLabel>
#include <QPropertyAnimation>
#include <QGraphicsOpacityEffect>
#include <QButtonGroup>
#include <QPushButton>
#include "domain/Administrator.h"
#include "application/StudentService.h"
#include "application/DormitoryService.h"
#include "application/RoomService.h"
#include "application/RestaurantService.h"
#include "application/AllocationService.h"
#include "application/StatisticsManager.h"

namespace Presentation {

MainWindow::MainWindow(Application::StudentService* ss,
                       Application::DormitoryService* ds,
                       Application::RoomService* rs,
                       Application::RestaurantService* res,
                       Application::AllocationService* as,
                       Application::StatisticsManager* sm,
                       QWidget* parent)
    : QMainWindow(parent),
      studentService(ss), dormitoryService(ds), roomService(rs),
      restaurantService(res), allocationService(as), statisticsManager(sm)
{
    // Root stack: index 0 = login, index 1 = main app
    rootStack = new QStackedWidget(this);
    setCentralWidget(rootStack);

    // === LOGIN SCREEN ===
    loginWindow = new LoginWindow(studentService, this);
    connect(loginWindow, &LoginWindow::loginSuccess, this, &MainWindow::onLogin);
    rootStack->addWidget(loginWindow);

    // === MAIN APP SHELL ===
    auto appShell = new QWidget(this);
    auto appLayout = new QHBoxLayout(appShell);
    appLayout->setContentsMargins(0, 0, 0, 0);
    appLayout->setSpacing(0);
    rootStack->addWidget(appShell);

    // Sidebar
    sidebar = new QWidget(appShell);
    sidebar->setObjectName("Sidebar");
    sidebar->setFixedWidth(250);
    sidebarLayout = new QVBoxLayout(sidebar);
    sidebarLayout->setContentsMargins(0, 20, 0, 20);
    sidebarLayout->setSpacing(5);
    appLayout->addWidget(sidebar);

    QLabel* logo = new QLabel("ENSIA", sidebar);
    logo->setObjectName("Logo");
    logo->setProperty("class", "h2");
    sidebarLayout->addWidget(logo);

    // Content area
    stackedWidget = new QStackedWidget(appShell);
    appLayout->addWidget(stackedWidget);

    // === ADMIN PAGES ===
    dashboard = new DashboardWindow(statisticsManager, this);
    studentWindow = new StudentManagementWindow(studentService, this);
    dormWindow = new DormitoryManagementWindow(studentService, dormitoryService, roomService, allocationService, this);
    restaurantWindow = new RestaurantManagementWindow(restaurantService, this);
    settingsWindow = new SettingsWindow(nullptr, this);

    stackedWidget->addWidget(dashboard);         // 0
    stackedWidget->addWidget(studentWindow);     // 1
    stackedWidget->addWidget(dormWindow);        // 2
    stackedWidget->addWidget(restaurantWindow);  // 3
    stackedWidget->addWidget(settingsWindow);    // 4

    // === STUDENT PAGES ===
    studentDashboard = new StudentDashboardWindow(this);
    studentMenuWindow = new StudentMenuWindow(restaurantService, this);
    studentProfileWindow = new StudentProfileWindow(studentService, this);

    stackedWidget->addWidget(studentDashboard);      // 5
    stackedWidget->addWidget(studentMenuWindow);     // 6
    stackedWidget->addWidget(studentProfileWindow);  // 7

    // Show login first
    rootStack->setCurrentIndex(0);
}

void MainWindow::clearSidebar() {
    // Remove all widgets except the logo (index 0)
    while (sidebarLayout->count() > 1) {
        QLayoutItem* item = sidebarLayout->takeAt(1);
        if (item->widget()) {
            item->widget()->deleteLater();
        }
        delete item;
    }
}

void MainWindow::setupAdminSidebar() {
    clearSidebar();

    QStringList navItems = {"Dashboard", "Students", "Dormitories", "Restaurant", "Settings"};
    QButtonGroup* btnGroup = new QButtonGroup(this);
    btnGroup->setExclusive(true);

    for (int i = 0; i < navItems.size(); ++i) {
        QPushButton* btn = new QPushButton(navItems[i], sidebar);
        btn->setCheckable(true);
        btn->setProperty("class", "nav-button");
        if (i == 0) btn->setChecked(true);
        sidebarLayout->addWidget(btn);
        btnGroup->addButton(btn, i);
        connect(btn, &QPushButton::clicked, this, [this, i]() { navigateTo(i); });
    }

    sidebarLayout->addStretch();

    // Logout button
    QPushButton* logoutBtn = new QPushButton("Logout", sidebar);
    logoutBtn->setProperty("class", "btn-danger");
    connect(logoutBtn, &QPushButton::clicked, this, &MainWindow::onLogout);
    sidebarLayout->addWidget(logoutBtn);

    QLabel* userLabel = new QLabel("Admin User\nAdministrator", sidebar);
    userLabel->setProperty("class", "subtitle");
    sidebarLayout->addWidget(userLabel);
}

void MainWindow::setupStudentSidebar() {
    clearSidebar();

    // Student nav maps to stacked widget indices 5, 6, 7
    QStringList navItems = {"My Dashboard", "Weekly Menu", "My Profile"};
    QList<int> indices = {5, 6, 7};
    QButtonGroup* btnGroup = new QButtonGroup(this);
    btnGroup->setExclusive(true);

    for (int i = 0; i < navItems.size(); ++i) {
        QPushButton* btn = new QPushButton(navItems[i], sidebar);
        btn->setCheckable(true);
        btn->setProperty("class", "nav-button");
        if (i == 0) btn->setChecked(true);
        sidebarLayout->addWidget(btn);
        btnGroup->addButton(btn, i);
        int idx = indices[i];
        connect(btn, &QPushButton::clicked, this, [this, idx]() { navigateTo(idx); });
    }

    sidebarLayout->addStretch();

    // Logout button
    QPushButton* logoutBtn = new QPushButton("Logout", sidebar);
    logoutBtn->setProperty("class", "btn-danger");
    connect(logoutBtn, &QPushButton::clicked, this, &MainWindow::onLogout);
    sidebarLayout->addWidget(logoutBtn);

    QString userName = currentSessionUser ? QString::fromStdString(currentSessionUser->getFullName()) : "Student";
    QLabel* userLabel = new QLabel(userName + "\nStudent Portal", sidebar);
    userLabel->setProperty("class", "subtitle");
    sidebarLayout->addWidget(userLabel);
}

void MainWindow::show() {
    QMainWindow::show();
}

void MainWindow::onLogin(Domain::User* user) {
    currentSessionUser.reset(user);

    if (currentSessionUser->getRole() == Common::UserRole::ADMINISTRATOR) {
        setupAdminSidebar();
        stackedWidget->setCurrentIndex(0);
    } else {
        // Student login
        auto* student = dynamic_cast<Domain::Student*>(currentSessionUser.get());
        if (student) {
            // Re-fetch from repo so we get the live data with room links
            auto liveStudentOpt = studentService->findStudentById(student->getId());
            if (liveStudentOpt) {
                // To keep the pointer valid for the views during this session, we allocate
                // and take ownership of it in currentSessionUser.
                currentSessionUser.reset(new Domain::Student(*liveStudentOpt));
                studentDashboard->setStudent(dynamic_cast<Domain::Student*>(currentSessionUser.get()));
                studentProfileWindow->setStudent(dynamic_cast<Domain::Student*>(currentSessionUser.get()));
            } else {
                studentDashboard->setStudent(student);
                studentProfileWindow->setStudent(student);
            }
        }
        setupStudentSidebar();
        stackedWidget->setCurrentIndex(5);
    }

    rootStack->setCurrentIndex(1);
}

void MainWindow::onLogout() {
    currentSessionUser.reset();
    // Return to login screen and refresh student list
    loginWindow->deleteLater();
    loginWindow = new LoginWindow(studentService, this);
    connect(loginWindow, &LoginWindow::loginSuccess, this, &MainWindow::onLogin);
    rootStack->insertWidget(0, loginWindow);
    rootStack->setCurrentIndex(0);
}

void MainWindow::navigateTo(int index) {
    if (stackedWidget->currentIndex() == index) return;

    // Refresh dashboard stats whenever the user returns to it
    if (index == 0) {
        dashboard->refreshStatistics();
    }

    QWidget* newWidget = stackedWidget->widget(index);
    QGraphicsOpacityEffect* eff = new QGraphicsOpacityEffect(this);
    newWidget->setGraphicsEffect(eff);
    QPropertyAnimation* a = new QPropertyAnimation(eff, "opacity");
    a->setDuration(200);
    a->setStartValue(0);
    a->setEndValue(1);
    a->setEasingCurve(QEasingCurve::InOutQuad);

    stackedWidget->setCurrentIndex(index);
    a->start(QPropertyAnimation::DeleteWhenStopped);
}

} // namespace Presentation