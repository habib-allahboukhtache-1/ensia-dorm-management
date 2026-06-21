#include "presentation/StudentMenuWindow.h"
#include "domain/Restaurant.h"
#include "domain/Menu.h"
#include "domain/Meal.h"
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QTableView>
#include <QHeaderView>
#include <QTabBar>
#include <QDateEdit>
#include <QStandardItemModel>
#include <QStandardItem>
namespace Presentation {

StudentMenuWindow::StudentMenuWindow(Application::RestaurantService* rs, QWidget* parent)
    : QWidget(parent), restaurantService(rs) {
    auto layout = new QVBoxLayout(this);
    layout->setContentsMargins(40, 40, 40, 40);
    layout->setSpacing(20);

    auto headerLayout = new QHBoxLayout();
    QLabel* header = new QLabel("Weekly Restaurant Menu", this);
    header->setProperty("class", "h1");
    headerLayout->addWidget(header);
    headerLayout->addStretch();
    layout->addLayout(headerLayout);

    auto filterLayout = new QHBoxLayout();
    dateSelector = new QDateEdit(QDate::currentDate(), this);
    dateSelector->setDisplayFormat("yyyy-MM-dd");
    dateSelector->setCalendarPopup(true);
    filterLayout->addWidget(new QLabel("Select Date:", this));
    filterLayout->addWidget(dateSelector);
    filterLayout->addStretch();
    layout->addLayout(filterLayout);

    tabFilter = new QTabBar(this);
    tabFilter->addTab("Breakfast");
    tabFilter->addTab("Lunch");
    tabFilter->addTab("Dinner");
    tabFilter->addTab("Snack");
    layout->addWidget(tabFilter);

    mealTable = new QTableView(this);
    mealModel = new QStandardItemModel(this);
    mealTable->setModel(mealModel);
    mealTable->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    mealTable->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch); // Name
    mealTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch); // Description
    mealTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    mealTable->setSelectionMode(QAbstractItemView::SingleSelection);
    mealTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    layout->addWidget(mealTable);

    noDataLabel = new QLabel("No menu scheduled for this date and category.", this);
    noDataLabel->setAlignment(Qt::AlignCenter);
    noDataLabel->setProperty("class", "subtitle");
    layout->addWidget(noDataLabel);

    connect(tabFilter, &QTabBar::currentChanged, this, &StudentMenuWindow::onTabChanged);
    connect(dateSelector, &QDateEdit::dateChanged, this, &StudentMenuWindow::onDateChanged);

    loadMeals();
}

void StudentMenuWindow::loadMeals() {
    mealModel->clear();
    mealModel->setHorizontalHeaderLabels({"Meal Name", "Description", "Price", "Calories"});
    
    auto rOpt = restaurantService->findRestaurantById(1);
    if (!rOpt) return;
    auto& r = *rOpt;
    
    std::string dateStr = dateSelector->date().toString("yyyy-MM-dd").toStdString();
    Common::MealCategory cat = static_cast<Common::MealCategory>(tabFilter->currentIndex());
    
    auto menuOpt = restaurantService->getDailyMenu(1, dateStr);
    
    if (!menuOpt || menuOpt->getMealType() != cat) {
        Domain::Menu* matchingMenu = nullptr;
        for (auto m : r.getMenus()) {
            if (m.getDate() == dateStr && m.getMealType() == cat) {
                menuOpt = m;
                break;
            }
        }
    }
    
    if (!menuOpt || menuOpt->getMealType() != cat || menuOpt->getDate() != dateStr) {
        mealTable->setVisible(false);
        noDataLabel->setVisible(true);
        return;
    }
    
    mealTable->setVisible(true);
    noDataLabel->setVisible(false);
    
    for (const auto& m : menuOpt->getMeals()) {
        QList<QStandardItem*> row;
        row << new QStandardItem(QString::fromStdString(m.getName()));
        row << new QStandardItem(QString::fromStdString(m.getDescription()));
        row << new QStandardItem("$" + QString::number(m.getPrice(), 'f', 2));
        row << new QStandardItem(QString::number(m.getCalories()) + " kcal");
        mealModel->appendRow(row);
    }
}

void StudentMenuWindow::onTabChanged(int index) {
    loadMeals();
}

void StudentMenuWindow::onDateChanged() {
    loadMeals();
}

} // namespace Presentation
