#include "presentation/LoginWindow.h"
#include "domain/Administrator.h"
#include "domain/Student.h"
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QComboBox>
#include <QPushButton>
#include <QMessageBox>

namespace Presentation {

LoginWindow::LoginWindow(Application::StudentService* ss, QWidget* parent)
    : QWidget(parent), studentService(ss), isAdminSelected(true) {
    
    // Background and central container
    auto mainLayout = new QVBoxLayout(this);
    mainLayout->setAlignment(Qt::AlignCenter);
    
    auto card = new QWidget(this);
    card->setObjectName("LoginCard");
    card->setFixedSize(420, 460);
    card->setProperty("class", "card");
    
    auto cardLayout = new QVBoxLayout(card);
    cardLayout->setContentsMargins(30, 40, 30, 40);
    cardLayout->setSpacing(20);
    
    auto logo = new QLabel("ENSIA", card);
    logo->setProperty("class", "h1");
    logo->setAlignment(Qt::AlignCenter);
    cardLayout->addWidget(logo);

    auto subtitle = new QLabel("Dormitory & Restaurant Portal", card);
    subtitle->setProperty("class", "subtitle");
    subtitle->setAlignment(Qt::AlignCenter);
    cardLayout->addWidget(subtitle);
    
    // Role selection buttons
    auto roleLayout = new QHBoxLayout();
    auto adminBtn = new QPushButton("Admin", card);
    adminBtn->setCheckable(true);
    adminBtn->setChecked(true);
    adminBtn->setProperty("class", "nav-button");

    auto studentBtn = new QPushButton("Student", card);
    studentBtn->setCheckable(true);
    studentBtn->setProperty("class", "nav-button");
    
    roleLayout->addWidget(adminBtn);
    roleLayout->addWidget(studentBtn);
    cardLayout->addLayout(roleLayout);
    
    // Connect toggling
    connect(adminBtn, &QPushButton::clicked, this, [this, adminBtn, studentBtn]() {
        adminBtn->setChecked(true);
        studentBtn->setChecked(false);
        selectAdmin();
    });
    connect(studentBtn, &QPushButton::clicked, this, [this, adminBtn, studentBtn]() {
        adminBtn->setChecked(false);
        studentBtn->setChecked(true);
        selectStudentRole();
    });
    
    // Student dropdown container
    studentSelectionContainer = new QWidget(card);
    auto studentSelLayout = new QVBoxLayout(studentSelectionContainer);
    studentSelLayout->setContentsMargins(0, 0, 0, 0);
    studentSelLayout->setSpacing(8);
    
    auto selectLabel = new QLabel("Select Student Account:", studentSelectionContainer);
    selectLabel->setProperty("class", "subtitle");
    studentSelLayout->addWidget(selectLabel);

    studentSelector = new QComboBox(studentSelectionContainer);
    studentSelLayout->addWidget(studentSelector);
    cardLayout->addWidget(studentSelectionContainer);
    
    // Hide student selector by default (since Admin is selected)
    studentSelectionContainer->setVisible(false);
    
    // Login button
    loginBtn = new QPushButton("Login to Workspace", card);
    loginBtn->setProperty("class", "btn-primary");
    cardLayout->addWidget(loginBtn);
    connect(loginBtn, &QPushButton::clicked, this, &LoginWindow::onLoginClicked);
    
    cardLayout->addStretch();
    mainLayout->addWidget(card);
}

void LoginWindow::selectAdmin() {
    isAdminSelected = true;
    studentSelectionContainer->setVisible(false);
}

void LoginWindow::selectStudentRole() {
    isAdminSelected = false;
    
    // Load students dynamically
    studentSelector->clear();
    auto students = studentService->listAllStudents();
    for (const auto& s : students) {
        studentSelector->addItem(QString::fromStdString(s.getFullName()) + " (" + QString::fromStdString(s.getStudentNumber()) + ")", s.getId());
    }
    
    studentSelectionContainer->setVisible(true);
}

void LoginWindow::onLoginClicked() {
    if (isAdminSelected) {
        // Create dynamic admin instance
        auto* admin = new Domain::Administrator(999, "Admin User", "admin", "admin_hash", "admin@ensia.dz", "ADM-001", 5);
        emit loginSuccess(admin);
    } else {
        int studentId = studentSelector->currentData().toInt();
        if (studentId <= 0) {
            QMessageBox::warning(this, "Login Failed", "Please create a student account under Admin first.");
            return;
        }
        auto studentOpt = studentService->findStudentById(studentId);
        if (studentOpt) {
            auto* student = new Domain::Student(*studentOpt);
            emit loginSuccess(student);
        } else {
            QMessageBox::warning(this, "Login Failed", "Student account not found.");
        }
    }
}

} // namespace Presentation
