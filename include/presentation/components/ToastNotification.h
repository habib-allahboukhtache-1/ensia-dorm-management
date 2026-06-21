#pragma once
#include <QWidget>
#include <QString>
#include <QLabel>

namespace Presentation {
    class ToastNotification : public QWidget {
        Q_OBJECT
    public:
        static void show(QWidget* parent, const QString& message);
    private:
        explicit ToastNotification(QWidget* parent, const QString& message);
    };
}
