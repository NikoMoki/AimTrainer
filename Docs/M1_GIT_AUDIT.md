# M1 Git Audit

**Audit date:** 2026-12-13  
**Repository:** `C:/AimTrainer`  
**Branch:** `main`  
**HEAD:** `a3cd241f58a25367c2b6e5438b23c696787afcf9` (`first commit`)

## 1. Audit boundaries

This was a read-only audit except for creating this requested report.

No build, automation test, editor, MCP, commit, push, fetch, staging, restore, reset, clean, merge, or file-repair operation was performed. No existing project file was edited.

Commands were limited to Git inspection, file reads, hashes, byte-level validation, and `git check-ignore`.

## 2. Status reconciliation

### Counts

| Point in time | Modified | Deleted | Untracked | Total |
|---|---:|---:|---:|---:|
| Immediately before M1 | 1 (`Saved/Logs/AimTrainer.log`) | 0 | 0 visible | 1 modified tracked path |
| M1 final report | 57 | 1 | 19 | **77** |
| Start of this audit, before this report | 58 | 3 | 19 | **80** |
| Effect of creating this audit report | 0 | 0 | +1 | **80 → 81** |

All original 77 paths are still present in Git status with their previous M/D/?? classification. There are no missing or duplicate paths among those 77.

The three additional paths appeared after the M1 final status:

```text
M  Saved/AutoScreenshot.png
D  Saved/Logs/AutoSDKInfo-backup-2026.12.12-14.44.54.json
D  Saved/Logs/AutoSDKInfo-backup-2026.12.12-14.44.54.txt
```

### Exclusive ownership classification at audit start

This table assigns each of the 80 paths to one primary category. Subsequent sections list every path.

| Primary category | Paths |
|---|---:|
| M1 authored changes | 29 |
| Pre-existing change, also Unreal-generated (`Saved/Logs/AimTrainer.log`) | 1 |
| Other M1 generated modifications | 46 |
| Original M1 generated deletion (asset-registry cache) | 1 |
| New post-M1 generated status entries | 3 |
| Uncertain ownership | 0 |
| **Total** | **80** |

Across all categories, 51 paths are Unreal-generated: the original 48 plus the three new post-M1 entries. Three of the 51 are currently deleted.

## 3. M1 authored changes — 29 paths

All 29 expected authored paths are present and retain their expected status. No additional source/configuration changes were found.

### Modified authored files — 10

```text
M  Config/DefaultEngine.ini
M  Config/DefaultGame.ini
M  Config/DefaultInput.ini
M  Source/AimTrainer.Target.cs
M  Source/AimTrainerEditor.Target.cs
M  Source/AimTrainer/AimTrainer.Build.cs
M  Source/AimTrainer/AimTrainer.cpp
M  Source/AimTrainer/AimTrainer.h
M  Source/AimTrainer/AimTrainerGameModeBase.cpp
M  Source/AimTrainer/AimTrainerGameModeBase.h
```

### New authored files — 19

```text
?? .gitignore
?? Content/Maps/MainMenu.umap
?? Docs/ARCHITECTURE.md
?? Docs/BUILD_AND_TEST.md
?? Docs/CORE_SYSTEMS.md
?? Docs/M1_IMPLEMENTATION_REPORT.md
?? Docs/SAVE_SYSTEM.md
?? README.md
?? Source/AimTrainer/Core/AimTrainerGameInstance.cpp
?? Source/AimTrainer/Core/AimTrainerGameInstance.h
?? Source/AimTrainer/Core/AimTrainerSettingsSubsystem.cpp
?? Source/AimTrainer/Core/AimTrainerSettingsSubsystem.h
?? Source/AimTrainer/Input/AimTrainerPlayerController.cpp
?? Source/AimTrainer/Input/AimTrainerPlayerController.h
?? Source/AimTrainer/Persistence/AimTrainerSaveGame.cpp
?? Source/AimTrainer/Persistence/AimTrainerSaveGame.h
?? Source/AimTrainer/Tests/AimTrainerCoreTests.cpp
?? Source/AimTrainer/UI/AimTrainerMainMenuWidget.cpp
?? Source/AimTrainer/UI/AimTrainerMainMenuWidget.h
```

