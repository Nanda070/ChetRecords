#pragma once

#include <memory>

class QApplication;

namespace ChetReplay {

class AppController;

class Application
{
public:
    Application(int &argc, char **argv);
    ~Application();
    int run();

private:
    std::unique_ptr<QApplication> qtApp_;
    std::unique_ptr<AppController> controller_;
};

} // namespace ChetReplay
