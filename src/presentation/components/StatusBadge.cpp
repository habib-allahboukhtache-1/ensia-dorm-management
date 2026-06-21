#include "presentation/components/StatusBadge.h"

namespace Presentation {
    StatusBadge::StatusBadge(const QString& text, const QString& color, QWidget* parent) : QLabel(text, parent) {
        QString style = QString("background-color: %1; color: white; border-radius: 12px; padding: 4px 12px; font-size: 12px; font-weight: bold;").arg(color);
        setStyleSheet(style);
        setAlignment(Qt::AlignCenter);
        setFixedHeight(24);
    }
}
