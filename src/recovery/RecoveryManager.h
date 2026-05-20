#pragma once

namespace ChetReplay {

class RecoveryManager
{
public:
    static RecoveryManager &instance();
    void recoverSession();
    void recordCrashMarker();

private:
    RecoveryManager();
};

} // namespace ChetReplay
