#include "presentation/DormitoryManagementWindow.h"
#include "presentation/components/ToastNotification.h"
#include "domain/Dormitory.h"
#include "domain/Room.h"
#include "domain/Student.h"
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QTableView>
#include <QPushButton>
#include <QHeaderView>
#include <QLineEdit>
#include <QStandardItemModel>
#include <QDialog>
#include <QFormLayout>
#include <QMessageBox>
#include <QComboBox>

namespace Presentation {

class DormitoryDialog : public QDialog {
public:
    QLineEdit* nameEdit;
    QLineEdit* addrEdit;
    QLineEdit* capEdit;

    DormitoryDialog(QWidget* parent = nullptr) : QDialog(parent) {
        setWindowTitle("Dormitory Details");
        resize(350, 200);
        auto layout = new QFormLayout(this);
        nameEdit = new QLineEdit(this);
        addrEdit = new QLineEdit(this);
        capEdit = new QLineEdit(this);
        
        layout->addRow("Name:", nameEdit);
        layout->addRow("Address:", addrEdit);
        layout->addRow("Capacity:", capEdit);
        
        auto btnLayout = new QHBoxLayout();
        auto saveBtn = new QPushButton("Save", this);
        saveBtn->setProperty("class", "btn-primary");
        auto cancelBtn = new QPushButton("Cancel", this);
        cancelBtn->setProperty("class", "btn-danger");
        
        btnLayout->addStretch();
        btnLayout->addWidget(saveBtn);
        btnLayout->addWidget(cancelBtn);
        layout->addRow(btnLayout);
        
        connect(saveBtn, &QPushButton::clicked, this, &DormitoryDialog::onSave);
        connect(cancelBtn, &QPushButton::clicked, this, &QDialog::reject);
    }

    void onSave() {
        bool isValid = true;
        auto setError = [](QLineEdit* edit, bool err) {
            edit->setProperty("error", err);
            edit->style()->unpolish(edit);
            edit->style()->polish(edit);
        };
        
        if (nameEdit->text().trimmed().isEmpty()) { setError(nameEdit, true); isValid = false; }
        else { setError(nameEdit, false); }
        
        if (addrEdit->text().trimmed().isEmpty()) { setError(addrEdit, true); isValid = false; }
        else { setError(addrEdit, false); }
        
        bool ok;
        int cap = capEdit->text().toInt(&ok);
        if (!ok || cap <= 0) { setError(capEdit, true); isValid = false; }
        else { setError(capEdit, false); }
        
        if (isValid) accept();
    }
};

class RoomDialog : public QDialog {
public:
    QLineEdit* numEdit;
    QLineEdit* capEdit;
    QComboBox* statusCombo;

    RoomDialog(QWidget* parent = nullptr) : QDialog(parent) {
        setWindowTitle("Room Details");
        resize(350, 200);
        auto layout = new QFormLayout(this);
        numEdit = new QLineEdit(this);
        capEdit = new QLineEdit(this);
        statusCombo = new QComboBox(this);
        
        statusCombo->addItems({"Available", "Occupied", "Maintenance", "Full"});
        
        layout->addRow("Room Number:", numEdit);
        layout->addRow("Capacity:", capEdit);
        layout->addRow("Status:", statusCombo);
        
        auto btnLayout = new QHBoxLayout();
        auto saveBtn = new QPushButton("Save", this);
        saveBtn->setProperty("class", "btn-primary");
        auto cancelBtn = new QPushButton("Cancel", this);
        cancelBtn->setProperty("class", "btn-danger");
        
        btnLayout->addStretch();
        btnLayout->addWidget(saveBtn);
        btnLayout->addWidget(cancelBtn);
        layout->addRow(btnLayout);
        
        connect(saveBtn, &QPushButton::clicked, this, &RoomDialog::onSave);
        connect(cancelBtn, &QPushButton::clicked, this, &QDialog::reject);
    }

