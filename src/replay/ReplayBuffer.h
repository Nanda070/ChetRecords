#pragma once

#include <deque>
#include <vector>
#include <QString>

namespace ChetReplay {

class ReplayBuffer
{
public:
    ReplayBuffer();
    void appendFrame(const QByteArray &frame);
    void saveCurrentSegment();
    void setDurationMinutes(int minutes);

private:
    size_t frameLimit() const;
    QString outputFolder() const;

    std::deque<QByteArray> frames_;
    int durationMinutes_ = 10;
};

} // namespace ChetReplay
