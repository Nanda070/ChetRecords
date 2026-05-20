#pragma once

#include <QString>
#include <QMap>

namespace ChetReplay {

class SettingsManager
{
public:
    static SettingsManager &instance();
    void load();
    void save();

    enum class Quality { P480, P720, P1080 };
    enum class ReplayDuration { Min5, Min10, Min20, Min30 };

    Quality quality() const;
    ReplayDuration replayDuration() const;
    QString savePath() const;
    QString screenshotPath() const;
    bool autoUpdate() const;
    bool overlayEnabled() const;

    void setQuality(Quality value);
    void setReplayDuration(ReplayDuration value);
    void setSavePath(const QString &path);
    void setScreenshotPath(const QString &path);
    void setAutoUpdate(bool enabled);
    void setOverlayEnabled(bool enabled);

private:
    SettingsManager();
    QString configFilePath() const;

    Quality quality_ = Quality::P1080;
    ReplayDuration replayDuration_ = ReplayDuration::Min10;
    QString savePath_;
    QString screenshotPath_;
    bool autoUpdate_ = true;
    bool overlayEnabled_ = true;
};

} // namespace ChetReplay
