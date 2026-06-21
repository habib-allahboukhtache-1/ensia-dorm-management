#include "presentation/StudentManagementWindow.h"
#include "presentation/components/ToastNotification.h"
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QTableView>
#include <QPushButton>
#include <QHeaderView>
#include <QLineEdit>
#include <QStandardItemModel>
#include <QSortFilterProxyModel>
#include <QDialog>
#include <QFormLayout>
#include <QMessageBox>
#include <QStyle>

namespace Presentation {

class StudentDialog : public QDialog {
public:
    QLineEdit* nameEdit;
    QLineEdit* numEdit;
    QLineEdit* deptEdit;
    QLineEdit* yearEdit;
    QLineEdit* emailEdit;
    QLineEdit* userEdit;
    QLineEdit* passEdit;

    StudentDialog(QWidget* parent = nullptr) : QDialog(parent) {
        setWindowTitle("Student Details");
        resize(400, 350);
        
        auto mainLayout = new QVBoxLayout(this);
        auto formLayout = new QFormLayout();
        
        nameEdit = new QLineEdit(this);
        numEdit = new QLineEdit(this);
        deptEdit = new QLineEdit(this);
        yearEdit = new QLineEdit(this);
        emailEdit = new QLineEdit(this);
        userEdit = new QLineEdit(this);
        passEdit = new QLineEdit(this);
        passEdit->setEchoMode(QLineEdit::Password);
        
        formLayout->addRow("Full Name:", nameEdit);
        formLayout->addRow("Student Number:", numEdit);
        formLayout->addRow("Department:", deptEdit);
        formLayout->addRow("Enrollment Year:", yearEdit);
        formLayout->addRow("Email:", emailEdit);
        formLayout->addRow("Username:", userEdit);
        formLayout->addRow("Password:", passEdit);
        
        mainLayout->addLayout(formLayout);
        
        auto btnLayout = new QHBoxLayout();
        auto saveBtn = new QPushButton("Save", this);
        saveBtn->setProperty("class", "btn-primary");
        auto cancelBtn = new QPushButton("Cancel", this);
        cancelBtn->setProperty("class", "btn-danger");
        
        btnLayout->addStretch();
        btnLayout->addWidget(saveBtn);
        btnLayout->addWidget(cancelBtn);
        mainLayout->addLayout(btnLayout);
        
        connect(saveBtn, &QPushButton::clicked, this, &StudentDialog::onSave);
        connect(cancelBtn, &QPushButton::clicked, this, &QDialog::reject);
    }
    
    void onSave() {
        bool isValid = true;
        auto setError = [](QLineEdit* edit, bool err) {
            edit->setProperty("error", err);
            edit->style()->unpolish(edit);
            edit->style()->polish(edit);
        };
        
        if (nameEdit->text().trimmed().isEmpty()) {
            setError(nameEdit, true);
            isValid = false;
        } else {
            setError(nameEdit, false);
        }
        
        if (numEdit->text().trimmed().isEmpty()) {
            setError(numEdit, true);
            isValid = false;
        } else {
            setError(numEdit, false);
        }
        
        if (deptEdit->text().trimmed().isEmpty()) {
            setError(deptEdit, true);
            isValid = false;
        } else {
            setError(deptEdit, false);
        }
        
        bool ok;
        int year = yearEdit->text().toInt(&ok);
        if (!ok || year < 1900 || year > 2100) {
            setError(yearEdit, true);
            isValid = false;
        } else {
            setError(yearEdit, false);
        }
        
        if (emailEdit->text().trimmed().isEmpty() || !emailEdit->text().contains('@')) {
            setError(emailEdit, true);
            isValid = false;
        } else {
            setError(emailEdit, false);
        }
        
        if (userEdit->text().trimmed().isEmpty()) {
            setError(userEdit, true);
            isValid = false;
        } else {
            setError(userEdit, false);
        }
        
        if (isValid) {
            accept();
        }
    }
};

StudentManagementWindow::StudentManagementWindow(Application::StudentService* ss, QWidget* parent)
    : QWidget(parent), studentService(ss) {
    auto layout = new QVBoxLayout(this);
    layout->setContentsMargins(40, 40, 40, 40);
    layout->setSpacing(20);

    auto headerLayout = new QHBoxLayout();
    QLabel* header = new QLabel("Student Management", this);
    header->setProperty("class", "h1");
    headerLayout->addWidget(header);
    
    headerLayout->addStretch();
    
    QPushButton* addBtn = new QPushButton("Add Student", this);
    addBtn->setProperty("class", "btn-primary");
    headerLayout->addWidget(addBtn);
    layout->addLayout(headerLayout);

    searchBar = new QLineEdit(this);
    searchBar->setPlaceholderText("Search students...");
    layout->addWidget(searchBar);

    table = new QTableView(this);
    model = new QStandardItemModel(this);
    proxyModel = new QSortFilterProxyModel(this);
    proxyModel->setSourceModel(model);
    proxyModel->setFilterKeyColumn(-1); // search all columns
    proxyModel->setFilterCaseSensitivity(Qt::CaseInsensitive);
    table->setModel(proxyModel);
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    table->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch); // Name
    table->horizontalHeader()->setSectionResizeMode(5, QHeaderView::Stretch); // Email
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    layout->addWidget(table);

