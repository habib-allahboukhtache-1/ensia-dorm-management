#include "presentation/StudentProfileWindow.h"
#include "presentation/components/ToastNotification.h"
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QPushButton>
#include <QFormLayout>
#include <QStyle>
#include <QMessageBox>

namespace Presentation {

StudentProfileWindow::StudentProfileWindow(Application::StudentService* ss, QWidget* parent)
    : QWidget(parent), studentService(ss), currentStudent(nullptr) {
    
    auto layout = new QVBoxLayout(this);
    layout->setContentsMargins(40, 40, 40, 40);
    layout->setSpacing(25);

    QLabel* header = new QLabel("My Profile Settings", this);
    header->setProperty("class", "h1");
    layout->addWidget(header);

    QWidget* card = new QWidget(this);
    card->setProperty("class", "card");
    auto cardLayout = new QVBoxLayout(card);
    cardLayout->setContentsMargins(30, 30, 30, 30);
    cardLayout->setSpacing(20);

    auto formLayout = new QFormLayout();
    formLayout->setVerticalSpacing(15);

    nameEdit = new QLineEdit(this); nameEdit->setEnabled(false);
    numEdit = new QLineEdit(this); numEdit->setEnabled(false);
    yearEdit = new QLineEdit(this); yearEdit->setEnabled(false);
    emailEdit = new QLineEdit(this);
    deptEdit = new QLineEdit(this);

    formLayout->addRow("Full Name (Locked):", nameEdit);
    formLayout->addRow("Student Number (Locked):", numEdit);
    formLayout->addRow("Enrollment Year (Locked):", yearEdit);
    formLayout->addRow("Email Address:", emailEdit);
    formLayout->addRow("Department:", deptEdit);
    cardLayout->addLayout(formLayout);

    saveBtn = new QPushButton("Save Changes", card);
    saveBtn->setProperty("class", "btn-primary");
    cardLayout->addWidget(saveBtn);
    connect(saveBtn, &QPushButton::clicked, this, &StudentProfileWindow::onSaveProfile);

    layout->addWidget(card);
    layout->addStretch();
}

void StudentProfileWindow::setStudent(Domain::Student* student) {
    currentStudent = student;
    if (!student) return;

    nameEdit->setText(QString::fromStdString(student->getFullName()));
    numEdit->setText(QString::fromStdString(student->getStudentNumber()));
    yearEdit->setText(QString::number(student->getEnrollmentYear()));
    emailEdit->setText(QString::fromStdString(student->getEmail()));
    deptEdit->setText(QString::fromStdString(student->getDepartment()));
}

void StudentProfileWindow::onSaveProfile() {
    if (!currentStudent) return;

    bool isValid = true;
    auto setError = [](QLineEdit* edit, bool err) {
        edit->setProperty("error", err);
        edit->style()->unpolish(edit);
        edit->style()->polish(edit);
    };

    if (emailEdit->text().trimmed().isEmpty() || !emailEdit->text().contains('@')) {
        setError(emailEdit, true);
        isValid = false;
    } else {
        setError(emailEdit, false);
    }

    if (deptEdit->text().trimmed().isEmpty()) {
        setError(deptEdit, true);
        isValid = false;
    } else {
        setError(deptEdit, false);
    }

    if (!isValid) return;

    Domain::Student updatedStudent(
        currentStudent->getId(),
        currentStudent->getFullName(),
        currentStudent->getUsername(),
        currentStudent->getPasswordHash(),
        emailEdit->text().trimmed().toStdString(),
        currentStudent->getStudentNumber(),
        deptEdit->text().trimmed().toStdString(),
        currentStudent->getEnrollmentYear()
    );
    
    updatedStudent.setCurrentRoomId(currentStudent->getCurrentRoomId());
    updatedStudent.setDormitoryId(currentStudent->getDormitoryId());

    auto result = studentService->updateStudent(updatedStudent);
    if (result.ok) {
        // Also update the pointer reference
        *currentStudent = updatedStudent;
        ToastNotification::show(this->window(), "Profile updated successfully.");
    } else {
        QMessageBox::warning(this, "Error", QString::fromStdString(result.error));
    }
}

} // namespace Presentation
