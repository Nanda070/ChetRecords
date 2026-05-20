#include "Application.h"
#include "AppController.h"
#include "logging/Logger.h"
#include "settings/SettingsManager.h"
#include "recovery/RecoveryManager.h"
#include <QApplication>

namespace ChetReplay {

Application::Application(int &argc, char **argv)
    : qtApp_(std::make_unique<QApplication>(argc, argv))
{
    Logger::initialize();
    SettingsManager::instance().load();
    RecoveryManager::instance().recoverSession();
    controller_ = std::make_unique<AppController>(qtApp_.get());
}

Application::~Application() = default;

int Application::run()
{
    return qtApp_->exec();
}

} // namespace ChetReplay