    noDataLabel = new QLabel("No students found. Click 'Add Student' to get started.", this);
    noDataLabel->setAlignment(Qt::AlignCenter);
    noDataLabel->setProperty("class", "subtitle");
    layout->addWidget(noDataLabel);

    auto buttonsLayout = new QHBoxLayout();
    QPushButton* editBtn = new QPushButton("Edit Student", this);
    editBtn->setProperty("class", "btn-primary");
    QPushButton* deleteBtn = new QPushButton("Delete", this);
    deleteBtn->setProperty("class", "btn-danger");
    
    buttonsLayout->addWidget(editBtn);
    buttonsLayout->addWidget(deleteBtn);
    buttonsLayout->addStretch();
    layout->addLayout(buttonsLayout);

    connect(addBtn, &QPushButton::clicked, this, &StudentManagementWindow::onAddStudent);
    connect(editBtn, &QPushButton::clicked, this, &StudentManagementWindow::onEditStudent);
    connect(deleteBtn, &QPushButton::clicked, this, &StudentManagementWindow::onDeleteStudent);
    connect(searchBar, &QLineEdit::textChanged, proxyModel, &QSortFilterProxyModel::setFilterFixedString);

    loadStudents();
}

void StudentManagementWindow::loadStudents() {
    model->clear();
    model->setHorizontalHeaderLabels({"ID", "Name", "Student Number", "Department", "Enrollment Year", "Email", "Status"});
    
    auto students = studentService->listAllStudents();
    if (students.empty()) {
        table->setVisible(false);
        noDataLabel->setVisible(true);
        return;
    }
    
    table->setVisible(true);
    noDataLabel->setVisible(false);
    
    for (const auto& s : students) {
        QList<QStandardItem*> rowItems;
        
        auto* idItem = new QStandardItem(QString::number(s.getId()));
        idItem->setData(s.getId(), Qt::UserRole);
        rowItems << idItem;
        
        rowItems << new QStandardItem(QString::fromStdString(s.getFullName()));
        rowItems << new QStandardItem(QString::fromStdString(s.getStudentNumber()));
        rowItems << new QStandardItem(QString::fromStdString(s.getDepartment()));
        rowItems << new QStandardItem(QString::number(s.getEnrollmentYear()));
        rowItems << new QStandardItem(QString::fromStdString(s.getEmail()));
        
        QString status = "Unassigned";
        if (s.getCurrentRoomId() > 0) {
            status = "Assigned (Room ID " + QString::number(s.getCurrentRoomId()) + ")";
        }
        rowItems << new QStandardItem(status);
        
        model->appendRow(rowItems);
    }
}

