#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "AimTrainerSettingsSubsystem.generated.h"

class UAimTrainerSaveGame;

UENUM()
enum class EAimTrainerPersistenceStatus : uint8
{
	NotLoaded,
	DefaultsMissingSave,
	Loaded,
	LoadedWithRepairs,
	Saved,
	Error
};

DECLARE_MULTICAST_DELEGATE(FAimTrainerSettingsChanged);

/** Owns the active settings and performs all USaveGame persistence. */
UCLASS()
class AIMTRAINER_API UAimTrainerSettingsSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

	/** The only production save slot. Alternate slots are accepted only for isolated automation tests. */
	static const FString& GetSaveSlotName();

	bool LoadSettings();
	bool SaveSettings();

	/** Slot-explicit operations keep production simple and allow tests to avoid user data. */
	bool LoadSettingsFromSlot(const FString& SlotName);
	bool SaveSettingsToSlot(const FString& SlotName);

	void ResetToDefaults();

	float GetMouseSensitivity() const;
	float GetMasterVolume() const;
	void SetMouseSensitivity(float Value);
	void SetMasterVolume(float Value);

	UAimTrainerSaveGame* GetSettingsData() const { return CurrentSettings; }
	EAimTrainerPersistenceStatus GetPersistenceStatus() const { return PersistenceStatus; }
	const FString& GetLastPersistenceMessage() const { return LastPersistenceMessage; }
	bool WasLastOperationSuccessful() const { return bLastOperationSucceeded; }

	FAimTrainerSettingsChanged OnSettingsChanged;

private:
	void SetFailure(const FString& Message);

	UPROPERTY(Transient)
	TObjectPtr<UAimTrainerSaveGame> CurrentSettings = nullptr;

	EAimTrainerPersistenceStatus PersistenceStatus = EAimTrainerPersistenceStatus::NotLoaded;
	FString LastPersistenceMessage = TEXT("Settings have not been loaded.");
	bool bLastOperationSucceeded = true;
};
