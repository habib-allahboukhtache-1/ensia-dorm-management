#pragma once
#include <QWidget>
#include "infrastructure/Logger.h"

namespace Presentation {

class SettingsWindow : public QWidget {
    Q_OBJECT
private:
    Infrastructure::Logger* logger;

public:
    explicit SettingsWindow(Infrastructure::Logger* l, QWidget* parent = nullptr);

public slots:
    void onSavePreferences();
    void onResetDefaults();
};

} // namespace Presentation
