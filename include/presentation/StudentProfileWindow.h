#pragma once
#include <QWidget>
#include "domain/Student.h"
#include "application/StudentService.h"

class QLineEdit;
class QPushButton;

namespace Presentation {

class StudentProfileWindow : public QWidget {
    Q_OBJECT
private:
    Application::StudentService* studentService;
    Domain::Student* currentStudent;

    QLineEdit* nameEdit;
    QLineEdit* numEdit;
    QLineEdit* yearEdit;
    QLineEdit* emailEdit;
    QLineEdit* deptEdit;
    QPushButton* saveBtn;

public:
    explicit StudentProfileWindow(Application::StudentService* ss, QWidget* parent = nullptr);
    void setStudent(Domain::Student* student);

public slots:
    void onSaveProfile();
};

} // namespace Presentation
