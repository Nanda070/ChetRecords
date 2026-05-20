#include "MainWindow.h"
#include "PageWidget.h"
#include "hotkeys/HotkeyManager.h"
#include "screenshot/ScreenshotManager.h"
#include "replay/ReplayBuffer.h"
#include "recording/RecordingManager.h"
#include "update/UpdateManager.h"
#include "diagnostics/DiagnosticsManager.h"
#include "settings/SettingsManager.h"
#include <QHBoxLayout>
#include <QLabel>
#include <QListWidget>
#include <QPushButton>
#include <QStackedWidget>
#include <QVBoxLayout>

namespace ChetReplay {

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , hotkeyManager_(std::make_unique<HotkeyManager>(this))
    , screenshotManager_(std::make_unique<ScreenshotManager>())
    , replayBuffer_(std::make_unique<ReplayBuffer>())
    , recordingManager_(std::make_unique<RecordingManager>())
    , updateManager_(std::make_unique<UpdateManager>())
    , diagnosticsManager_(std::make_unique<DiagnosticsManager>())
{
    setWindowTitle("ChetReplay");
    resize(1400, 900);
    setupUi();
    setupStyle();
    setupHotkeys();
}

MainWindow::~MainWindow() = default;

void MainWindow::setupUi()
{
    centralWidget_ = new QWidget(this);
    setCentralWidget(centralWidget_);

    auto *mainLayout = new QHBoxLayout(centralWidget_);
    mainLayout->setContentsMargins(16, 16, 16, 16);
    mainLayout->setSpacing(16);

    sidebar_ = new QWidget(centralWidget_);
    sidebar_->setObjectName("sidebar");
    sidebar_->setFixedWidth(260);
    auto *sidebarLayout = new QVBoxLayout(sidebar_);
    sidebarLayout->setContentsMargins(16, 16, 16, 16);
    sidebarLayout->setSpacing(14);

    auto *logo = new QLabel("ChetReplay", sidebar_);
    logo->setObjectName("sidebarLogo");
    sidebarLayout->addWidget(logo);

    sidebarList_ = new QListWidget(sidebar_);
    sidebarList_->addItems({"Dashboard", "Replay", "Recording", "Screenshots", "Library", "Profiles", "Settings", "Updates", "Diagnostics"});
    sidebarList_->setObjectName("sidebarList");
    sidebarList_->setCurrentRow(0);
    sidebarLayout->addWidget(sidebarList_, 1);

    auto *footer = new QLabel("instant replay · capture · clips", sidebar_);
    footer->setObjectName("sidebarFooter");
    sidebarLayout->addWidget(footer);

    contentArea_ = new QWidget(centralWidget_);
    auto *contentLayout = new QVBoxLayout(contentArea_);
    contentLayout->setContentsMargins(0, 0, 0, 0);
    contentLayout->setSpacing(12);

    statusBarFrame_ = new QWidget(contentArea_);
    statusBarFrame_->setObjectName("statusBar");
    statusBarFrame_->setFixedHeight(64);
    auto *statusLayout = new QHBoxLayout(statusBarFrame_);
    statusLayout->setContentsMargins(16, 0, 16, 0);
    statusLayout->setSpacing(12);
    auto *statusLabel = new QLabel("Ready. Replay buffer active. Hotkeys loaded.", statusBarFrame_);
    statusLayout->addWidget(statusLabel);
    statusLayout->addStretch(1);
    contentLayout->addWidget(statusBarFrame_);

    stackedPages_ = new QStackedWidget(contentArea_);
    contentLayout->addWidget(stackedPages_, 1);

    auto *dashboard = new PageWidget("Dashboard", stackedPages_);
    auto *replay = new PageWidget("Replay", stackedPages_);
    auto *recording = new PageWidget("Recording", stackedPages_);
    auto *screenshots = new PageWidget("Screenshots", stackedPages_);
    auto *library = new PageWidget("Library", stackedPages_);
    auto *profiles = new PageWidget("Profiles", stackedPages_);
    auto *settings = new PageWidget("Settings", stackedPages_);
    auto *updates = new PageWidget("Updates", stackedPages_);
    auto *diagnostics = new PageWidget("Diagnostics", stackedPages_);

    stackedPages_->addWidget(dashboard);
    stackedPages_->addWidget(replay);
    stackedPages_->addWidget(recording);
    stackedPages_->addWidget(screenshots);
    stackedPages_->addWidget(library);
    stackedPages_->addWidget(profiles);
    stackedPages_->addWidget(settings);
    stackedPages_->addWidget(updates);
    stackedPages_->addWidget(diagnostics);

    auto *actionRow = new QWidget(contentArea_);
    auto *actionLayout = new QHBoxLayout(actionRow);
    actionLayout->setContentsMargins(0, 0, 0, 0);
    actionLayout->setSpacing(16);

    auto *screenshotButton = new QPushButton("Capture Screenshot", actionRow);
    auto *saveReplayButton = new QPushButton("Save Replay", actionRow);
    actionLayout->addWidget(screenshotButton);
    actionLayout->addWidget(saveReplayButton);
    actionLayout->addStretch(1);
    contentLayout->addWidget(actionRow);

    mainLayout->addWidget(sidebar_);
    mainLayout->addWidget(contentArea_, 1);

    connect(sidebarList_, &QListWidget::currentRowChanged, this, &MainWindow::onSidebarIndexChanged);
    connect(screenshotButton, &QPushButton::clicked, this, &MainWindow::onScreenshotRequested);
    connect(saveReplayButton, &QPushButton::clicked, this, &MainWindow::onReplaySaveRequested);
}

void MainWindow::setupStyle()
{
    setStyleSheet(R"(
        QMainWindow { background: #08101f; }
        QWidget#sidebar { background: rgba(10, 18, 34, 0.92); border-radius: 18px; }
        QLabel#sidebarLogo { color: #7afcff; font-size: 24px; font-weight: 800; }
        QListWidget#sidebarList { background: transparent; border: none; color: #d8e8ff; font-size: 14px; }
        QListWidget#sidebarList::item:selected { background: rgba(64, 185, 255, 0.16); color: #b8ffff; }
        QLabel#sidebarFooter { color: #6d8db3; font-size: 12px; }
        QWidget#statusBar { background: rgba(12, 24, 42, 0.88); border-radius: 18px; }
        QPushButton { background: #10315c; color: #d4efff; border-radius: 14px; min-height: 44px; padding: 0 24px; }
        QPushButton:hover { background: #1d4c89; }
    )");
}

void MainWindow::setupHotkeys()
{
    hotkeyManager_->registerHotkey(1, HotkeyManager::HotkeyAction::Screenshot);
    hotkeyManager_->registerHotkey(2, HotkeyManager::HotkeyAction::SaveReplay);
}

void MainWindow::onSidebarIndexChanged(int index)
{
    stackedPages_->setCurrentIndex(index);
}

void MainWindow::onScreenshotRequested()
{
    screenshotManager_->captureScreenshot();
}

void MainWindow::onReplaySaveRequested()
{
    replayBuffer_->saveCurrentSegment();
}

} // namespace ChetReplay
