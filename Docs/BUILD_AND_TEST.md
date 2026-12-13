# Build and Test — M1

## Verified environment

| Component | Verified value |
|---|---|
| Engine | Unreal Engine 5.9.0, changelist 61469031, `++UE5+Release-5.9` |
| Engine path | `C:/Program Files/Epic Games/UE_5.9` |
| Host OS | Windows 11 Pro x64, build 26300 |
| IDE/toolchain | Visual Studio 2022 Build Tools 17.14.37930.15 |
| MSVC | 14.44.35207 toolset; compiler 19.44.35230 |
| Windows SDK | 10.0.26100.0 |
| Target platform | Win64 Development |

The installed engine's `Build.version` and the running editor identify the same UE 5.9 release. No alternate engine version is substituted.

## Build commands

Run from `C:/AimTrainer`.

### Game target

```powershell
& 'C:\Program Files\Epic Games\UE_5.9\Engine\Build\BatchFiles\Build.bat' `
  AimTrainer Win64 Development `
  '-Project=C:\AimTrainer\AimTrainer.uproject' `
  -WaitMutex -NoHotReload
```

Final result: **Succeeded**. Output: `Binaries/Win64/AimTrainer.exe`.

### Editor target

```powershell
& 'C:\Program Files\Epic Games\UE_5.9\Engine\Build\BatchFiles\Build.bat' `
  AimTrainerEditor Win64 Development `
  '-Project=C:\AimTrainer\AimTrainer.uproject' `
  -WaitMutex -NoHotReload
```

Final result: **Succeeded**. The editor was closed normally before this non-hot-reload build.

The editor build emits an engine/plugin warning that `Fab` does not declare `ToolsetRegistry` while `FabToolset` depends on it. This warning is outside the AimTrainer module and did not prevent compilation. Non-Win64 SDK validation messages are unrelated to the Windows target.

## Automation tests

Tests are in `Source/AimTrainer/Tests/AimTrainerCoreTests.cpp` and run against real `USaveGame` files in unique temporary slots.

```powershell
& 'C:\Program Files\Epic Games\UE_5.9\Engine\Binaries\Win64\UnrealEditor-Cmd.exe' `
  'C:\AimTrainer\AimTrainer.uproject' `
  '-ExecCmds=Automation RunTests AimTrainer.Core' `
  '-TestExit=Automation Test Queue Empty' `
  -unattended -nullrhi -nop4 -nosplash `
  '-ReportExportPath=C:\AimTrainer\Saved\AutomationReports\M1_Final' -log
```

### Final recorded result

Report: `Saved/AutomationReports/M1_Final/index.json`.

| Test | Result |
|---|---|
| `AimTrainer.Core.Settings.Defaults` | PASS |
| `AimTrainer.Core.Settings.Validation` | PASS |
| `AimTrainer.Core.Persistence.RoundTrip` | PASS |
| `AimTrainer.Core.Persistence.MissingSave` | PASS |
| `AimTrainer.Core.Persistence.InvalidData` | PASS with the intentional repair warning |
| `AimTrainer.Core.Persistence.UnsupportedVersion` | PASS |
| `AimTrainer.Core.Persistence.FailureHandling` | PASS |

**Total: 7; succeeded: 6; succeeded with warnings: 1; failed: 0.** Expected error logs in negative-path tests are explicitly registered with Unreal's expected-message framework.

An earlier run exposed invalid test-object ownership and unregistered expected errors. Those test-harness defects were corrected and the complete suite was rerun; the first result is not represented as the final result.

## Runtime verification

### PIE / UMG

- PIE loaded the production GameInstance and native UMG menu successfully.
- Slate inspection found the application title, all menu buttons, and the disabled Training button.
- Mouse activation opened Settings; keyboard Enter and Escape also exercised navigation.
- Mouse slider input set sensitivity to `2.35` and volume to `0.45` (displayed with the host locale's decimal comma).
- Save reported success and created `Saved/SaveGames/AimTrainer.SingleProfile.sav`.
- After a complete PIE stop/restart, the UI displayed the same values and `Settings loaded successfully`.
- Clicking Exit produced `PIE=false` and orderly GameInstance shutdown log entries.
- Final editor state: `/Game/Maps/MainMenu`, PIE stopped, no `LogAimTrainer` runtime errors found.

### Uncooked Development game runtime

`UnrealEditor.exe C:/AimTrainer/AimTrainer.uproject -game` also started successfully, loaded the same save, created the main menu, and later wrote orderly shutdown and `LogExit` entries. Its verification log is `Saved/Logs/GameM1.log`.

A direct launch of the uncooked `Binaries/Win64/AimTrainer.exe` was attempted separately. It exited before window creation because the cooked global shader library was absent; see `Saved/Logs/StandaloneM1.log`. This is **not** recorded as a successful standalone launch. Cooking/packaging and packaged-runtime validation are outside M1 and remain unverified.

Windows did not permit the local shell to deliver UI input to the elevated external game window. Actual UI interaction was therefore verified through Unreal's Slate MCP tools in PIE. The external game process was closed through its termination signal, and its log confirmed normal engine shutdown.

## Test limitations

- Disk-full, permission-denied, and abrupt-process-termination scenarios are not simulated.
- These tests do not measure physical input latency.
- Build and automation success does not by itself prove UI behavior, restart persistence, packaged offline operation, or Windows 10 compatibility; those require their own runtime checks.

## MCP usage in M1

Targeted MCP discovery used the `unreal` server and its gateway methods. Relevant inspected Toolsets were `AIAssistantEditor.AIAssistantToolset`, `EditorToolset.AssetToolset`, `EditorToolset.LevelToolset`, `EditorToolset.EditorAppToolset`, `Engine.LogSubsystem`, `AutomationTestToolset.AutomationTestToolset`, `BlueprintToolsets.BlueprintToolset`, and `UMGEditor.WidgetBlueprintEditorSubsystem`.

The permanent map was created through the documented `LevelToolset.CreateLevel` write operation and verified with `GetCurrentLevel` and `AssetToolset.Exists`. The editor was shut down with `ExitEditor(bDiscardUnsavedChanges=false)` before the Editor build. Local C++ compilation and command-line automation were preferred over MCP test execution.

PIE verification used `EditorAppToolset.StartPIE/StopPIE`, `WidgetFinder` queries, `WidgetExecutor` clicks/keys, and read-only Slate snapshots. `ShellToolset.RunProcess` was used once to send a termination signal to the owned external game process after local Windows process control was denied; its log confirmed orderly shutdown. Blueprint/Widget Blueprint editing tools were inspected but not needed because M1 UI is native C++ UMG.
