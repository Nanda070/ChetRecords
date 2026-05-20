#pragma once

#include <QString>

namespace ChetReplay {

class ScreenshotManager
{
public:
    ScreenshotManager();
    bool captureScreenshot();

private:
    QString makeFilename() const;
    QString folderPath() const;
};

} // namespace ChetReplay
