#pragma once
#include <QWidget>
#include "domain/Student.h"
#include "application/NotificationService.h"

class QLabel;

namespace Presentation {

class StudentDashboardWindow : public QWidget {
    Q_OBJECT
private:
    Domain::Student* currentStudent;
    
    QLabel* welcomeLabel;
    QLabel* nameVal;
    QLabel* numVal;
    QLabel* deptVal;
    QLabel* emailVal;
    QLabel* dormVal;
    QLabel* roomVal;
    QLabel* roommateVal;

public:
    explicit StudentDashboardWindow(QWidget* parent = nullptr);
    void setStudent(Domain::Student* student);

public slots:
    void onRequestRoomChange();
};

} // namespace Presentation
