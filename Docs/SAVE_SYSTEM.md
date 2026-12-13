# USaveGame Persistence

## Technology and profile model

`USaveGame` and `UGameplayStatics` are the only persistence mechanisms. There is no SQLite, external database, JSON profile store, registry store, or competing settings repository.

M1 has exactly one production profile and no profile-management UI or API.

## Production slot

| Field | Value |
|---|---|
| Slot name | `AimTrainer.SingleProfile` |
| User index | `0` |
| SaveGame class | `/Script/AimTrainer.AimTrainerSaveGame` |
| Current data version | `1` |

The slot-explicit subsystem methods exist to isolate automated tests. Production startup and the Save button always use the fixed slot above.

## Serialized schema — version 1

| UPROPERTY | Type | Default | Valid range / behavior |
|---|---|---:|---|
| `SaveVersion` | `int32` | `1` | Must equal the current supported version. |
| `MouseSensitivity` | `float` | `1.0` | `0.1`–`5.0`; out-of-range values clamp, non-finite values reset to default. |
| `MasterVolume` | `float` | `1.0` | `0.0`–`1.0`; out-of-range values clamp, non-finite values reset to default. |

The active runtime settings object is also `UAimTrainerSaveGame`; no second data structure is persisted elsewhere.

## File location

Unreal determines the physical path through its normal SaveGame directory:

- Editor/development project runs: `C:/AimTrainer/Saved/SaveGames/AimTrainer.SingleProfile.sav`.
- Packaged Windows builds normally use the game-specific user Saved directory under `%LOCALAPPDATA%`, followed by `Saved/SaveGames/AimTrainer.SingleProfile.sav`. The exact packaged path must be verified during packaging rather than assumed for release documentation.

The M1 runtime does not require write access to engine installation directories.

## Load behavior

1. **Slot missing:** create defaults, report `DefaultsMissingSave`, return success as a safe first-run state.
2. **Unreal cannot load / wrong class:** create defaults, report `Error`, return `false`.
3. **Unsupported version:** create defaults, report `Error`, return `false`.
4. **Supported version with invalid numeric fields:** repair values in memory, report `LoadedWithRepairs`, return success with a warning. Repairs are not silently written back; the user must save.
5. **Valid data:** apply it and report `Loaded`.

No migration is invented for unknown versions. A migration must be added deliberately when a future schema version is approved.

## Save behavior

- Data is normalized and stamped with version `1`.
- `UGameplayStatics::SaveGameToSlot` performs the actual write synchronously; the settings payload is small.
- The return value is checked. `false` produces `Error` and a failure message.
- A successful UI message is shown only after Unreal reports success.

## Test data handling

Automation slots use `AimTrainer.Automation.<GUID>` and are deleted after each file-based test. Tests cover real USaveGame serialization round trips, missing data, invalid values, unsupported versions, and rejected empty slots. An operating-system disk-full/permission failure is not simulated by the current suite.
