#include "ScreenshotManager.h"
#include "settings/SettingsManager.h"
#include "logging/Logger.h"
#include <QApplication>
#include <QDateTime>
#include <QDir>
#include <QGuiApplication>
#include <QScreen>

namespace ChetReplay {

ScreenshotManager::ScreenshotManager() = default;

QString ScreenshotManager::folderPath() const
{
    const auto path = SettingsManager::instance().screenshotPath();
    QDir().mkpath(path);
    return path;
}

QString ScreenshotManager::makeFilename() const
{
    const auto stamp = QDateTime::currentDateTimeUtc().toString("yyyyMMdd_HHmmss");
    return folderPath() + "/ChetReplay_Shot_" + stamp + ".png";
}

bool ScreenshotManager::captureScreenshot()
{
    const auto screen = QGuiApplication::primaryScreen();
    if (!screen) return false;
    const auto pixmap = screen->grabWindow(0);
    const auto target = makeFilename();
    const bool result = pixmap.save(target, "PNG");
    if (result) {
        if (Logger::instance()) Logger::instance()->info("Screenshot captured: {}", target.toStdString());
    } else {
        if (Logger::instance()) Logger::instance()->error("Screenshot failed: {}", target.toStdString());
    }
    return result;
}

} // namespace ChetReplay
