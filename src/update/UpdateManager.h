#pragma once

#include <QString>

namespace ChetReplay {

class UpdateManager
{
public:
    UpdateManager();
    bool checkForUpdates();
    QString lastVersion() const;

private:
    QString lastVersion_;
};

} // namespace ChetReplay
