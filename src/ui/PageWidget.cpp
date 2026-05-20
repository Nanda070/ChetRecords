#include "PageWidget.h"
#include <QLabel>
#include <QVBoxLayout>

namespace ChetReplay {

PageWidget::PageWidget(const QString &title, QWidget *parent)
    : QFrame(parent)
{
    setObjectName("pageWidget");
    setFrameShape(QFrame::NoFrame);
    setStyleSheet("#pageWidget { background: rgba(10, 14, 26, 0.92); border-radius: 16px; }");

    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(24, 24, 24, 24);
    layout->setSpacing(12);

    auto *titleLabel = new QLabel(title, this);
    titleLabel->setObjectName("pageTitle");
    titleLabel->setStyleSheet("QLabel#pageTitle { color: #66f0ff; font-size: 22px; font-weight: 700; }");
    layout->addWidget(titleLabel);
    layout->addStretch(1);
}

} // namespace ChetReplay
