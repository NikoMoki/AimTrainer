# Aim Trainer

Offline Windows aim-training application built with **Unreal Engine 5.9**, primarily in C++.

## M1 — Core Foundation

The current milestone provides:

- A valid Win64 C++ project and permanent `/Game/Maps/MainMenu` startup map.
- Predictable `GameInstance` startup/shutdown and settings initialization.
- A native C++ UMG main menu with Settings and Exit actions.
- A disabled Training entry point; **no training modes are implemented in M1**.
- Mouse/keyboard UI interaction and UI-only input while menus are active.
- Persisted mouse sensitivity and a master-volume placeholder.
- Single-profile, versioned `USaveGame` persistence.
- Seven automated settings/persistence tests, all passing in the final recorded run.
- Verified PIE menu navigation, mouse/keyboard interaction, save/restart restoration, and Exit/shutdown.

Master volume is saved and restored, but audio routing is intentionally deferred until the project has an audio mix/sound-class configuration.

## Requirements

- Unreal Engine **5.9 Release** (`5.9.0-61469031+++UE5+Release-5.9`).
- Windows 10/11 x64. The verified development host uses Windows 11 x64.
- Visual Studio 2022 C++ Build Tools and a supported Windows SDK.
- No SQLite, external database, online service, or additional runtime dependency is used.

## Open and run

1. Open `AimTrainer.uproject` with Unreal Engine 5.9.
2. Build the `AimTrainerEditor` Win64 Development target when C++ files change.
3. Open `Content/Maps/MainMenu.umap` if it is not opened automatically.
4. Start PIE, or build and run the `AimTrainer` Win64 Development game target.

### Menu controls

- Mouse: use buttons and sliders directly.
- Keyboard: use focus navigation and the standard focused-widget activation keys.
- `Escape`: return from Settings to the main menu.
- **Save settings** is required to persist slider changes.
- **Exit** requests normal application shutdown.

## Documentation

- [Architecture](Docs/ARCHITECTURE.md)
- [Core systems](Docs/CORE_SYSTEMS.md)
- [Save system](Docs/SAVE_SYSTEM.md)
- [Build and test](Docs/BUILD_AND_TEST.md)
- [M1 implementation report](Docs/M1_IMPLEMENTATION_REPORT.md)
- [Approved Project Baseline v0.1](Docs/Project%20Baseline%20v0.1.md)

## Repository notes

Generated Unreal/IDE directories are excluded by `.gitignore`. Some generated files were already tracked in the initial commit; adding `.gitignore` does not untrack or delete them. No remote publication is part of M1.
