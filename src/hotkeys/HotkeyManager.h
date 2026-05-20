#pragma once

#include <QObject>
#include <QAbstractNativeEventFilter>

namespace ChetReplay {

class HotkeyManager : public QObject, public QAbstractNativeEventFilter
{
    Q_OBJECT
public:
    enum class HotkeyAction {
        Screenshot,
        SaveReplay
    };

    explicit HotkeyManager(QObject *parent = nullptr);
    ~HotkeyManager() override;

    bool registerHotkey(int id, HotkeyAction action);

protected:
    bool nativeEventFilter(const QByteArray &eventType, void *message, qintptr *result) override;
};

} // namespace ChetReplay
