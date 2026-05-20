#pragma once

#include <QString>

namespace ChetReplay {

class GameDetectionManager
{
public:
    GameDetectionManager();
    QString detectActiveGame() const;
};

} // namespace ChetReplay
