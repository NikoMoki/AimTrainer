#include "Core/AimTrainerGameInstance.h"

#include "AimTrainer.h"
#include "Core/AimTrainerSettingsSubsystem.h"

void UAimTrainerGameInstance::Init()
{
	Super::Init();
	UE_LOG(LogAimTrainer, Log, TEXT("Aim Trainer application initialization started."));

	if (UAimTrainerSettingsSubsystem* Settings = GetSubsystem<UAimTrainerSettingsSubsystem>())
	{
		const bool bLoaded = Settings->LoadSettings();
		UE_LOG(LogAimTrainer, Log, TEXT("Initial settings load finished. Success=%s; Status=%s"),
			bLoaded ? TEXT("true") : TEXT("false"),
			*Settings->GetLastPersistenceMessage());
	}
	else
	{
		UE_LOG(LogAimTrainer, Error, TEXT("Settings subsystem is unavailable during application initialization."));
	}
}

void UAimTrainerGameInstance::Shutdown()
{
	UE_LOG(LogAimTrainer, Log, TEXT("Aim Trainer application shutdown started."));
	Super::Shutdown();
	UE_LOG(LogAimTrainer, Log, TEXT("Aim Trainer application shutdown finished."));
}
