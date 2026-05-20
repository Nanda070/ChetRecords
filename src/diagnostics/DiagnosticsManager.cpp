#include "DiagnosticsManager.h"
#include "logging/Logger.h"

namespace ChetReplay {

DiagnosticsManager::DiagnosticsManager()
    : status_("Idle")
{
}

QString DiagnosticsManager::currentStatus() const
{
    return status_;
}

void DiagnosticsManager::captureError(const QString &message)
{
    status_ = "Error: " + message;
    if (Logger::instance()) Logger::instance()->error("Diagnostics: {}", message.toStdString());
}

} // namespace ChetReplay
