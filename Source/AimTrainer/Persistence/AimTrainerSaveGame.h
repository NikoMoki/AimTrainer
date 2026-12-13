#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "AimTrainerSaveGame.generated.h"

/**
 * Versioned data for the single Aim Trainer profile.
 * Runtime settings use this same object; no second persistence model exists.
 */
UCLASS()
class AIMTRAINER_API UAimTrainerSaveGame : public USaveGame
{
	GENERATED_BODY()

public:
	static constexpr int32 CurrentVersion = 1;
	static constexpr int32 SaveUserIndex = 0;

	static constexpr float DefaultMouseSensitivity = 1.0f;
	static constexpr float MinMouseSensitivity = 0.1f;
	static constexpr float MaxMouseSensitivity = 5.0f;

	static constexpr float DefaultMasterVolume = 1.0f;
	static constexpr float MinMasterVolume = 0.0f;
	static constexpr float MaxMasterVolume = 1.0f;

	UPROPERTY(EditAnywhere, Category = "Save Data")
	int32 SaveVersion = CurrentVersion;

	UPROPERTY(EditAnywhere, Category = "Save Data")
	float MouseSensitivity = DefaultMouseSensitivity;

	/** Persisted now; audio routing is intentionally deferred until audio assets exist. */
	UPROPERTY(EditAnywhere, Category = "Save Data")
	float MasterVolume = DefaultMasterVolume;

	void ResetToDefaults();

	/** Repairs non-finite and out-of-range values. Returns true when data changed. */
	bool RepairInvalidValues();

	static float NormalizeMouseSensitivity(float Value);
	static float NormalizeMasterVolume(float Value);
};
