#include "ProfileManager.h"

namespace ChetReplay {

ProfileManager::ProfileManager()
    : profiles_{"Default", "Streamer", "LowLatency"}
{
}

QVector<QString> ProfileManager::availableProfiles() const
{
    return profiles_;
}

void ProfileManager::addProfile(const QString &name)
{
    if (!profiles_.contains(name)) {
        profiles_.append(name);
    }
}

} // namespace ChetReplay
