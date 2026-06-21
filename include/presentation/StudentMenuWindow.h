#pragma once
#include <QWidget>
#include "application/RestaurantService.h"

class QTableView;
class QStandardItemModel;
class QTabBar;
class QDateEdit;
class QLabel;

namespace Presentation {

class StudentMenuWindow : public QWidget {
    Q_OBJECT
private:
    Application::RestaurantService* restaurantService;
    QTableView* mealTable;
    QStandardItemModel* mealModel;
    QTabBar* tabFilter;
    QDateEdit* dateSelector;
    QLabel* noDataLabel;

public:
    explicit StudentMenuWindow(Application::RestaurantService* rs, QWidget* parent = nullptr);
    void loadMeals();

public slots:
    void onTabChanged(int index);
    void onDateChanged();
};

} // namespace Presentation
