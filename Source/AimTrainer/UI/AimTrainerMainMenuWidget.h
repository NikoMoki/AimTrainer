#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "AimTrainerMainMenuWidget.generated.h"

class UBorder;
class UButton;
class USlider;
class UTextBlock;
class UVerticalBox;
class UAimTrainerSettingsSubsystem;

/** Minimal native UMG main menu and settings screen for M1. */
UCLASS()
class AIMTRAINER_API UAimTrainerMainMenuWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UAimTrainerMainMenuWidget(const FObjectInitializer& ObjectInitializer);

	virtual void NativeConstruct() override;
	virtual FReply NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent) override;

protected:
	virtual TSharedRef<SWidget> RebuildWidget() override;

private:
	void BuildInterface();
	void ShowMainMenu();
	void ShowSettings();
	void RefreshSettings();

	UFUNCTION()
	void HandleSettingsClicked();

	UFUNCTION()
	void HandleBackClicked();

	UFUNCTION()
	void HandleSaveClicked();

	UFUNCTION()
	void HandleExitClicked();

	UFUNCTION()
	void HandleSensitivityChanged(float Value);

	UFUNCTION()
	void HandleMasterVolumeChanged(float Value);

	UPROPERTY(Transient)
	TObjectPtr<UAimTrainerSettingsSubsystem> SettingsSubsystem = nullptr;

	TObjectPtr<UVerticalBox> MainMenuPanel = nullptr;
	TObjectPtr<UVerticalBox> SettingsPanel = nullptr;
	TObjectPtr<UButton> SettingsButton = nullptr;
	TObjectPtr<USlider> SensitivitySlider = nullptr;
	TObjectPtr<USlider> MasterVolumeSlider = nullptr;
	TObjectPtr<UTextBlock> SensitivityValueText = nullptr;
	TObjectPtr<UTextBlock> MasterVolumeValueText = nullptr;
	TObjectPtr<UTextBlock> SaveStatusText = nullptr;
	TObjectPtr<UButton> SaveButton = nullptr;

	bool bInterfaceBuilt = false;
};
