# M1 Architecture

## Scope

M1 establishes the application core only. Training modes, gameplay scoring, statistics, multiple profiles, online services, and release packaging are outside this milestone.

## Component map

```text
UAimTrainerGameInstance
  └── UAimTrainerSettingsSubsystem (GameInstanceSubsystem)
        └── UAimTrainerSaveGame (active settings + serialized data)

AAimTrainerGameModeBase
  └── AAimTrainerPlayerController
        ├── UI-only input mode and applied mouse-sensitivity scale
        └── UAimTrainerMainMenuWidget (native C++ UMG)
              └── reads/updates UAimTrainerSettingsSubsystem
```

## Responsibilities

| Component | Responsibility |
|---|---|
| `UAimTrainerGameInstance` | Application-level startup/shutdown logs and the one production settings load during `Init`. |
| `UAimTrainerSettingsSubsystem` | Owns active settings, validates data, exposes changes, and performs every save/load operation. |
| `UAimTrainerSaveGame` | Defines the versioned serialized schema, defaults, ranges, and value repair. |
| `AAimTrainerGameModeBase` | Selects the menu PlayerController and prevents default pawn spawning. |
| `AAimTrainerPlayerController` | Creates the menu, selects UI-only input, blocks look/move input, and applies sensitivity to future look input. |
| `UAimTrainerMainMenuWidget` | Presents the title, unavailable Training state, Settings, save feedback, and Exit. |

## Initialization and shutdown

1. Unreal creates the GameInstance subsystem; it starts with safe defaults.
2. `UAimTrainerGameInstance::Init` loads the fixed production save slot once.
3. The configured startup map uses `AAimTrainerGameModeBase`.
4. `AAimTrainerPlayerController::BeginPlay` subscribes to settings changes, applies sensitivity, and creates the UMG menu.
5. On `EndPlay`, the controller removes its menu and delegate subscription.
6. `UAimTrainerGameInstance::Shutdown` records orderly application shutdown; the subsystem is then deinitialized by Unreal.

Settings are saved explicitly by the user. Shutdown does not silently report or perform a save.

## Design decisions

### Native UMG rather than M1 Widget Blueprints

The small M1 interface is constructed by a native `UUserWidget`. This keeps behavior and null checks in C++, avoids unnecessary assets, and still uses UMG/Slate for presentation and interaction. The controller has a native fallback class if its widget-class property is cleared.

### One authoritative settings object

The subsystem holds one `UAimTrainerSaveGame` instance in memory. The UI edits that object; saving serializes that same object. The controller stores only an **applied input scale**, not another persisted settings model.

### No custom lifecycle framework

Standard `GameInstance`, GameInstance subsystem, GameMode, PlayerController, and UserWidget callbacks are sufficient for M1.

### Future training integration

Future gameplay may reuse the applied sensitivity on the PlayerController and read settings through the GameInstance subsystem. Menu look/move suppression is an M1 UI boundary, not a training-mode implementation.

## Offline operation

Runtime code uses only local engine facilities. No HTTP client, account, online subsystem, database, or cloud persistence is present. Android File Server is disabled in project configuration. Packaged offline behavior remains a separate release validation task.
