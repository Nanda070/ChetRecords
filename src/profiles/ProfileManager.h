#pragma once

#include <QString>
#include <QVector>

namespace ChetReplay {

class ProfileManager
{
public:
    ProfileManager();
    QVector<QString> availableProfiles() const;
    void addProfile(const QString &name);

private:
    QVector<QString> profiles_;
};

} // namespace ChetReplay
