# GitHub Publication Preflight Report

**Date/time:** 2026-12-13T12:37:24.067+01:00  
**Project:** Aim Trainer  
**Repository:** `https://github.com/NikoMoki/AimTrainer`  
**Final status:** **BLOCKED — additional potential credential found in old Git history**

No Git reinitialization, staging, commit, push, remote modification, or publication was performed.

## 1. Original issue and authorized remediation

The initial preflight found a non-empty `SecurityToken` in `Config/DefaultEngine.ini`, line 229.

The owner authorized clearing only that value. The remediation was performed without including the old value in this report or the remediation command output.

Result:

```ini
bEnablePlugin=False
bAllowNetworkConnection=False
SecurityToken=
```

### Remediation verification

| Check | Result |
|---|---|
| Exact parameter location | One `SecurityToken` line at line 229 |
| Previous value length | 32 characters; value intentionally omitted |
| Current value | Empty |
| `bEnablePlugin=False` | Preserved |
| `bAllowNetworkConnection=False` | Preserved |
| Other lines changed | 0 |
| Line count | 240, unchanged |
| CRLF count | 239 before and after |
| Bare LF count after edit | 0 |
| UTF-8 BOM | Absent before and after |
| File readability after edit | Valid UTF-8 |
| Git status entries changed by remediation | 0; `DefaultEngine.ini` was already modified |

Before/after SHA-256 values for the remediated file:

```text
Before: D24065BBA1EE071CCEA404091981BFB8DE4DD554E4F10C68E278589F6960F76E
After:  A3FD0EB0F3024C8BEC37415C4821FFAC6E631E7ECFACBCC50A8B92F3C7072E23
```

The hashes identify file versions without revealing the removed credential.

## 2. Empty-token format verification

Unreal Engine 5.9 source was inspected locally:

- `AndroidFileServerRuntimeSettings.h` describes `SecurityToken` as optional and explicitly says **“leave empty to disable”**.
- `AndroidFileServerRuntimeSettings.cpp` auto-generates a value only for the special `[AUTO]` sentinel, not for an empty value.

Therefore the empty setting is consistent with the plugin's documented format. Android File Server and its network connection also remain disabled. No editor runtime test was run because this task permits only configuration remediation, read-only checks, and this report.

If the removed token was a real active credential, its validity cannot be determined from local inspection. The owner should revoke or rotate it through the appropriate service. No external revocation request was attempted.

## 3. Full working-tree security audit

The audit was not limited to the previous 39 files. It covered every current Source/Config/Content/Docs file plus relevant root candidates and four generated solution files.

### Checks

- API keys and access tokens.
- Passwords and non-empty credential assignments.
- Private keys.
- GitHub/AWS credential formats.
- Bearer credentials.
- Credentials embedded in URLs.
- Connection-string credentials.
- Cloud database/service URIs.
- Potentially sensitive local configuration data.

### Results

| Scope | Files | Result |
|---|---:|---|
| Existing files scanned before this report | 39 | **0 security findings** |
| Intended publication candidates within those files | 35 | **0 security findings** |
| Final scope including this report and excluded solution files | 40 | **0 security findings in current file contents** |

`opencode.json` was reviewed and contains local development/MCP configuration without an authentication secret. It is included in the candidate inventory so that no unclear root file is silently ignored or automatically published.

## 4. Old Git history security audit

### Scope

- All commits reachable from `--all`: **1 commit**.
- Commit: `a3cd241f58a25367c2b6e5438b23c696787afcf9`.
- `Saved/SaveGames` has no history entries.

### Findings

#### Previously known token

The old `Config/DefaultEngine.ini` in that commit contains the previously identified non-empty `SecurityToken`. Its value is not reproduced here.

#### New independent blocker

Two tracked historical logs contain an `AUTH_PASSWORD` parameter with a non-empty 32-character value:

```text
Saved/Logs/AimTrainer.log
Saved/Logs/AimTrainer-backup-2026.12.12-14.58.52.log
```

The value appears in logged command-line data and is not the `unused` placeholder. The value itself was inspected only through metadata and is intentionally omitted.

This is a separate potential credential, not the already remediated `SecurityToken`. Its presence makes the final preflight **BLOCKED**. If it represents a real credential, the owner should review and revoke/rotate it as appropriate. No external service was contacted.

#### Reviewed keyword matches that were not additional secrets

- `ApiKey`, `OAuthClientId`, and `OAuthScope` fields in the historical editor MCP settings have empty values.
- Generated Visual Studio XML keyword matches are file/include entries rather than identified credential assignments.
- `AUTH_LOGIN=unused` is a placeholder, not a credential.

No historical SaveGame was found.

### History conclusion

The old history must not be published. It contains both the previously known token and the additional `AUTH_PASSWORD` finding. Any future publication requires an explicit owner decision addressing this finding and a fresh-history/ignored-generated-file approach. This task did not alter or delete that history.

## 5. Local repository preflight

| Check | Result |
|---|---|
| Working directory | `C:/AimTrainer` |
| `.git` | Present; not removed |
| HEAD | `a3cd241f58a25367c2b6e5438b23c696787afcf9`; unchanged |
| Branch | `main` |
| Status before this report | 81 paths: 58 modified, 3 deleted, 20 untracked |
| Status after this report | 82 paths: 58 modified, 3 deleted, 21 untracked |
| Source/Content/Config/Docs | Present |
| `AimTrainer.uproject` and `.gitignore` | Present |
| `Docs/M1_IMPLEMENTATION_REPORT.md` | Present |
| `Docs/M1_GIT_AUDIT.md` | Present |
| Production SaveGame tracked | No |
| Production SaveGame ignored | Yes, under `Saved/SaveGames/` |

