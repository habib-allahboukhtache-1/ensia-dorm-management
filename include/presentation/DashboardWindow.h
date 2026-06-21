#pragma once
#include <QWidget>
#include <QProgressBar>
#include "application/StatisticsManager.h"
#include "presentation/components/StatCard.h"

namespace Presentation {

class DashboardWindow : public QWidget {
    Q_OBJECT
private:
    Application::StatisticsManager* statisticsManager;
    StatCard* cardStudents;
    StatCard* cardAssigned;
    StatCard* cardMenus;
    QProgressBar* occupancyBar;

public:
    explicit DashboardWindow(Application::StatisticsManager* sm, QWidget* parent = nullptr);
    void refreshStatistics();
    void showSummary();
};

} // namespace Presentation