    void onSave() {
        bool isValid = true;
        auto setError = [](QLineEdit* edit, bool err) {
            edit->setProperty("error", err);
            edit->style()->unpolish(edit);
            edit->style()->polish(edit);
        };
        
        if (numEdit->text().trimmed().isEmpty()) { setError(numEdit, true); isValid = false; }
        else { setError(numEdit, false); }
        
        bool ok;
        int cap = capEdit->text().toInt(&ok);
        if (!ok || cap <= 0) { setError(capEdit, true); isValid = false; }
        else { setError(capEdit, false); }
        
        if (isValid) accept();
    }
};

class AssignStudentDialog : public QDialog {
public:
    QComboBox* studentCombo;

    AssignStudentDialog(const std::vector<Domain::Student>& students, QWidget* parent = nullptr) : QDialog(parent) {
        setWindowTitle("Assign Student to Room");
        resize(350, 120);
        auto layout = new QVBoxLayout(this);
        
        layout->addWidget(new QLabel("Select Student:", this));
        studentCombo = new QComboBox(this);
        
        for (const auto& s : students) {
            studentCombo->addItem(QString::fromStdString(s.getFullName()) + " (" + QString::fromStdString(s.getStudentNumber()) + ")", s.getId());
        }
        layout->addWidget(studentCombo);
        
        auto btnLayout = new QHBoxLayout();
        auto assignBtn = new QPushButton("Assign", this);
        assignBtn->setProperty("class", "btn-primary");
        auto cancelBtn = new QPushButton("Cancel", this);
        cancelBtn->setProperty("class", "btn-danger");
        
        btnLayout->addStretch();
        btnLayout->addWidget(assignBtn);
        btnLayout->addWidget(cancelBtn);
        layout->addLayout(btnLayout);
        
        connect(assignBtn, &QPushButton::clicked, this, &QDialog::accept);
        connect(cancelBtn, &QPushButton::clicked, this, &QDialog::reject);
    }
};

DormitoryManagementWindow::DormitoryManagementWindow(Application::StudentService* ss, Application::DormitoryService* ds, Application::RoomService* rs, Application::AllocationService* as, QWidget* parent)
    : QWidget(parent), studentService(ss), dormitoryService(ds), roomService(rs), allocationService(as) {
    auto layout = new QVBoxLayout(this);
    layout->setContentsMargins(40, 40, 40, 40);
    layout->setSpacing(15);

    auto headerLayout = new QHBoxLayout();
    QLabel* header = new QLabel("Dormitory & Room Management", this);
    header->setProperty("class", "h1");
    headerLayout->addWidget(header);
    headerLayout->addStretch();
    
    QPushButton* addDormBtn = new QPushButton("Add Dormitory", this);
    addDormBtn->setProperty("class", "btn-primary");
    QPushButton* deleteDormBtn = new QPushButton("Delete Dormitory", this);
    deleteDormBtn->setProperty("class", "btn-danger");
    
    headerLayout->addWidget(addDormBtn);
    headerLayout->addWidget(deleteDormBtn);
    layout->addLayout(headerLayout);

    layout->addWidget(new QLabel("Dormitories", this));

    dormTable = new QTableView(this);
    dormModel = new QStandardItemModel(this);
    dormTable->setModel(dormModel);
    dormTable->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    dormTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch); // Name
    dormTable->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch); // Address
    dormTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    dormTable->setSelectionMode(QAbstractItemView::SingleSelection);
    dormTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    layout->addWidget(dormTable);

    dormNoDataLabel = new QLabel("No dormitories found. Click 'Add Dormitory' to create one.", this);
    dormNoDataLabel->setAlignment(Qt::AlignCenter);
    dormNoDataLabel->setProperty("class", "subtitle");
    layout->addWidget(dormNoDataLabel);

    auto roomHeaderLayout = new QHBoxLayout();
    roomHeaderLayout->addWidget(new QLabel("Rooms in Selected Dormitory", this));
    roomHeaderLayout->addStretch();
    
    addRoomBtn = new QPushButton("Add Room", this);
    addRoomBtn->setProperty("class", "btn-success");
    assignStudentBtn = new QPushButton("Assign Student", this);
    assignStudentBtn->setProperty("class", "btn-primary");
    releaseStudentBtn = new QPushButton("Release Student", this);
    releaseStudentBtn->setProperty("class", "btn-danger");
    
    roomHeaderLayout->addWidget(addRoomBtn);
    roomHeaderLayout->addWidget(assignStudentBtn);
    roomHeaderLayout->addWidget(releaseStudentBtn);
    layout->addLayout(roomHeaderLayout);

    roomTable = new QTableView(this);
    roomModel = new QStandardItemModel(this);
    roomTable->setModel(roomModel);
    roomTable->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    roomTable->horizontalHeader()->setSectionResizeMode(5, QHeaderView::Stretch); // Occupants
    roomTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    roomTable->setSelectionMode(QAbstractItemView::SingleSelection);
    roomTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    layout->addWidget(roomTable);

    roomNoDataLabel = new QLabel("Select a dormitory to view and manage its rooms.", this);
    roomNoDataLabel->setAlignment(Qt::AlignCenter);
    roomNoDataLabel->setProperty("class", "subtitle");
    layout->addWidget(roomNoDataLabel);

    connect(addDormBtn, &QPushButton::clicked, this, &DormitoryManagementWindow::onAddDormitory);
    connect(deleteDormBtn, &QPushButton::clicked, this, &DormitoryManagementWindow::onDeleteDormitory);
    connect(dormTable, &QTableView::clicked, this, &DormitoryManagementWindow::onDormitorySelected);
    
    connect(addRoomBtn, &QPushButton::clicked, this, &DormitoryManagementWindow::onAddRoom);
    connect(assignStudentBtn, &QPushButton::clicked, this, &DormitoryManagementWindow::onAssignRoom);
    connect(releaseStudentBtn, &QPushButton::clicked, this, &DormitoryManagementWindow::onReleaseStudent);

    addRoomBtn->setEnabled(false);
    assignStudentBtn->setEnabled(false);
    releaseStudentBtn->setEnabled(false);

    loadDormitories();
}

