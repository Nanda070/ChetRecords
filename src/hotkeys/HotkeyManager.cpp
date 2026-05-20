#include "HotkeyManager.h"
#include "logging/Logger.h"
#include <windows.h>
#include <QAbstractEventDispatcher>

namespace ChetReplay {

namespace {
constexpr UINT MOD_CONTROL_ALT = MOD_CONTROL | MOD_ALT;
}

HotkeyManager::HotkeyManager(QObject *parent)
    : QObject(parent)
{
    QAbstractEventDispatcher::instance()->installNativeEventFilter(this);
}

HotkeyManager::~HotkeyManager()
{
    UnregisterHotKey(nullptr, 1);
    UnregisterHotKey(nullptr, 2);
}

bool HotkeyManager::registerHotkey(int id, HotkeyAction action)
{
    UINT key = 0;
    UINT modifiers = MOD_CONTROL_ALT;
    if (action == HotkeyAction::Screenshot) {
        key = 'P';
    } else if (action == HotkeyAction::SaveReplay) {
        key = 'R';
    }
    if (RegisterHotKey(nullptr, id, modifiers, key)) {
        if (Logger::instance()) Logger::instance()->info("Registered hotkey id {}", id);
        return true;
    }
    if (Logger::instance()) Logger::instance()->error("Failed to register hotkey id {}", id);
    return false;
}

bool HotkeyManager::nativeEventFilter(const QByteArray &eventType, void *message, qintptr *result)
{
    if (eventType != "windows_generic_MSG") return false;
    auto msg = static_cast<MSG *>(message);
    if (msg->message == WM_HOTKEY) {
        const int id = static_cast<int>(msg->wParam);
        if (id == 1) {
            Logger::instance()->info("Hotkey screenshot triggered");
            QMetaObject::invokeMethod(parent(), "onScreenshotRequested", Qt::QueuedConnection);
            return true;
        }
        if (id == 2) {
            Logger::instance()->info("Hotkey save replay triggered");
            QMetaObject::invokeMethod(parent(), "onReplaySaveRequested", Qt::QueuedConnection);
            return true;
        }
    }
    return false;
}

} // namespace ChetReplay
