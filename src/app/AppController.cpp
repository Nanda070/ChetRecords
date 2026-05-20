#include "AppController.h"
#include "ui/MainWindow.h"
#include <QApplication>

namespace ChetReplay {

AppController::AppController(QApplication *app)
{
    window_ = std::make_unique<MainWindow>();
    window_->show();
}

AppController::~AppController() = default;

} // namespace ChetReplay
