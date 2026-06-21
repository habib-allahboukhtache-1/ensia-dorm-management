#pragma once
#include <QWidget>
#include "application/StudentService.h"
#include "application/DormitoryService.h"
#include "application/RoomService.h"
#include "application/AllocationService.h"

class QTableView;
class QStandardItemModel;
class QLabel;
class QPushButton;
class QModelIndex;

namespace Presentation {

class DormitoryManagementWindow : public QWidget {
    Q_OBJECT
private:
    Application::StudentService* studentService;
    Application::DormitoryService* dormitoryService;
    Application::RoomService* roomService;
    Application::AllocationService* allocationService;

    QTableView* dormTable;
    QStandardItemModel* dormModel;
    QTableView* roomTable;
    QStandardItemModel* roomModel;
    
    QLabel* dormNoDataLabel;
    QLabel* roomNoDataLabel;
    
    QPushButton* addRoomBtn;
    QPushButton* assignStudentBtn;
    QPushButton* releaseStudentBtn;

    int getSelectedDormitoryId() const;
    int getSelectedRoomId() const;

public:
    explicit DormitoryManagementWindow(Application::StudentService* ss, Application::DormitoryService* ds, Application::RoomService* rs, Application::AllocationService* as, QWidget* parent = nullptr);
    void loadDormitories();
    void loadRoomsForDormitory(int dormId);

public slots:
    void onAddDormitory();
    void onDeleteDormitory();
    void onDormitorySelected(const QModelIndex& index);
    
    void onAddRoom();
    void onAssignRoom();
    void onReleaseStudent();
};

} // namespace Presentation
