#pragma once

#include <atomic>

namespace ChetReplay {

class RecordingManager
{
public:
    RecordingManager();
    bool startRecording();
    bool stopRecording();
    bool isRecording() const;

private:
    std::atomic<bool> recording_;
};

} // namespace ChetReplay
