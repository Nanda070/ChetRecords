#include "SettingsManager.h"
#include "logging/Logger.h"
#include <nlohmann/json.hpp>
#include <QStandardPaths>
#include <QDir>
#include <filesystem>
#include <fstream>

using json = nlohmann::json;

namespace ChetReplay {

SettingsManager &SettingsManager::instance()
{
    static SettingsManager instance;
    return instance;
}

SettingsManager::SettingsManager()
{
    savePath_ = QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation) + "/ChetReplay/Recordings";
    screenshotPath_ = QStandardPaths::writableLocation(QStandardPaths::PicturesLocation) + "/ChetReplay/Screenshots";
}

QString SettingsManager::configFilePath() const
{
    const auto configDir = QStandardPaths::writableLocation(QStandardPaths::AppConfigLocation);
    QDir().mkpath(configDir);
    return configDir + "/settings.json";
}

void SettingsManager::load()
{
    const auto path = configFilePath().toStdString();
    try {
        if (!std::filesystem::exists(path)) {
            save();
            return;
        }
        std::ifstream file(path);
        if (!file.is_open()) {
            return;
        }
        json data;
        file >> data;
        if (data.contains("quality")) {
            auto value = data["quality"].get<std::string>();
            if (value == "480") quality_ = Quality::P480;
            else if (value == "720") quality_ = Quality::P720;
            else quality_ = Quality::P1080;
        }
        if (data.contains("replayDuration")) {
            int value = data["replayDuration"].get<int>();
            switch (value) {
            case 5: replayDuration_ = ReplayDuration::Min5; break;
            case 10: replayDuration_ = ReplayDuration::Min10; break;
            case 20: replayDuration_ = ReplayDuration::Min20; break;
            case 30: replayDuration_ = ReplayDuration::Min30; break;
            default: replayDuration_ = ReplayDuration::Min10; break;
            }
        }
        if (data.contains("savePath")) savePath_ = QString::fromStdString(data["savePath"].get<std::string>());
        if (data.contains("screenshotPath")) screenshotPath_ = QString::fromStdString(data["screenshotPath"].get<std::string>());
        if (data.contains("autoUpdate")) autoUpdate_ = data["autoUpdate"].get<bool>();
        if (data.contains("overlayEnabled")) overlayEnabled_ = data["overlayEnabled"].get<bool>();
    } catch (const std::exception &ex) {
        if (Logger::instance()) Logger::instance()->error("Failed to load settings: {}", ex.what());
    }
}

void SettingsManager::save()
{
    const auto path = configFilePath().toStdString();
    try {
        json data;
        data["quality"] = quality_ == Quality::P480 ? "480" : quality_ == Quality::P720 ? "720" : "1080";
        int duration = 10;
        switch (replayDuration_) {
        case ReplayDuration::Min5: duration = 5; break;
        case ReplayDuration::Min10: duration = 10; break;
        case ReplayDuration::Min20: duration = 20; break;
        case ReplayDuration::Min30: duration = 30; break;
        }
        data["replayDuration"] = duration;
        data["savePath"] = savePath_.toStdString();
        data["screenshotPath"] = screenshotPath_.toStdString();
        data["autoUpdate"] = autoUpdate_;
        data["overlayEnabled"] = overlayEnabled_;
        std::ofstream file(path);
        file << data.dump(4);
    } catch (const std::exception &ex) {
        if (Logger::instance()) Logger::instance()->error("Failed to save settings: {}", ex.what());
    }
}

SettingsManager::Quality SettingsManager::quality() const { return quality_; }
SettingsManager::ReplayDuration SettingsManager::replayDuration() const { return replayDuration_; }
QString SettingsManager::savePath() const { return savePath_; }
QString SettingsManager::screenshotPath() const { return screenshotPath_; }
bool SettingsManager::autoUpdate() const { return autoUpdate_; }
bool SettingsManager::overlayEnabled() const { return overlayEnabled_; }

void SettingsManager::setQuality(Quality value) { quality_ = value; }
void SettingsManager::setReplayDuration(ReplayDuration value) { replayDuration_ = value; }
void SettingsManager::setSavePath(const QString &path) { savePath_ = path; }
void SettingsManager::setScreenshotPath(const QString &path) { screenshotPath_ = path; }
void SettingsManager::setAutoUpdate(bool enabled) { autoUpdate_ = enabled; }
void SettingsManager::setOverlayEnabled(bool enabled) { overlayEnabled_ = enabled; }

} // namespace ChetReplay
