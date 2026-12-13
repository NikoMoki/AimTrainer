#include "Input/AimTrainerPlayerController.h"

#include "AimTrainer.h"
#include "Core/AimTrainerSettingsSubsystem.h"
#include "Engine/GameInstance.h"
#include "Persistence/AimTrainerSaveGame.h"
#include "UI/AimTrainerMainMenuWidget.h"

AAimTrainerPlayerController::AAimTrainerPlayerController()
{
	MainMenuWidgetClass = UAimTrainerMainMenuWidget::StaticClass();
	bShowMouseCursor = true;
}

void AAimTrainerPlayerController::BeginPlay()
{
	Super::BeginPlay();

	SetIgnoreMoveInput(true);
	SetIgnoreLookInput(true);
	bShowMouseCursor = true;

	if (UGameInstance* GameInstance = GetWorld() ? GetWorld()->GetGameInstance() : nullptr)
	{
		if (UAimTrainerSettingsSubsystem* Settings = GameInstance->GetSubsystem<UAimTrainerSettingsSubsystem>())
		{
			Settings->OnSettingsChanged.AddUObject(this, &AAimTrainerPlayerController::HandleSettingsChanged);
			SetMouseSensitivity(Settings->GetMouseSensitivity());
		}
		else
		{
			UE_LOG(LogAimTrainer, Error, TEXT("Settings subsystem is unavailable; using default input sensitivity."));
		}
	}

	CreateMainMenu();
}

void AAimTrainerPlayerController::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (UGameInstance* GameInstance = GetWorld() ? GetWorld()->GetGameInstance() : nullptr)
	{
		if (UAimTrainerSettingsSubsystem* Settings = GameInstance->GetSubsystem<UAimTrainerSettingsSubsystem>())
		{
			Settings->OnSettingsChanged.RemoveAll(this);
		}
	}

	if (MainMenuWidget)
	{
		MainMenuWidget->RemoveFromParent();
		MainMenuWidget = nullptr;
	}

	Super::EndPlay(EndPlayReason);
}

void AAimTrainerPlayerController::SetMouseSensitivity(const float Value)
{
	AppliedMouseSensitivity = UAimTrainerSaveGame::NormalizeMouseSensitivity(Value);
	UE_LOG(LogAimTrainer, Verbose, TEXT("Mouse sensitivity applied: %.3f"), AppliedMouseSensitivity);
}

void AAimTrainerPlayerController::HandleSettingsChanged()
{
	if (UGameInstance* GameInstance = GetWorld() ? GetWorld()->GetGameInstance() : nullptr)
	{
		if (const UAimTrainerSettingsSubsystem* Settings = GameInstance->GetSubsystem<UAimTrainerSettingsSubsystem>())
		{
			SetMouseSensitivity(Settings->GetMouseSensitivity());
		}
	}
}

void AAimTrainerPlayerController::AddYawInput(const float Value)
{
	Super::AddYawInput(Value * AppliedMouseSensitivity);
}

void AAimTrainerPlayerController::AddPitchInput(const float Value)
{
	Super::AddPitchInput(Value * AppliedMouseSensitivity);
}

void AAimTrainerPlayerController::CreateMainMenu()
{
	TSubclassOf<UAimTrainerMainMenuWidget> WidgetClass = MainMenuWidgetClass;
	if (!WidgetClass)
	{
		WidgetClass = UAimTrainerMainMenuWidget::StaticClass();
		UE_LOG(LogAimTrainer, Warning, TEXT("Main menu widget class was missing; using the native fallback class."));
	}

	MainMenuWidget = CreateWidget<UAimTrainerMainMenuWidget>(this, WidgetClass);
	if (!MainMenuWidget)
	{
		UE_LOG(LogAimTrainer, Error, TEXT("Failed to create the main menu widget."));
		return;
	}

	MainMenuWidget->AddToViewport();

	FInputModeUIOnly InputMode;
	InputMode.SetWidgetToFocus(MainMenuWidget->TakeWidget());
	InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	SetInputMode(InputMode);

	UE_LOG(LogAimTrainer, Log, TEXT("Main menu created; UI-only input mode is active."));
}
