#include "presentation/components/ToastNotification.h"
#include <QTimer>
#include <QPropertyAnimation>
#include <QHBoxLayout>

namespace Presentation
{
    void ToastNotification::show(QWidget *parent, const QString &message)
    {
        auto toast = new ToastNotification(parent, message);
        // Position at bottom center-ish
        toast->setGeometry(parent->width() / 2 - 150, parent->height() - 80, 300, 50);
        toast->setVisible(true);

        QPropertyAnimation *anim = new QPropertyAnimation(toast, "windowOpacity");
        anim->setDuration(300);
        anim->setStartValue(0.0);
        anim->setEndValue(1.0);
        anim->start(QPropertyAnimation::DeleteWhenStopped);

        QTimer::singleShot(3000, toast, [toast]()
                           {
            QPropertyAnimation* fadeOut = new QPropertyAnimation(toast, "windowOpacity");
            fadeOut->setDuration(300);
            fadeOut->setStartValue(1.0);
            fadeOut->setEndValue(0.0);
            connect(fadeOut, &QPropertyAnimation::finished, toast, &QObject::deleteLater);
            fadeOut->start(QPropertyAnimation::DeleteWhenStopped); });
    }

    ToastNotification::ToastNotification(QWidget *parent, const QString &message) : QWidget(parent)
    {
        setWindowFlags(Qt::FramelessWindowHint | Qt::Tool);
        setAttribute(Qt::WA_TranslucentBackground);
        setAttribute(Qt::WA_DeleteOnClose);

        auto layout = new QHBoxLayout(this);
        layout->setContentsMargins(15, 10, 15, 10);

        QLabel *label = new QLabel(message, this);
        label->setProperty("class", "toast-label");
        label->setAlignment(Qt::AlignCenter);
        layout->addWidget(label);
    }
}
