# Core Systems

## Application lifecycle

- `Config/DefaultEngine.ini` selects `/Game/Maps/MainMenu`, `AAimTrainerGameModeBase`, and `UAimTrainerGameInstance`.
- Startup settings loading occurs in `GameInstance::Init` after the settings subsystem exists.
- Missing save data is normal on first launch and activates defaults.
- Load/save failures produce `LogAimTrainer` errors and user-visible status text.
- Exit uses `UKismetSystemLibrary::QuitGame` through the owning PlayerController.

## Main menu and settings UI

The native UMG menu contains:

- Application title and M1 label.
- Disabled **Training** button and an explicit unavailable-state explanation.
- **Settings** screen navigation.
- Mouse sensitivity slider (`0.10`–`5.00`, step `0.05`).
- Master volume slider (`0.00`–`1.00`, step `0.05`), labelled as pending audio routing.
- **Save settings**, **Back**, and **Exit** actions.
- Persistence and unsaved-change status messages.

If the settings subsystem or widget class is unavailable, the code logs the problem and uses safe fallbacks where possible. A missing subsystem disables settings controls rather than dereferencing null.

Keyboard behavior uses normal UMG focus navigation. `Escape` leaves Settings without saving automatically.

## Input foundation

- `FInputModeUIOnly` is active while the M1 menu exists.
- Mouse cursor is visible and viewport mouse lock is not requested by the menu.
- Move and look input are ignored in the menu controller.
- Mouse smoothing and capture-on-launch are disabled in project input defaults.
- The PlayerController applies persisted sensitivity in `AddYawInput` and `AddPitchInput` for future look input.
- No custom Windows Raw Input layer was introduced.
- No physical end-to-end input-latency measurement is claimed.

## Settings application

Mouse sensitivity changes are broadcast by the subsystem and immediately applied to the PlayerController's input scale. Master volume is persisted but not sent to an audio mix because M1 has no sound-class/audio-mix assets. This is a deliberate documented placeholder, not a claim of functional audio attenuation.

## Error handling

- Invalid numeric values are normalized before use.
- Missing saves use defaults without being reported as failures.
- Wrong save class, unsupported version, empty slot, and Unreal save/load failure return an error status.
- Failed saves are never presented as successful.
- Automated tests use unique slots and never read or overwrite the production profile slot.
