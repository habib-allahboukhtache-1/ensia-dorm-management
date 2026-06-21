#pragma once
#include <QWidget>
#include "domain/User.h"
#include "application/StudentService.h"

class QComboBox;
class QPushButton;

namespace Presentation {

class LoginWindow : public QWidget {
    Q_OBJECT
private:
    Application::StudentService* studentService;
    QComboBox* studentSelector;
    QWidget* studentSelectionContainer;
    QPushButton* loginBtn;
    bool isAdminSelected;

public:
    explicit LoginWindow(Application::StudentService* ss, QWidget* parent = nullptr);

signals:
    void loginSuccess(Domain::User* user);

private slots:
    void selectAdmin();
    void selectStudentRole();
    void onLoginClicked();
};

} // namespace Presentation