### Authored-file integrity

- All 28 authored text files were read successfully as strict UTF-8 and contain no NUL bytes.
- `git diff --check -- Source Config` returned no errors.
- `Content/Maps/MainMenu.umap` has length 8431 bytes and valid Unreal package magic `C1 83 2A 9E`.
- `AimTrainer.uproject`, `.vsconfig`, and `opencode.json` parse as valid JSON and have no Git status modification.
- `Docs/Project Baseline v0.1.md` has no Git status modification.
- No unexpected deletion or corruption of M1 source/documentation was found.

## 4. Pre-existing change — 1 path

```text
M  Saved/Logs/AimTrainer.log
```

This was the **only modified path before M1 began**. The initial M1 inspection already recorded it as modified, with 81 inserted lines relative to HEAD.

It is also an Unreal-generated log and has subsequently received M1 and post-M1 editor output. Ownership is therefore mixed by time:

- the pre-M1 modification must not be attributed to M1;
- later Unreal writes are generated activity;
- restoring the file to HEAD would destroy the pre-existing user change as well as later logs and must not be done automatically.

## 5. Other M1 generated modifications — 46 paths

These paths were already tracked at baseline and were modified by UnrealBuildTool, UHT, the editor, or related Unreal tools. They are not hand-authored source changes.

### Binaries — 3

```text
M  Binaries/Win64/UnrealEditor-AimTrainer.dll
M  Binaries/Win64/UnrealEditor-AimTrainer.pdb
M  Binaries/Win64/UnrealEditor.uclasses
```

### Intermediate build/cache files — 39

```text
M  Intermediate/Build/BuildRules/AimTrainerModuleRules.dll
M  Intermediate/Build/BuildRules/AimTrainerModuleRules.pdb
M  Intermediate/Build/SourceFileCache.bin
M  Intermediate/Build/Win64/ActionHistory.bin
M  Intermediate/Build/Win64/AimTrainerEditor/AimTrainerEditor.uhtmanifest
M  Intermediate/Build/Win64/AimTrainerEditor/AimTrainerEditor.uhttimestamps
M  Intermediate/Build/Win64/UnrealEditor/Inc/AimTrainer/UHT/AimTrainer.classes.json
M  Intermediate/Build/Win64/UnrealEditor/Inc/AimTrainer/UHT/AimTrainer.init.gen.cpp
M  Intermediate/Build/Win64/UnrealEditor/Inc/AimTrainer/UHT/AimTrainerGameModeBase.gen.cpp
M  Intermediate/Build/Win64/UnrealEditor/Inc/AimTrainer/UHT/AimTrainerGameModeBase.generated.h
M  Intermediate/Build/Win64/x64/AimTrainerEditor/ActionHistory.bin
M  Intermediate/Build/Win64/x64/AimTrainerEditor/Development/FileHashCache.bin
M  Intermediate/Build/Win64/x64/AimTrainerEditor/Development/Makefile.bin
M  Intermediate/Build/Win64/x64/UnrealEditor/ActionHistory.bin
M  Intermediate/Build/Win64/x64/UnrealEditor/Development/AimTrainer/AimTrainer.Shared.rsp
M  Intermediate/Build/Win64/x64/UnrealEditor/Development/AimTrainer/AimTrainer.cpp.dep.json
M  Intermediate/Build/Win64/x64/UnrealEditor/Development/AimTrainer/AimTrainer.cpp.obj
M  Intermediate/Build/Win64/x64/UnrealEditor/Development/AimTrainer/AimTrainer.cpp.obj.rsp
M  Intermediate/Build/Win64/x64/UnrealEditor/Development/AimTrainer/AimTrainerGameModeBase.cpp.dep.json
M  Intermediate/Build/Win64/x64/UnrealEditor/Development/AimTrainer/AimTrainerGameModeBase.cpp.obj
M  Intermediate/Build/Win64/x64/UnrealEditor/Development/AimTrainer/AimTrainerGameModeBase.cpp.obj.rsp
M  Intermediate/Build/Win64/x64/UnrealEditor/Development/AimTrainer/Default.rc2.res
M  Intermediate/Build/Win64/x64/UnrealEditor/Development/AimTrainer/Default.rc2.res.rsp
M  Intermediate/Build/Win64/x64/UnrealEditor/Development/AimTrainer/Definitions.AimTrainer.h
M  Intermediate/Build/Win64/x64/UnrealEditor/Development/AimTrainer/LiveCodingInfo.json
M  Intermediate/Build/Win64/x64/UnrealEditor/Development/AimTrainer/Module.AimTrainer.gen.cpp
M  Intermediate/Build/Win64/x64/UnrealEditor/Development/AimTrainer/Module.AimTrainer.gen.cpp.dep.json
M  Intermediate/Build/Win64/x64/UnrealEditor/Development/AimTrainer/Module.AimTrainer.gen.cpp.obj
M  Intermediate/Build/Win64/x64/UnrealEditor/Development/AimTrainer/Module.AimTrainer.gen.cpp.obj.rsp
M  Intermediate/Build/Win64/x64/UnrealEditor/Development/AimTrainer/PerModuleInline.gen.cpp.dep.json
M  Intermediate/Build/Win64/x64/UnrealEditor/Development/AimTrainer/PerModuleInline.gen.cpp.obj
M  Intermediate/Build/Win64/x64/UnrealEditor/Development/AimTrainer/PerModuleInline.gen.cpp.obj.rsp
M  Intermediate/Build/Win64/x64/UnrealEditor/Development/AimTrainer/UnrealEditor-AimTrainer.dll.rsp
M  Intermediate/Build/Win64/x64/UnrealEditor/Development/AimTrainer/UnrealEditor-AimTrainer.exp
M  Intermediate/Build/Win64/x64/UnrealEditor/Development/AimTrainer/UnrealEditor-AimTrainer.lib
M  Intermediate/Build/Win64/x64/UnrealEditor/Development/AimTrainer/UnrealEditor-AimTrainer.lib.rsp
M  Intermediate/Build/Win64/x64/UnrealEditor/Development/FileHashCache.bin
M  Intermediate/CachedAssetRegistry/CachedAssetRegistry_0.ref
M  Intermediate/CachedAssetRegistryDiscovery.bin
```

