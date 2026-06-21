#include "presentation/DashboardWindow.h"
#include "presentation/components/StatCard.h"
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QProgressBar>

namespace Presentation {

DashboardWindow::DashboardWindow(Application::StatisticsManager* sm, QWidget* parent)
    : QWidget(parent), statisticsManager(sm) {
    auto layout = new QVBoxLayout(this);
    layout->setContentsMargins(40, 40, 40, 40);
    layout->setSpacing(30);

    QLabel* header = new QLabel("Dashboard Overview", this);
    header->setProperty("class", "h1");
    layout->addWidget(header);

    auto cardsLayout = new QHBoxLayout();
    cardsLayout->setSpacing(20);
    cardStudents  = new StatCard("Total Students",   "0", this);
    cardAssigned  = new StatCard("Assigned Students", "0", this);
    cardMenus     = new StatCard("Total Menus",       "0", this);
    cardsLayout->addWidget(cardStudents);
    cardsLayout->addWidget(cardAssigned);
    cardsLayout->addWidget(cardMenus);
    layout->addLayout(cardsLayout);

    QLabel* occLabel = new QLabel("Global Occupancy Rate", this);
    occLabel->setProperty("class", "h2");
    layout->addWidget(occLabel);

    occupancyBar = new QProgressBar(this);
    layout->addWidget(occupancyBar);

    layout->addStretch();

    refreshStatistics();
}

void DashboardWindow::refreshStatistics() {
    cardStudents->setValue(QString::number(statisticsManager->getTotalStudents()));
    cardAssigned->setValue(QString::number(statisticsManager->getAssignedStudents()));
    cardMenus->setValue(QString::number(statisticsManager->getActiveMenusToday()));
    occupancyBar->setValue(static_cast<int>(statisticsManager->getGlobalOccupancyRate() * 100));
}

void DashboardWindow::showSummary() {}

} // namespace Presentation
