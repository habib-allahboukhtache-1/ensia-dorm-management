#pragma once
#include <QLabel>
#include <QString>

namespace Presentation {
    class StatusBadge : public QLabel {
        Q_OBJECT
    public:
        explicit StatusBadge(const QString& text, const QString& color, QWidget* parent = nullptr);
    };
}
