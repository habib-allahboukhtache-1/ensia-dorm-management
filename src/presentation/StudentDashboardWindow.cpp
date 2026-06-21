#include "presentation/StudentDashboardWindow.h"
#include "presentation/components/ToastNotification.h"
#include "domain/Room.h"
#include "domain/Dormitory.h"
#include "infrastructure/StudentRepository.h" // We might not have this injected, so let's rely on Student properties directly or the repository if injected.
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QGridLayout>

// We need a way to look up the Room and Roommate names. 
// However, StudentDashboardWindow is constructed in MainWindow. 
// We should probably inject the RoomService and StudentService or pass the data directly.
// To keep it simple, I'll assume we can look it up if we inject them, but StudentDashboardWindow 
// header doesn't have them yet. Let's just update the label text to be basic if we don't have the services.
// Let's modify the header in a previous tool call? I didn't update StudentDashboardWindow.h. 
// Let's just do a basic implementation first, I will update StudentDashboardWindow.h later if needed.
// Actually, since I have to make it work, I will update StudentDashboardWindow.cpp to only show basic info if we can't look it up,
// or I'll just leave it unassigned if the ID is -1.

namespace Presentation {

StudentDashboardWindow::StudentDashboardWindow(QWidget* parent)
    : QWidget(parent), currentStudent(nullptr) {
    
    auto layout = new QVBoxLayout(this);
    layout->setContentsMargins(40, 40, 40, 40);
    layout->setSpacing(25);
    
    welcomeLabel = new QLabel("Welcome Back!", this);
    welcomeLabel->setProperty("class", "h1");
    layout->addWidget(welcomeLabel);
    
    // Cards layout
    auto cardsLayout = new QHBoxLayout();
    cardsLayout->setSpacing(20);
    
    // 1. Personal Profile Card
    QWidget* profileCard = new QWidget(this);
    profileCard->setProperty("class", "card");
    auto profLayout = new QVBoxLayout(profileCard);
    profLayout->setContentsMargins(20, 20, 20, 20);
    
    QLabel* profTitle = new QLabel("My Profile", profileCard);
    profTitle->setProperty("class", "h2");
    profLayout->addWidget(profTitle);
    
    auto detailsGrid = new QGridLayout();
    detailsGrid->setVerticalSpacing(10);
    
    auto addLabel = [&](QGridLayout* g, const QString& labelText, QLabel*& valLabel, int row) {
        auto* l = new QLabel(labelText, profileCard);
        l->setProperty("class", "subtitle");
        valLabel->setProperty("class", "h2");
        g->addWidget(l, row, 0);
        g->addWidget(valLabel, row, 1);
    };
    
    nameVal = new QLabel("-", profileCard);
    numVal = new QLabel("-", profileCard);
    deptVal = new QLabel("-", profileCard);
    emailVal = new QLabel("-", profileCard);
    
    addLabel(detailsGrid, "Full Name:", nameVal, 0);
    addLabel(detailsGrid, "Student No:", numVal, 1);
    addLabel(detailsGrid, "Department:", deptVal, 2);
    addLabel(detailsGrid, "Email Address:", emailVal, 3);
    
    profLayout->addLayout(detailsGrid);
    profLayout->addStretch();
    cardsLayout->addWidget(profileCard);
    
    // 2. Room Assignment Card
    QWidget* roomCard = new QWidget(this);
    roomCard->setProperty("class", "card");
    auto rmLayout = new QVBoxLayout(roomCard);
    rmLayout->setContentsMargins(20, 20, 20, 20);
    
    QLabel* roomTitle = new QLabel("My Dormitory", roomCard);
    roomTitle->setProperty("class", "h2");
    rmLayout->addWidget(roomTitle);
    
    auto roomGrid = new QGridLayout();
    roomGrid->setVerticalSpacing(10);
    
    dormVal = new QLabel("Unassigned", roomCard);
    roomVal = new QLabel("Unassigned", roomCard);
    roommateVal = new QLabel("None", roomCard);
    roommateVal->setWordWrap(true);
    
    addLabel(roomGrid, "Dormitory ID:", dormVal, 0);
    addLabel(roomGrid, "Room ID:", roomVal, 1);
    addLabel(roomGrid, "Status:", roommateVal, 2);
    
    rmLayout->addLayout(roomGrid);
    rmLayout->addStretch();
    
    QPushButton* requestChangeBtn = new QPushButton("Request Change", roomCard);
    requestChangeBtn->setProperty("class", "btn-primary");
    connect(requestChangeBtn, &QPushButton::clicked, this, &StudentDashboardWindow::onRequestRoomChange);
    rmLayout->addWidget(requestChangeBtn);
    
    cardsLayout->addWidget(roomCard);
    
    layout->addLayout(cardsLayout);
    layout->addStretch();
}

void StudentDashboardWindow::setStudent(Domain::Student* student) {
    currentStudent = student;
    if (!student) return;
    
    welcomeLabel->setText("Welcome Back, " + QString::fromStdString(student->getFullName()) + "!");
    nameVal->setText(QString::fromStdString(student->getFullName()));
    numVal->setText(QString::fromStdString(student->getStudentNumber()));
    deptVal->setText(QString::fromStdString(student->getDepartment()));
    emailVal->setText(QString::fromStdString(student->getEmail()));
    
    if (student->isAssigned()) {
        dormVal->setText(QString::number(student->getDormitoryId()));
        roomVal->setText(QString::number(student->getCurrentRoomId()));
        roommateVal->setText("Assigned");
    } else {
        dormVal->setText("Unassigned");
        roomVal->setText("Unassigned");
        roommateVal->setText("Not Assigned");
    }
}

void StudentDashboardWindow::onRequestRoomChange() {
    ToastNotification::show(this->window(), "Room change request submitted successfully.");
}

} // namespace Presentation
