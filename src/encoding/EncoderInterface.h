#pragma once

#include <QString>
#include <QByteArray>

namespace ChetReplay {

class EncoderInterface
{
public:
    virtual ~EncoderInterface() = default;
    virtual bool initialize() = 0;
    virtual bool encode(const QByteArray &frame) = 0;
    virtual void shutdown() = 0;
    virtual QString encoderName() const = 0;
};

} // namespace ChetReplay
