#include "presentation/SettingsWindow.h"
#include <QLabel>
#include <QVBoxLayout>
#include <QGroupBox>
#include <QPushButton>

namespace Presentation {

SettingsWindow::SettingsWindow(Infrastructure::Logger* l, QWidget* parent)
    : QWidget(parent), logger(l) {
    auto layout = new QVBoxLayout(this);
    layout->setContentsMargins(40, 40, 40, 40);
    layout->setSpacing(20);

    QLabel* header = new QLabel("System Settings", this);
    header->setProperty("class", "h1");
    layout->addWidget(header);

    QGroupBox* prefsBox = new QGroupBox("Preferences", this);
    auto prefsLayout = new QVBoxLayout(prefsBox);
    prefsLayout->addWidget(new QLabel("Theme: Dark Mode (Default)", this));
    prefsLayout->addWidget(new QLabel("Language: English (US)", this));
    layout->addWidget(prefsBox);

    QGroupBox* dataBox = new QGroupBox("Data Management", this);
    auto dataLayout = new QVBoxLayout(dataBox);
    dataLayout->addWidget(new QPushButton("Clear Cache", this));
    layout->addWidget(dataBox);

    layout->addStretch();
}

void SettingsWindow::onSavePreferences() {}
void SettingsWindow::onResetDefaults() {}

} // namespace Presentation
