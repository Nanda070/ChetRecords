#pragma once

#include <QFrame>
#include <QString>

namespace ChetReplay {

class PageWidget : public QFrame
{
    Q_OBJECT
public:
    explicit PageWidget(const QString &title, QWidget *parent = nullptr);
};

} // namespace ChetReplay
