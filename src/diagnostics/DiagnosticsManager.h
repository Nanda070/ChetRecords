#pragma once

#include <QString>

namespace ChetReplay {

class DiagnosticsManager
{
public:
    DiagnosticsManager();
    QString currentStatus() const;
    void captureError(const QString &message);

private:
    QString status_;
};

} // namespace ChetReplay
