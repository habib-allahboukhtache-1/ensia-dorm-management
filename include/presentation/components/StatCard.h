#pragma once
#include <QWidget>
#include <QString>
#include <QLabel>
#include <QVBoxLayout>

namespace Presentation {
    class StatCard : public QWidget {
        Q_OBJECT
    public:
        explicit StatCard(const QString& title, const QString& value, QWidget* parent = nullptr);
        void setValue(const QString& value);
    private:
        QLabel* valueLabel;
    };
}