The only status-path addition caused by this task is this preflight report. The authorized `SecurityToken` edit changed an already-modified file and did not add another status entry.

## 6. `.gitignore` verification

Verified behavior:

- `Binaries/`, `DerivedDataCache/`, `Intermediate/`, `Saved/`, and `.vs/` match generated/local files.
- Local logs and production SaveGame are excluded by `Saved/`.
- `.sln` and `.slnx` solution files are excluded.
- `Source/`, `Content/`, `Config/`, `Docs/`, `AimTrainer.uproject`, `opencode.json`, and `.gitignore` are not ignored.

The ignore rules match the actual project structure. No `.gitignore` change was needed or made.

## 7. GitHub remote verification

Read-only command:

```text
git ls-remote --heads --tags https://github.com/NikoMoki/AimTrainer.git
```

Result:

- Exit code: `0`.
- Output: empty.
- Branches/tags found through Git transport: **0**.

**Git transport therefore indicates an empty remote repository.** No remote data was overwritten and no push was attempted.

GitHub CLI is not installed, so this result was not independently confirmed through the GitHub API. This is a verification limitation, not evidence of remote content.

## 8. Candidate file inventory

These 36 paths form the reviewed candidate inventory for a future owner-approved publication. Listing them here does not stage, commit, or approve them while the preflight is blocked.

```text
.gitignore
.vsconfig
AimTrainer.uproject
README.md
opencode.json
Config/DefaultEditor.ini
Config/DefaultEngine.ini
Config/DefaultGame.ini
Config/DefaultInput.ini
Content/Maps/MainMenu.umap
Docs/ARCHITECTURE.md
Docs/BUILD_AND_TEST.md
Docs/CORE_SYSTEMS.md
Docs/M1_GIT_AUDIT.md
Docs/M1_IMPLEMENTATION_REPORT.md
Docs/Project Baseline v0.1.md
Docs/SAVE_SYSTEM.md
Docs/GITHUB_PUBLICATION_PREFLIGHT_REPORT.md
Source/AimTrainer.Target.cs
Source/AimTrainerEditor.Target.cs
Source/AimTrainer/AimTrainer.Build.cs
Source/AimTrainer/AimTrainer.cpp
Source/AimTrainer/AimTrainer.h
Source/AimTrainer/AimTrainerGameModeBase.cpp
Source/AimTrainer/AimTrainerGameModeBase.h
Source/AimTrainer/Core/AimTrainerGameInstance.cpp
Source/AimTrainer/Core/AimTrainerGameInstance.h
Source/AimTrainer/Core/AimTrainerSettingsSubsystem.cpp
Source/AimTrainer/Core/AimTrainerSettingsSubsystem.h
Source/AimTrainer/Input/AimTrainerPlayerController.cpp
Source/AimTrainer/Input/AimTrainerPlayerController.h
Source/AimTrainer/Persistence/AimTrainerSaveGame.cpp
Source/AimTrainer/Persistence/AimTrainerSaveGame.h
Source/AimTrainer/Tests/AimTrainerCoreTests.cpp
Source/AimTrainer/UI/AimTrainerMainMenuWidget.cpp
Source/AimTrainer/UI/AimTrainerMainMenuWidget.h
```

## 9. Excluded categories

The following are not publication candidates:

- `Binaries/`.
- `DerivedDataCache/`.
- `Intermediate/`.
- `Saved/`, including local logs and production SaveGame.
- `.vs/` and IDE state.
- `AimTrainer.sln`, `AimTrainer.slnx`, `Automation_AimTrainer.sln`, and `Automation_AimTrainer.slnx` as generated solutions covered by ignore rules.
- Old Git history and all credentials contained only in historical/generated data.
- Temporary build outputs, cache data, automation reports, and local user data.

No generated files were physically deleted.

## 10. Limitations and warnings

1. **Blocker:** historical `AUTH_PASSWORD` with a non-empty value requires owner review before any publication.
2. The old history also contains the previously known `SecurityToken`; it must not be pushed.
3. Credential validity was not tested externally. Revocation/rotation is recommended if either value is real and active.
4. GitHub CLI is unavailable; remote emptiness is established only through successful read-only Git transport.
5. Empty-token behavior was verified from UE 5.9 source documentation, not by launching the editor.
6. No build, tests, Unreal Editor operation, remote write, or credential revocation was performed.
7. Read-only audit-script compatibility/quoting errors encountered during inspection were rerun with corrections and did not modify project files or represent additional security findings.

## 11. Final preflight status

### Completed

- Authorized `SecurityToken` remediation succeeded exactly as scoped.
- Android File Server remains disabled.
- Current candidate contents contain no detected secrets.
- Git history was scanned and its findings classified.
- `.gitignore`, local structure, SaveGame isolation, candidate inventory, and remote refs were checked.

### Blocked

**Publication preflight is BLOCKED by the additional historical `AUTH_PASSWORD` finding.**

The next step requires an explicit owner decision addressing the historical credential and approving the subsequent repository strategy. No Git reinitialization or publication should begin from this report alone.
