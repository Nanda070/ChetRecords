#include "RecoveryManager.h"
#include "logging/Logger.h"
#include "settings/SettingsManager.h"
#include <QStandardPaths>
#include <QFile>
#include <QDir>

namespace ChetReplay {

RecoveryManager &RecoveryManager::instance()
{
    static RecoveryManager instance;
    return instance;
}

RecoveryManager::RecoveryManager() = default;

void RecoveryManager::recoverSession()
{
    const auto path = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) + "/session.lock";
    if (QFile::exists(path)) {
        if (Logger::instance()) Logger::instance()->warn("Previous session did not exit cleanly.");
        QFile::remove(path);
    }
    QFile file(path);
    if (file.open(QIODevice::WriteOnly)) {
        file.write("active");
        file.close();
    }
}

void RecoveryManager::recordCrashMarker()
{
    const auto path = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) + "/session.lock";
    QFile file(path);
    if (file.open(QIODevice::WriteOnly)) {
        file.write("crash");
        file.close();
    }
}

} // namespace ChetReplay
