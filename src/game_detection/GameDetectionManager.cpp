#include "GameDetectionManager.h"
#include <windows.h>
#include <tlhelp32.h>

namespace ChetReplay {

GameDetectionManager::GameDetectionManager() = default;

QString GameDetectionManager::detectActiveGame() const
{
    const auto snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snapshot == INVALID_HANDLE_VALUE) return QString();

    PROCESSENTRY32W entry;
    entry.dwSize = sizeof(entry);
    if (!Process32FirstW(snapshot, &entry)) {
        CloseHandle(snapshot);
        return QString();
    }

    DWORD currentPid = GetCurrentProcessId();
    do {
        if (entry.th32ProcessID == currentPid) continue;
        const QString name = QString::fromWCharArray(entry.szExeFile).toLower();
        if (name.contains("game") || name.contains("steam") || name.contains("battlenet")) {
            CloseHandle(snapshot);
            return name;
        }
    } while (Process32NextW(snapshot, &entry));

    CloseHandle(snapshot);
    return QString();
}

} // namespace ChetReplay
