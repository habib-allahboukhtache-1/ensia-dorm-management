#include "presentation/components/StatCard.h"

namespace Presentation {
    StatCard::StatCard(const QString& title, const QString& value, QWidget* parent) : QWidget(parent) {
        setObjectName("Card");
        auto layout = new QVBoxLayout(this);
        layout->setContentsMargins(20, 20, 20, 20);
        
        QLabel* titleLabel = new QLabel(title, this);
        titleLabel->setProperty("class", "subtitle");
        
        valueLabel = new QLabel(value, this);
        valueLabel->setProperty("class", "stat-value");
        
        layout->addWidget(titleLabel);
        layout->addWidget(valueLabel);
        layout->addStretch();
    }
    
    void StatCard::setValue(const QString& value) {
        valueLabel->setText(value);
    }
}
