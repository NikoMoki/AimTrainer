#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "AimTrainerPlayerController.generated.h"

class UAimTrainerMainMenuWidget;

/** Owns menu input mode and applies persisted sensitivity to future look input. */
UCLASS()
class AIMTRAINER_API AAimTrainerPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	AAimTrainerPlayerController();

	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void AddYawInput(float Value) override;
	virtual void AddPitchInput(float Value) override;

	void SetMouseSensitivity(float Value);
	float GetAppliedMouseSensitivity() const { return AppliedMouseSensitivity; }

protected:
	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<UAimTrainerMainMenuWidget> MainMenuWidgetClass;

private:
	void HandleSettingsChanged();
	void CreateMainMenu();

	UPROPERTY(Transient)
	TObjectPtr<UAimTrainerMainMenuWidget> MainMenuWidget = nullptr;

	/** Applied input scale, not a second persisted settings store. */
	float AppliedMouseSensitivity = 1.0f;
};