### Saved editor/SDK state — 4

```text
M  Saved/Config/WindowsEditor/EditorPerProjectUserSettings.ini
M  Saved/Config/WindowsEditor/GameUserSettings.ini
M  Saved/Logs/AutoSDKInfo.json
M  Saved/Logs/AutoSDKInfo.txt
```

Some of these files were written again after the M1 final report. In particular, December 13 timestamps were observed on `CachedAssetRegistryDiscovery.bin`, `EditorPerProjectUserSettings.ini`, `AutoSDKInfo.json`, and `AutoSDKInfo.txt`. They remain generated files, but their current bytes should not be assumed identical to their M1-final bytes.

## 6. Original deleted cache file — reason established

```text
D  Intermediate/CachedAssetRegistry/CachedAssetRegistry_0_4FF1430547F95813D12CF2B8CDA969E0.bin
```

The deletion is explained directly by Unreal's own log, not inferred merely from the directory name.

Evidence in `Saved/Logs/AimTrainer-backup-2026.12.12-17.54.17.log`:

1. The asset registry found one newly parsed package and declared the old cache stale.
2. It rewrote a 120.2 MiB cache covering 9084 assets.
3. It then logged:

```text
CachedAssetRegistry_0_4FF1430547F95813D12CF2B8CDA969E0.bin: deleted (orphaned, unreferenced by any .ref)
CleanupOrphanedCacheFiles: 2 total binaries, 1 referenced (kept), ... 1 orphans deleted
```

The current cache is `CachedAssetRegistry_0_CC0AF6A344130C400779618894F2C937.bin`, with a corresponding `.ref` file. This is normal Unreal cache replacement/orphan cleanup, not deletion of an authored user asset. Restoring the stale binary would not provide a durable cleanup strategy because Unreal can invalidate it again.

## 7. New post-M1 generated entries — 3 paths

These paths were not among the original 77 and must not be silently included in the M1 authored change set.

### Modified screenshot