int DormitoryManagementWindow::getSelectedDormitoryId() const {
    QModelIndexList selected = dormTable->selectionModel()->selectedRows();
    if (selected.isEmpty()) return -1;
    return dormModel->data(dormModel->index(selected.first().row(), 0), Qt::UserRole).toInt();
}

int DormitoryManagementWindow::getSelectedRoomId() const {
    QModelIndexList selected = roomTable->selectionModel()->selectedRows();
    if (selected.isEmpty()) return -1;
    return roomModel->data(roomModel->index(selected.first().row(), 0), Qt::UserRole).toInt();
}

void DormitoryManagementWindow::loadDormitories() {
    dormModel->clear();
    dormModel->setHorizontalHeaderLabels({"ID", "Name", "Address", "Capacity", "Occupancy Rate"});
    auto dorms = dormitoryService->listAllDormitories();
    if (dorms.empty()) {
        dormTable->setVisible(false);
        dormNoDataLabel->setVisible(true);
        roomTable->setVisible(false);
        roomNoDataLabel->setVisible(true);
        addRoomBtn->setEnabled(false);
        assignStudentBtn->setEnabled(false);
        releaseStudentBtn->setEnabled(false);
        return;
    }
    dormTable->setVisible(true);
    dormNoDataLabel->setVisible(false);
    for (const auto& d : dorms) {
        QList<QStandardItem*> row;
        auto* idItem = new QStandardItem(QString::number(d.getId()));
        idItem->setData(d.getId(), Qt::UserRole);
        row << idItem;
        row << new QStandardItem(QString::fromStdString(d.getName()));
        row << new QStandardItem(QString::fromStdString(d.getAddress()));
        row << new QStandardItem(QString::number(d.getTotalCapacity()));
        row << new QStandardItem(QString::number(dormitoryService->getOccupancyReport(d.getId()) * 100, 'f', 1) + "%");
        dormModel->appendRow(row);
    }
}

void DormitoryManagementWindow::onDormitorySelected(const QModelIndex& index) {
    int dormId = getSelectedDormitoryId();
    if (dormId > 0) {
        addRoomBtn->setEnabled(true);
        loadRoomsForDormitory(dormId);
    }
}

