#include "presentation/RestaurantManagementWindow.h"
#include "presentation/components/ToastNotification.h"
#include "domain/Restaurant.h"
#include "domain/Menu.h"
#include "domain/Meal.h"
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QTableView>
#include <QPushButton>
#include <QHeaderView>
#include <QLineEdit>
#include <QStandardItemModel>
#include <QSortFilterProxyModel>
#include <QTabBar>
#include <QDateEdit>
#include <QDialog>
#include <QFormLayout>
#include <QMessageBox>
#include <QComboBox>

namespace Presentation {

class MealDialog : public QDialog {
public:
    QLineEdit* nameEdit;
    QLineEdit* descEdit;
    QLineEdit* priceEdit;
    QLineEdit* calEdit;

    MealDialog(QWidget* parent = nullptr) : QDialog(parent) {
        setWindowTitle("Meal Details");
        resize(350, 200);
        auto layout = new QFormLayout(this);
        nameEdit = new QLineEdit(this);
        descEdit = new QLineEdit(this);
        priceEdit = new QLineEdit(this);
        calEdit = new QLineEdit(this);
        
        layout->addRow("Name:", nameEdit);
        layout->addRow("Description:", descEdit);
        layout->addRow("Price ($):", priceEdit);
        layout->addRow("Calories (kcal):", calEdit);
        
        auto btnLayout = new QHBoxLayout();
        auto saveBtn = new QPushButton("Save", this);
        saveBtn->setProperty("class", "btn-primary");
        auto cancelBtn = new QPushButton("Cancel", this);
        cancelBtn->setProperty("class", "btn-danger");
        
        btnLayout->addStretch();
        btnLayout->addWidget(saveBtn);
        btnLayout->addWidget(cancelBtn);
        layout->addRow(btnLayout);
        
        connect(saveBtn, &QPushButton::clicked, this, &MealDialog::onSave);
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
        
        bool ok;
        double price = priceEdit->text().toDouble(&ok);
        if (!ok || price < 0) { setError(priceEdit, true); isValid = false; }
        else { setError(priceEdit, false); }
        
        int cal = calEdit->text().toInt(&ok);
        if (!ok || cal < 0) { setError(calEdit, true); isValid = false; }
        else { setError(calEdit, false); }
        
        if (isValid) accept();
    }
};

RestaurantManagementWindow::RestaurantManagementWindow(Application::RestaurantService* rs, QWidget* parent)
    : QWidget(parent), restaurantService(rs) {
    auto layout = new QVBoxLayout(this);
    layout->setContentsMargins(40, 40, 40, 40);
    layout->setSpacing(20);

    auto headerLayout = new QHBoxLayout();
    QLabel* header = new QLabel("Restaurant Menu Management", this);
    header->setProperty("class", "h1");
    headerLayout->addWidget(header);
    headerLayout->addStretch();
    
    QPushButton* createMenuBtn = new QPushButton("Create Menu", this);
    createMenuBtn->setProperty("class", "btn-primary");
    QPushButton* addMealBtn = new QPushButton("Add Meal", this);
    addMealBtn->setProperty("class", "btn-success");
    
    headerLayout->addWidget(createMenuBtn);
    headerLayout->addWidget(addMealBtn);
    layout->addLayout(headerLayout);

    auto filterLayout = new QHBoxLayout();
    
    dateSelector = new QDateEdit(QDate::currentDate(), this);
    dateSelector->setDisplayFormat("yyyy-MM-dd");
    dateSelector->setCalendarPopup(true);
    filterLayout->addWidget(new QLabel("Date:", this));
    filterLayout->addWidget(dateSelector);

    searchBar = new QLineEdit(this);
    searchBar->setPlaceholderText("Search meals...");
    filterLayout->addWidget(searchBar);
    layout->addLayout(filterLayout);

    tabFilter = new QTabBar(this);
    tabFilter->addTab("Breakfast");
    tabFilter->addTab("Lunch");
    tabFilter->addTab("Dinner");
    tabFilter->addTab("Snack");
    layout->addWidget(tabFilter);

    mealTable = new QTableView(this);
    mealModel = new QStandardItemModel(this);
    proxyModel = new QSortFilterProxyModel(this);
    proxyModel->setSourceModel(mealModel);
    proxyModel->setFilterKeyColumn(-1);
    proxyModel->setFilterCaseSensitivity(Qt::CaseInsensitive);
    mealTable->setModel(proxyModel);
    mealTable->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    mealTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch); // Name
    mealTable->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch); // Description
    mealTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    mealTable->setSelectionMode(QAbstractItemView::SingleSelection);
    layout->addWidget(mealTable);

    noDataLabel = new QLabel("No menu created for this date/category. Click 'Create Menu' to start.", this);
    noDataLabel->setAlignment(Qt::AlignCenter);
    noDataLabel->setProperty("class", "subtitle");
    layout->addWidget(noDataLabel);

    connect(createMenuBtn, &QPushButton::clicked, this, &RestaurantManagementWindow::onCreateMenu);
    connect(addMealBtn, &QPushButton::clicked, this, &RestaurantManagementWindow::onAddMeal);
    connect(tabFilter, &QTabBar::currentChanged, this, &RestaurantManagementWindow::onTabChanged);
    connect(dateSelector, &QDateEdit::dateChanged, this, &RestaurantManagementWindow::onDateChanged);
    connect(searchBar, &QLineEdit::textChanged, proxyModel, &QSortFilterProxyModel::setFilterFixedString);

    loadMeals();
}

