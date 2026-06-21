#pragma once
#include <QWidget>
#include "application/StudentService.h"

class QTableView;
class QStandardItemModel;
class QSortFilterProxyModel;
class QLineEdit;
class QLabel;

namespace Presentation {

class StudentManagementWindow : public QWidget {
    Q_OBJECT
private:
    Application::StudentService* studentService;
    QTableView* table;
    QStandardItemModel* model;
    QSortFilterProxyModel* proxyModel;
    QLineEdit* searchBar;
    QLabel* noDataLabel;

public:
    explicit StudentManagementWindow(Application::StudentService* ss, QWidget* parent = nullptr);
    void loadStudents();

public slots:
    void onAddStudent();
    void onEditStudent();
    void onDeleteStudent();
};

} // namespace Presentation
