#include "ReplayBuffer.h"
#include "logging/Logger.h"
#include "settings/SettingsManager.h"
#include <QDateTime>
#include <QDir>
#include <filesystem>
#include <fstream>

namespace ChetReplay {

ReplayBuffer::ReplayBuffer()
{
    switch (SettingsManager::instance().replayDuration()) {
    case SettingsManager::ReplayDuration::Min5: setDurationMinutes(5); break;
    case SettingsManager::ReplayDuration::Min10: setDurationMinutes(10); break;
    case SettingsManager::ReplayDuration::Min20: setDurationMinutes(20); break;
    case SettingsManager::ReplayDuration::Min30: setDurationMinutes(30); break;
    }
}

void ReplayBuffer::appendFrame(const QByteArray &frame)
{
    frames_.push_back(frame);
    while (frames_.size() > frameLimit()) {
        frames_.pop_front();
    }
}

void ReplayBuffer::saveCurrentSegment()
{
    const auto folder = outputFolder();
    QDir().mkpath(folder);
    const auto fileName = folder + "/replay_" + QDateTime::currentDateTimeUtc().toString("yyyyMMdd_HHmmss") + ".bin";
    try {
        std::ofstream file(fileName.toStdString(), std::ios::binary | std::ios::trunc);
        for (const auto &frame : frames_) {
            file.write(frame.constData(), frame.size());
        }
        if (Logger::instance()) Logger::instance()->info("Saved replay segment: {}", fileName.toStdString());
    } catch (const std::exception &ex) {
        if (Logger::instance()) Logger::instance()->error("ReplayBuffer save failed: {}", ex.what());
    }
}

void ReplayBuffer::setDurationMinutes(int minutes)
{
    durationMinutes_ = std::clamp(minutes, 5, 30);
}

size_t ReplayBuffer::frameLimit() const
{
    return static_cast<size_t>(durationMinutes_) * 60 * 2;
}

QString ReplayBuffer::outputFolder() const
{
    const auto savePath = SettingsManager::instance().savePath();
    return savePath + "/ReplayBuffer";
}

} // namespace ChetReplay
