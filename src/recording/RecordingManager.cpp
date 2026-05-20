#include "RecordingManager.h"
#include "logging/Logger.h"

namespace ChetReplay {

RecordingManager::RecordingManager()
    : recording_(false)
{
}

bool RecordingManager::startRecording()
{
    if (recording_.load()) return false;
    recording_.store(true);
    if (Logger::instance()) Logger::instance()->info("Recording started");
    return true;
}

bool RecordingManager::stopRecording()
{
    if (!recording_.load()) return false;
    recording_.store(false);
    if (Logger::instance()) Logger::instance()->info("Recording stopped");
    return true;
}

bool RecordingManager::isRecording() const
{
    return recording_.load();
}

} // namespace ChetReplay
