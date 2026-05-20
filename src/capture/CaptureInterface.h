#pragma once

#include <QString>

namespace ChetReplay {

class CaptureInterface
{
public:
    virtual ~CaptureInterface() = default;
    virtual bool initialize() = 0;
    virtual bool captureFrame() = 0;
    virtual void shutdown() = 0;
    virtual QString backendName() const = 0;
};

} // namespace ChetReplay