int RestaurantManagementWindow::getSelectedMealId() const {
    QModelIndexList selected = mealTable->selectionModel()->selectedRows();
    if (selected.isEmpty()) return -1;
    return mealModel->data(proxyModel->mapToSource(selected.first()), Qt::UserRole).toInt();
}

void RestaurantManagementWindow::loadMeals() {
    mealModel->clear();
    mealModel->setHorizontalHeaderLabels({"ID", "Name", "Description", "Price", "Calories"});
    
    std::string dateStr = dateSelector->date().toString("yyyy-MM-dd").toStdString();
    
    // We assume restaurant ID 1 is the main campus restaurant
    auto menuOpt = restaurantService->getDailyMenu(1, dateStr);
    Common::MealCategory cat = static_cast<Common::MealCategory>(tabFilter->currentIndex());
    
    if (!menuOpt || menuOpt->getMealType() != cat) {
        // Since getDailyMenu only fetches the first menu by date, let's look properly
        auto rOpt = restaurantService->findRestaurantById(1);
        Domain::Menu* matchingMenu = nullptr;
        if (rOpt) {
            auto& r = *rOpt;
            // Need a non-const copy since menus are returned by value from optional.
            // But we can just iterate the menus on the restaurant copy.
            for (auto m : r.getMenus()) {
                if (m.getDate() == dateStr && m.getMealType() == cat) {
                    menuOpt = m;
                    break;
                }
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
        auto* idItem = new QStandardItem(QString::number(m.getId()));
        idItem->setData(m.getId(), Qt::UserRole);
        row << idItem;
        row << new QStandardItem(QString::fromStdString(m.getName()));
        row << new QStandardItem(QString::fromStdString(m.getDescription()));
        row << new QStandardItem("$" + QString::number(m.getPrice(), 'f', 2));
        row << new QStandardItem(QString::number(m.getCalories()) + " kcal");
        mealModel->appendRow(row);
    }
}

void RestaurantManagementWindow::onTabChanged(int index) {
    loadMeals();
}

void RestaurantManagementWindow::onDateChanged() {
    loadMeals();
}

void RestaurantManagementWindow::onCreateMenu() {
    std::string dateStr = dateSelector->date().toString("yyyy-MM-dd").toStdString();
    Common::MealCategory cat = static_cast<Common::MealCategory>(tabFilter->currentIndex());
    
    auto rOpt = restaurantService->findRestaurantById(1);
    if (!rOpt) return;
    auto& r = *rOpt;
    
    // Check if menu already exists
    for (const auto& m : r.getMenus()) {
        if (m.getDate() == dateStr && m.getMealType() == cat) {
            QMessageBox::warning(this, "Menu Exists", "A menu for this date and category already exists.");
            return;
        }
    }
    
    // ID doesn't matter for menus here since they aren't uniquely keyed entities but part of Restaurant aggregate.
    // We just pass a dummy 0 and let Restaurant repository handle it if it cares.
    Domain::Menu newMenu(0, dateStr, cat);
    auto result = restaurantService->createMenu(newMenu, 1);
    
    if (result.ok) {
        ToastNotification::show(this->window(), "Menu created successfully.");
        loadMeals();
    } else {
        QMessageBox::warning(this, "Error", QString::fromStdString(result.error));
    }
}

void RestaurantManagementWindow::onAddMeal() {
    std::string dateStr = dateSelector->date().toString("yyyy-MM-dd").toStdString();
    Common::MealCategory cat = static_cast<Common::MealCategory>(tabFilter->currentIndex());
    
    auto rOpt = restaurantService->findRestaurantById(1);
    if (!rOpt) return;
    auto& r = *rOpt;
    
    bool menuExists = false;
    for (auto& m : r.getMenus()) {
        if (m.getDate() == dateStr && m.getMealType() == cat) {
            menuExists = true;
            break;
        }
    }
    
    if (!menuExists) {
        QMessageBox::warning(this, "No Menu", "Please create a menu for this date and category first.");
        return;
    }
    
    MealDialog dialog(this);
    if (dialog.exec() == QDialog::Accepted) {
        Domain::Meal newMeal(
            -1, // ID auto-assigned in service
            dialog.nameEdit->text().trimmed().toStdString(),
            dialog.descEdit->text().trimmed().toStdString(),
            dialog.priceEdit->text().toDouble(),
            dialog.calEdit->text().toInt(),
            cat
        );
        
        auto result = restaurantService->addMealToMenu(newMeal, 1, dateStr, cat);
        if (result.ok) {
            ToastNotification::show(this->window(), "Meal added to menu successfully.");
            loadMeals();
        } else {
            QMessageBox::warning(this, "Error", QString::fromStdString(result.error));
        }
    }
}

} // namespace Presentation