void StudentManagementWindow::onAddStudent() {
    StudentDialog dialog(this);
    dialog.setWindowTitle("Add Student");
    
    if (dialog.exec() == QDialog::Accepted) {
        // Fix 5: ID is assigned by the repository within registerStudent, not manually here.
        Domain::Student newStudent(
            -1, // Let service/repo assign the ID
            dialog.nameEdit->text().trimmed().toStdString(),
            dialog.userEdit->text().trimmed().toStdString(),
            dialog.passEdit->text().toStdString(),
            dialog.emailEdit->text().trimmed().toStdString(),
            dialog.numEdit->text().trimmed().toStdString(),
            dialog.deptEdit->text().trimmed().toStdString(),
            dialog.yearEdit->text().toInt()
        );
        
        auto result = studentService->registerStudent(newStudent);
        if (result.ok) {
            ToastNotification::show(this->window(), "Student registered successfully.");
            loadStudents();
        } else {
            QMessageBox::warning(this, "Registration Failed", QString::fromStdString(result.error));
        }
    }
}

void StudentManagementWindow::onEditStudent() {
    QModelIndexList selected = table->selectionModel()->selectedRows();
    if (selected.isEmpty()) {
        QMessageBox::warning(this, "No Selection", "Please select a student to edit.");
        return;
    }
    
    int proxyRow = selected.first().row();
    QModelIndex sourceIndex = proxyModel->mapToSource(proxyModel->index(proxyRow, 0));
    int studentId = model->data(sourceIndex, Qt::UserRole).toInt();
    
    auto sOpt = studentService->findStudentById(studentId);
    if (!sOpt) return;
    auto& s = *sOpt;
    
    StudentDialog dialog(this);
    dialog.setWindowTitle("Edit Student");
    dialog.nameEdit->setText(QString::fromStdString(s.getFullName()));
    dialog.numEdit->setText(QString::fromStdString(s.getStudentNumber()));
    dialog.numEdit->setEnabled(false);
    dialog.deptEdit->setText(QString::fromStdString(s.getDepartment()));
    dialog.yearEdit->setText(QString::number(s.getEnrollmentYear()));
    dialog.emailEdit->setText(QString::fromStdString(s.getEmail()));
    dialog.userEdit->setText(QString::fromStdString(s.getUsername()));
    dialog.userEdit->setEnabled(false);
    dialog.passEdit->setText(QString::fromStdString(s.getPasswordHash()));
    
    if (dialog.exec() == QDialog::Accepted) {
        Domain::Student updatedStudent(
            studentId,
            dialog.nameEdit->text().trimmed().toStdString(),
            s.getUsername(),
            dialog.passEdit->text().toStdString(),
            dialog.emailEdit->text().trimmed().toStdString(),
            s.getStudentNumber(),
            dialog.deptEdit->text().trimmed().toStdString(),
            dialog.yearEdit->text().toInt()
        );
        
        updatedStudent.setCurrentRoomId(s.getCurrentRoomId());
        updatedStudent.setDormitoryId(s.getDormitoryId());
        
        auto result = studentService->updateStudent(updatedStudent);
        if (result.ok) {
            ToastNotification::show(this->window(), "Student updated successfully.");
            loadStudents();
        } else {
            QMessageBox::warning(this, "Update Failed", QString::fromStdString(result.error));
        }
    }
}

void StudentManagementWindow::onDeleteStudent() {
    QModelIndexList selected = table->selectionModel()->selectedRows();
    if (selected.isEmpty()) {
        QMessageBox::warning(this, "No Selection", "Please select a student to delete.");
        return;
    }
    
    int proxyRow = selected.first().row();
    QModelIndex sourceIndex = proxyModel->mapToSource(proxyModel->index(proxyRow, 0));
    int studentId = model->data(sourceIndex, Qt::UserRole).toInt();
    
    auto sOpt = studentService->findStudentById(studentId);
    if (!sOpt) return;
    auto& s = *sOpt;
    
    auto reply = QMessageBox::question(this, "Confirm Delete", 
                                       "Are you sure you want to delete student: " + QString::fromStdString(s.getFullName()) + "?",
                                       QMessageBox::Yes | QMessageBox::No);
    
    if (reply == QMessageBox::Yes) {
        auto result = studentService->removeStudent(studentId);
        if (result.ok) {
            ToastNotification::show(this->window(), "Student deleted successfully.");
            loadStudents();
        } else {
            QMessageBox::warning(this, "Delete Failed", QString::fromStdString(result.error));
        }
    }
}

} // namespace Presentation
