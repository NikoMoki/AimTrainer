#include "Core/AimTrainerSettingsSubsystem.h"

#include "AimTrainer.h"
#include "Kismet/GameplayStatics.h"
#include "Persistence/AimTrainerSaveGame.h"

void UAimTrainerSettingsSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	ResetToDefaults();
	PersistenceStatus = EAimTrainerPersistenceStatus::NotLoaded;
	LastPersistenceMessage = TEXT("Settings have not been loaded.");
	UE_LOG(LogAimTrainer, Verbose, TEXT("Settings subsystem initialized with safe defaults."));
}

void UAimTrainerSettingsSubsystem::Deinitialize()
{
	OnSettingsChanged.RemoveAll(this);
	CurrentSettings = nullptr;
	UE_LOG(LogAimTrainer, Verbose, TEXT("Settings subsystem deinitialized."));
	Super::Deinitialize();
}

const FString& UAimTrainerSettingsSubsystem::GetSaveSlotName()
{
	static const FString SlotName = TEXT("AimTrainer.SingleProfile");
	return SlotName;
}

bool UAimTrainerSettingsSubsystem::LoadSettings()
{
	return LoadSettingsFromSlot(GetSaveSlotName());
}

bool UAimTrainerSettingsSubsystem::SaveSettings()
{
	return SaveSettingsToSlot(GetSaveSlotName());
}

bool UAimTrainerSettingsSubsystem::LoadSettingsFromSlot(const FString& SlotName)
{
	if (SlotName.IsEmpty())
	{
		ResetToDefaults();
		SetFailure(TEXT("Cannot load settings: the save slot is empty."));
		return false;
	}

	if (!UGameplayStatics::DoesSaveGameExist(SlotName, UAimTrainerSaveGame::SaveUserIndex))
	{
		ResetToDefaults();
		PersistenceStatus = EAimTrainerPersistenceStatus::DefaultsMissingSave;
		LastPersistenceMessage = TEXT("No saved settings were found. Safe defaults are active.");
		bLastOperationSucceeded = true;
		UE_LOG(LogAimTrainer, Log, TEXT("Save slot '%s' is missing; default settings are active."), *SlotName);
		return true;
	}

	USaveGame* LoadedObject = UGameplayStatics::LoadGameFromSlot(SlotName, UAimTrainerSaveGame::SaveUserIndex);
	UAimTrainerSaveGame* LoadedSettings = Cast<UAimTrainerSaveGame>(LoadedObject);
	if (!LoadedSettings)
	{
		ResetToDefaults();
		SetFailure(FString::Printf(TEXT("Could not load valid Aim Trainer settings from slot '%s'. Defaults are active."), *SlotName));
		return false;
	}

	if (LoadedSettings->SaveVersion != UAimTrainerSaveGame::CurrentVersion)
	{
		ResetToDefaults();
		SetFailure(FString::Printf(
			TEXT("Save slot '%s' has unsupported version %d (expected %d). Defaults are active."),
			*SlotName,
			LoadedSettings->SaveVersion,
			UAimTrainerSaveGame::CurrentVersion));
		return false;
	}

	CurrentSettings = LoadedSettings;
	const bool bRepaired = CurrentSettings->RepairInvalidValues();
	PersistenceStatus = bRepaired
		? EAimTrainerPersistenceStatus::LoadedWithRepairs
		: EAimTrainerPersistenceStatus::Loaded;
	LastPersistenceMessage = bRepaired
		? TEXT("Settings were loaded with invalid values repaired. Save to persist the repaired values.")
		: TEXT("Settings loaded successfully.");
	bLastOperationSucceeded = true;

	if (bRepaired)
	{
		UE_LOG(LogAimTrainer, Warning, TEXT("Settings loaded from slot '%s' with repairs."), *SlotName);
	}
	else
	{
		UE_LOG(LogAimTrainer, Log, TEXT("Settings loaded from slot '%s'."), *SlotName);
	}
	OnSettingsChanged.Broadcast();
	return true;
}

bool UAimTrainerSettingsSubsystem::SaveSettingsToSlot(const FString& SlotName)
{
	if (SlotName.IsEmpty())
	{
		SetFailure(TEXT("Cannot save settings: the save slot is empty."));
		return false;
	}

	if (!CurrentSettings)
	{
		ResetToDefaults();
	}

	CurrentSettings->SaveVersion = UAimTrainerSaveGame::CurrentVersion;
	if (CurrentSettings->RepairInvalidValues())
	{
		OnSettingsChanged.Broadcast();
	}

	if (!UGameplayStatics::SaveGameToSlot(CurrentSettings, SlotName, UAimTrainerSaveGame::SaveUserIndex))
	{
		SetFailure(FString::Printf(TEXT("Failed to save settings to slot '%s'. Unreal reported a save error."), *SlotName));
		return false;
	}

	PersistenceStatus = EAimTrainerPersistenceStatus::Saved;
	LastPersistenceMessage = TEXT("Settings saved successfully.");
	bLastOperationSucceeded = true;
	UE_LOG(LogAimTrainer, Log, TEXT("Settings saved to slot '%s'."), *SlotName);
	return true;
}

void UAimTrainerSettingsSubsystem::ResetToDefaults()
{
	CurrentSettings = NewObject<UAimTrainerSaveGame>(this);
	CurrentSettings->ResetToDefaults();
	OnSettingsChanged.Broadcast();
}

float UAimTrainerSettingsSubsystem::GetMouseSensitivity() const
{
	return CurrentSettings ? CurrentSettings->MouseSensitivity : UAimTrainerSaveGame::DefaultMouseSensitivity;
}

float UAimTrainerSettingsSubsystem::GetMasterVolume() const
{
	return CurrentSettings ? CurrentSettings->MasterVolume : UAimTrainerSaveGame::DefaultMasterVolume;
}

void UAimTrainerSettingsSubsystem::SetMouseSensitivity(const float Value)
{
	if (!CurrentSettings)
	{
		ResetToDefaults();
	}
	CurrentSettings->MouseSensitivity = UAimTrainerSaveGame::NormalizeMouseSensitivity(Value);
	OnSettingsChanged.Broadcast();
}

void UAimTrainerSettingsSubsystem::SetMasterVolume(const float Value)
{
	if (!CurrentSettings)
	{
		ResetToDefaults();
	}
	CurrentSettings->MasterVolume = UAimTrainerSaveGame::NormalizeMasterVolume(Value);
	OnSettingsChanged.Broadcast();
}

void UAimTrainerSettingsSubsystem::SetFailure(const FString& Message)
{
	PersistenceStatus = EAimTrainerPersistenceStatus::Error;
	LastPersistenceMessage = Message;
	bLastOperationSucceeded = false;
	UE_LOG(LogAimTrainer, Error, TEXT("%s"), *Message);
}
