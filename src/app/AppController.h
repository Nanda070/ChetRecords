#pragma once

#include <memory>

class QApplication;

namespace ChetReplay {

class MainWindow;

class AppController
{
public:
    explicit AppController(QApplication *app);
    ~AppController();

private:
    std::unique_ptr<MainWindow> window_;
};

} // namespace ChetReplay