void DormitoryManagementWindow::loadRoomsForDormitory(int dormId) {
    roomModel->clear();
    roomModel->setHorizontalHeaderLabels({"ID", "Room Number", "Capacity", "Occupancy", "Status", "Occupants"});
    auto dorm = dormitoryService->findDormitoryById(dormId);
    if (!dorm) return;
    auto rooms = roomService->listRoomsForDormitory(dormId);
    if (rooms.empty()) {
        roomTable->setVisible(false);
        roomNoDataLabel->setText("No rooms found in this dormitory. Click 'Add Room' to create one.");
        roomNoDataLabel->setVisible(true);
        assignStudentBtn->setEnabled(false);
        releaseStudentBtn->setEnabled(false);
        return;
    }
    roomTable->setVisible(true);
    roomNoDataLabel->setVisible(false);
    for (const auto& r : rooms) {
        QList<QStandardItem*> row;
        auto* idItem = new QStandardItem(QString::number(r.getId()));
        idItem->setData(r.getId(), Qt::UserRole);
        row << idItem;
        row << new QStandardItem(QString::fromStdString(r.getRoomNumber()));
        row << new QStandardItem(QString::number(r.getCapacity()));
        row << new QStandardItem(QString::number(r.getCurrentOccupancy()));
        
        QString statusStr = "Available";
        if (r.getStatus() == Common::RoomStatus::OCCUPIED) statusStr = "Occupied";
        else if (r.getStatus() == Common::RoomStatus::MAINTENANCE) statusStr = "Maintenance";
        else if (r.getStatus() == Common::RoomStatus::FULL) statusStr = "Full";
        row << new QStandardItem(statusStr);

        QStringList occupantNames;
        for (int sid : r.getOccupantIds()) {
            auto sOpt = studentService->findStudentById(sid);
            if (sOpt) occupantNames << QString::fromStdString(sOpt->getFullName());
        }
        row << new QStandardItem(occupantNames.join(", "));
        roomModel->appendRow(row);
    }
    assignStudentBtn->setEnabled(true);
    releaseStudentBtn->setEnabled(true);
}

void DormitoryManagementWindow::onAddDormitory() {
    DormitoryDialog dialog(this);
    if (dialog.exec() == QDialog::Accepted) {
        Domain::Dormitory newDorm(
            -1,
            dialog.nameEdit->text().trimmed().toStdString(),
            dialog.addrEdit->text().trimmed().toStdString(),
            dialog.capEdit->text().toInt()
        );
        auto result = dormitoryService->createDormitory(newDorm);
        if (result.ok) {
            ToastNotification::show(this->window(), "Dormitory created successfully.");
            loadDormitories();
        } else {
            QMessageBox::warning(this, "Error", QString::fromStdString(result.error));
        }
    }
}

void DormitoryManagementWindow::onDeleteDormitory() {
    int dormId = getSelectedDormitoryId();
    if (dormId <= 0) {
        QMessageBox::warning(this, "No Selection", "Please select a dormitory to delete.");
        return;
    }
    auto dormOpt = dormitoryService->findDormitoryById(dormId);
    if (!dormOpt) return;
    auto& dorm = *dormOpt;

    if (QMessageBox::question(this, "Confirm", "Delete Dormitory: " + QString::fromStdString(dorm.getName()) + "?", QMessageBox::Yes | QMessageBox::No) == QMessageBox::Yes) {
        auto result = dormitoryService->deleteDormitory(dormId);
        if (result.ok) {
            ToastNotification::show(this->window(), "Dormitory deleted successfully.");
            loadDormitories();
        } else {
            QMessageBox::warning(this, "Cannot Delete", QString::fromStdString(result.error));
        }
    }
}

void DormitoryManagementWindow::onAddRoom() {
    int dormId = getSelectedDormitoryId();
    if (dormId <= 0) return;
    auto dormOpt = dormitoryService->findDormitoryById(dormId);
    if (!dormOpt) return;
    
    RoomDialog dialog(this);
    if (dialog.exec() == QDialog::Accepted) {
        Common::RoomStatus status = static_cast<Common::RoomStatus>(dialog.statusCombo->currentIndex());
        Domain::Room newRoom(
            -1,
            dialog.numEdit->text().trimmed().toStdString(),
            dialog.capEdit->text().toInt(),
            0,
            status
        );
        auto result = roomService->addRoomToDormitory(newRoom, dormId);
        if (result.ok) {
            ToastNotification::show(this->window(), "Room added successfully.");
            loadRoomsForDormitory(dormId);
            loadDormitories(); // refresh occupancy
        } else {
            QMessageBox::warning(this, "Error", QString::fromStdString(result.error));
        }
    }
}