```text
M  Saved/AutoScreenshot.png
```

- Tracked HEAD version: 50028 bytes.
- Current version: 11039 bytes.
- Current timestamp is after the M1 final report.
- Classification: Unreal-generated screenshot/state, not authored documentation or source.

### Deleted SDK-log backup pair

```text
D  Saved/Logs/AutoSDKInfo-backup-2026.12.12-14.44.54.json
D  Saved/Logs/AutoSDKInfo-backup-2026.12.12-14.44.54.txt
```

Evidence supporting generated log rotation:

- Both files are tracked blobs at HEAD and are now absent from the working tree.
- Five newer `AutoSDKInfo-backup` JSON/TXT pairs exist locally with timestamps `14.44.55` through `14.44.59`.
- UnrealBuildTool's current log explicitly demonstrates its rotation behavior through `Deleting old log file: ...Log-backup...` entries for its own logs.

No file-specific deletion log for the `14.44.54` pair was found. Therefore the exact process invocation cannot be proven, but generated SDK-log rotation is the supported classification. These are not M1 authored deletions and are not counted as uncertain user-owned files.

## 8. Uncertain ownership

**No path requires an `uncertain ownership` category.**

Two limitations are nevertheless kept explicit:

- the exact external Unreal invocation responsible for the newest post-M1 screenshot/SDK-log changes was not established;
- no M1-final binary hash snapshot exists for every generated file, so later generated rewrites cannot be byte-compared with the M1-final state.

These limitations do not make the affected paths authored user files.

## 9. `.gitignore` versus actual project structure

The actual root contains `.vs`, `Binaries`, `DerivedDataCache`, `Intermediate`, `Saved`, `Source`, `Content`, `Config`, `Docs`, `.sln/.slnx`, `.vsconfig`, `.uproject`, and `opencode.json`.

| Path / structure | Result |
|---|---|
| `Binaries/Win64/AimTrainer.exe` | Ignored by `.gitignore:2:Binaries/` |
| New `Intermediate/...` output | Ignored by `.gitignore:4:Intermediate/` |
| `DerivedDataCache/...` | Ignored by `.gitignore:3:DerivedDataCache/` |
| `Saved/AutomationReports/...` | Ignored by `.gitignore:5:Saved/` |
| `Saved/SaveGames/AimTrainer.SingleProfile.sav` | Ignored by `.gitignore:5:Saved/` |
| `.vs/...` | Ignored by `.gitignore:8:.vs/` |
| `AimTrainer.sln` | Matches `*.sln` |
| `AimTrainer.slnx` | Matches `*.slnx` |
| `Source/...` | Not ignored |
| `Content/Maps/MainMenu.umap` | Not ignored |
| `Docs/...` | Not ignored |
| `Config/...` | Not ignored |
| `AimTrainer.uproject` | Not ignored |
| `opencode.json` | Not ignored |

The ignore rules match the actual generated directory layout. No additional currently existing generated root directory was found that requires a rule.

**Important:** 149 generated paths are already tracked under `.vs`, `Binaries`, `DerivedDataCache`, `Intermediate`, and `Saved`. `.gitignore` affects untracked files only; it does not hide modifications to those tracked paths and does not untrack them. Their continuing presence in Git status is expected.

`.gitignore` itself is one of the M1 untracked authored files.

## 10. Production SaveGame and automated-test isolation

### Repository state

Production file:

```text
Saved/SaveGames/AimTrainer.SingleProfile.sav
```

Verified:

- it is not returned by `git ls-files`;
- it has no Git history;
- `git status --ignored` identifies it under ignored `Saved/SaveGames/`;
- it is covered by `.gitignore:5:Saved/`;
- it is therefore **not part of the repository** unless someone explicitly force-adds it later.

The file is 2192 bytes with SHA-256:

```text
A307723518F437EB44C409CADEBF6EE7094F8B1448C833BD95120594179AFEBE
```

No `AimTrainer.Automation.*` save files remain in `Saved/SaveGames` or elsewhere in the project tree.

### Test-code inspection

Automated file-based tests construct slots as:

```text
AimTrainer.Automation.<GUID>
```

