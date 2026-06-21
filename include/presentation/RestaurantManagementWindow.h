#pragma once
#include <QWidget>
#include "application/RestaurantService.h"

class QTableView;
class QStandardItemModel;
class QSortFilterProxyModel;
class QLineEdit;
class QLabel;
class QTabBar;
class QDateEdit;

namespace Presentation {

class RestaurantManagementWindow : public QWidget {
    Q_OBJECT
private:
    Application::RestaurantService* restaurantService;
    QTableView* mealTable;
    QStandardItemModel* mealModel;
    QSortFilterProxyModel* proxyModel;
    QTabBar* tabFilter;
    QLineEdit* searchBar;
    QDateEdit* dateSelector;
    QLabel* noDataLabel;

    int getSelectedMealId() const;
    Domain::Menu* getSelectedMenu() const;

public:
    explicit RestaurantManagementWindow(Application::RestaurantService* rs, QWidget* parent = nullptr);
    void loadMeals();

public slots:
    void onAddMeal();
    void onCreateMenu();
    void onTabChanged(int index);
    void onDateChanged();
};

} // namespace Presentation