void DormitoryManagementWindow::onAssignRoom() {
    int dormId = getSelectedDormitoryId();
    int roomId = getSelectedRoomId();
    if (dormId <= 0 || roomId <= 0) {
        QMessageBox::warning(this, "No Selection", "Please select a room to assign a student.");
        return;
    }
    auto roomOpt = roomService->findRoomById(roomId);
    if (!roomOpt) return;
    auto& room = *roomOpt;
    
    if (room.getCurrentOccupancy() >= room.getCapacity()) {
        QMessageBox::warning(this, "Room Full", "This room is already at full capacity.");
        return;
    }

    std::vector<Domain::Student> unassignedStudents;
    for (const auto& s : studentService->listAllStudents()) {
        if (!s.isAssigned()) {
            unassignedStudents.push_back(s);
        }
    }
    if (unassignedStudents.empty()) {
        QMessageBox::warning(this, "No Students", "There are no unassigned students available.");
        return;
    }

    AssignStudentDialog dialog(unassignedStudents, this);
    if (dialog.exec() == QDialog::Accepted) {
        int studentId = dialog.studentCombo->currentData().toInt();
        
        // Let AllocationService handle it
        auto result = allocationService->assignStudentToRoom(studentId, roomId);
        if (result.ok) {
            // As AllocationService handles Room and Student, we just tell Student about DormitoryId
            auto sOpt = studentService->findStudentById(studentId);
            if (sOpt) {
                auto& s = *sOpt;
                s.setDormitoryId(dormId);
                studentService->updateStudent(s);
            }
            ToastNotification::show(this->window(), "Student assigned to room successfully.");
            loadRoomsForDormitory(dormId);
            loadDormitories();
        } else {
            QMessageBox::warning(this, "Assignment Failed", QString::fromStdString(result.error));
        }
    }
}

void DormitoryManagementWindow::onReleaseStudent() {
    int dormId = getSelectedDormitoryId();
    int roomId = getSelectedRoomId();
    if (dormId <= 0 || roomId <= 0) {
        QMessageBox::warning(this, "No Selection", "Please select a room first.");
        return;
    }
    auto roomOpt = roomService->findRoomById(roomId);
    if (!roomOpt) return;
    auto& room = *roomOpt;
    
    auto occupants = room.getOccupantIds();
    if (occupants.empty()) {
        QMessageBox::warning(this, "No Occupants", "This room is empty.");
        return;
    }
    
    QDialog releaseDialog(this);
    releaseDialog.setWindowTitle("Release Student");
    auto* layout = new QVBoxLayout(&releaseDialog);
    layout->addWidget(new QLabel("Select student to release:", &releaseDialog));
    
    auto* combo = new QComboBox(&releaseDialog);
    for (int sid : occupants) {
        auto sOpt = studentService->findStudentById(sid);
        if (sOpt) {
            combo->addItem(QString::fromStdString(sOpt->getFullName()), sid);
        }
    }
    layout->addWidget(combo);

    auto* btnLayout = new QHBoxLayout();
    auto* relBtn = new QPushButton("Release", &releaseDialog);
    relBtn->setProperty("class", "btn-danger");
    auto* canBtn = new QPushButton("Cancel", &releaseDialog);
    canBtn->setProperty("class", "btn-primary");
    btnLayout->addStretch();
    btnLayout->addWidget(relBtn);
    btnLayout->addWidget(canBtn);
    layout->addLayout(btnLayout);
    
    connect(relBtn, &QPushButton::clicked, &releaseDialog, &QDialog::accept);
    connect(canBtn, &QPushButton::clicked, &releaseDialog, &QDialog::reject);
    
    if (releaseDialog.exec() == QDialog::Accepted) {
        int sId = combo->currentData().toInt();
        auto result = allocationService->releaseStudentFromRoom(sId);
        if (result.ok) {
            ToastNotification::show(this->window(), "Student released successfully.");
            loadRoomsForDormitory(dormId);
            loadDormitories();
        } else {
            QMessageBox::warning(this, "Release Failed", QString::fromStdString(result.error));
        }
    }
}

} // namespace Presentation
