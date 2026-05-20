#include "UpdateManager.h"
#include "logging/Logger.h"
#include <QCoreApplication>

namespace ChetReplay {

UpdateManager::UpdateManager()
    : lastVersion_(QCoreApplication::applicationVersion())
{
}

bool UpdateManager::checkForUpdates()
{
    if (Logger::instance()) Logger::instance()->info("Update check requested");
    return false;
}

QString UpdateManager::lastVersion() const
{
    return lastVersion_;
}

} // namespace ChetReplay
