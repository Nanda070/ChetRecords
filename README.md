# ChetReplay

Windows instant replay and recording MVP.

## Build

1. Install Qt 6, spdlog, nlohmann_json.
2. Create build directory:
   ```powershell
   mkdir build
   cd build
   cmake ..
   cmake --build . --config Release
   ```
3. Run `ChetReplay.exe`.

## Features

- Qt6 desktop UI
- Settings persistence
- Hotkey registration
- Replay buffer skeleton
- Screenshot capture
- Logging and recovery stubs
- Modular architecture for capture/encoding/recording
