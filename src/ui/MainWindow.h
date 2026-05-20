#pragma once

#include <QMainWindow>
#include <memory>

class QListWidget;
class QStackedWidget;

namespace ChetReplay {

class PageWidget;
class HotkeyManager;
class SettingsManager;
class ScreenshotManager;
class ReplayBuffer;
class RecordingManager;
class UpdateManager;
class DiagnosticsManager;

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void onSidebarIndexChanged(int index);
    void onScreenshotRequested();
    void onReplaySaveRequested();

private:
    void setupUi();
    void setupStyle();
    void setupHotkeys();

    QWidget *centralWidget_ = nullptr;
    QWidget *sidebar_ = nullptr;
    QWidget *contentArea_ = nullptr;
    QWidget *statusBarFrame_ = nullptr;
    QStackedWidget *stackedPages_ = nullptr;
    QListWidget *sidebarList_ = nullptr;

    std::unique_ptr<HotkeyManager> hotkeyManager_;
    std::unique_ptr<ScreenshotManager> screenshotManager_;
    std::unique_ptr<ReplayBuffer> replayBuffer_;
    std::unique_ptr<RecordingManager> recordingManager_;
    std::unique_ptr<UpdateManager> updateManager_;
    std::unique_ptr<DiagnosticsManager> diagnosticsManager_;
};

} // namespace ChetReplay