`RoundTrip`, `InvalidData`, and `UnsupportedVersion` write only those generated slots. Cleanup deletes only the generated slot held by the local test variable. `FailureHandling` uses an empty slot and does not target production. The production slot is separately fixed as `AimTrainer.SingleProfile`.

### Production-content verification

The production binary contains these UI-originated slider values:

| Field | Raw bytes | Actual float | Two-decimal display |
|---|---|---:|---:|
| `MouseSensitivity` | `F1 57 16 40` | `2.34911752` | `2.35` |
| `MasterVolume` | `7E 49 E6 3E` | `0.449779451` | `0.45` |

The automated RoundTrip uses exact constants `2.35f` and `0.45f`, whose byte patterns are respectively `66 66 16 40` and `66 66 E6 3E`. Those exact test-value patterns were not found in production data.

Together with the UI save/load log entries and slot isolation, this provides independent evidence that the production SaveGame was written by the M1 UI verification and **was not overwritten by the automated RoundTrip test**.

The numbers `2.35` and `0.45` do appear intentionally in M1 tests and verification documentation. Those are test/report constants, not a tracked production SaveGame or another persistence store.

No tests were run during this audit.

## 11. Accidental-change and corruption assessment

### No evidence found of

- unexpected M1 source/configuration edits;
- corrupted M1 text, JSON, or map files;
- modified `AimTrainer.uproject`, `opencode.json`, `.vsconfig`, or approved baseline;
- production SaveGame tracked in Git;
- leftover automated-test slots;
- manual deletion of authored files;
- uncertain user-authored files mixed into the generated list.

### Requires owner awareness, not automatic repair

- Git status has advanced from 77 to 80 because of later Unreal activity.
- Several files already modified during M1 were subsequently rewritten by Unreal.
- Three tracked generated files are now deleted.
- `Saved/Logs/AimTrainer.log` contains both pre-M1 and later changes and must not be broadly restored.

## 12. Safe cleanup recommendations — not executed

1. **Review the 29 M1 authored paths explicitly.** Stage them by name or by narrowly reviewed path groups rather than using `git add -A` or `git add .`.
2. **Keep generated cleanup separate from the M1 source commit.** This makes the implementation diff reviewable and avoids mixing cache/log churn with source work.
3. **Preserve the pre-existing log change.** Do not run a broad `git restore` over `Saved` or specifically over `Saved/Logs/AimTrainer.log`; it would erase pre-M1 user changes.
4. **Close Unreal Editor and Unreal build processes before any owner-approved cleanup.** Otherwise generated files can be modified again immediately.
5. **For long-term hygiene, consider untracking generated directories in a separate, explicitly approved change** using cached/index-only removal rather than deleting working files. Any `git rm --cached` operation must be reviewed first because it stages repository deletions and includes already modified/pre-existing tracked files.
6. **Do not use `git clean`, `reset --hard`, or broad restore commands.** They could remove the M1 untracked source/docs/map and the pre-existing modification.
7. **Do not manually restore the stale asset-registry cache as a permanent fix.** The documented orphan cleanup will recur. Untracking generated cache directories is the durable repository-hygiene option.
8. **Treat the two SDK-backup deletions and screenshot modification as generated cleanup candidates only after owner review.** No recovery is required for M1 source integrity.
9. **Keep production SaveGame local and ignored.** Back it up separately if its values matter; do not add `Saved/SaveGames` to the M1 commit.
10. **After any future approved cleanup**, re-run `git status`, review staged names before committing, and verify with `git check-ignore` that generated outputs remain untracked while Source/Content/Docs/Config stay visible.
11. **Decide explicitly whether to include this audit report** with the M1 documentation. It is a new audit-authored file, not one of the original 29 implementation paths.

## 13. Changes caused by this audit report

Creating `Docs/M1_GIT_AUDIT.md` is the only intentional filesystem change made by this audit.

Its Git effect is:

```text
?? Docs/M1_GIT_AUDIT.md
```

Therefore the pre-report total of 80 paths becomes 81: modified remains 58, deleted remains 3, and untracked increases from 19 to 20. No staged, committed, restored, deleted, or otherwise repaired files were produced by this audit.
