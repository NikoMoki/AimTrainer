#include "Persistence/AimTrainerSaveGame.h"

void UAimTrainerSaveGame::ResetToDefaults()
{
	SaveVersion = CurrentVersion;
	MouseSensitivity = DefaultMouseSensitivity;
	MasterVolume = DefaultMasterVolume;
}

float UAimTrainerSaveGame::NormalizeMouseSensitivity(const float Value)
{
	return FMath::IsFinite(Value)
		? FMath::Clamp(Value, MinMouseSensitivity, MaxMouseSensitivity)
		: DefaultMouseSensitivity;
}

float UAimTrainerSaveGame::NormalizeMasterVolume(const float Value)
{
	return FMath::IsFinite(Value)
		? FMath::Clamp(Value, MinMasterVolume, MaxMasterVolume)
		: DefaultMasterVolume;
}

bool UAimTrainerSaveGame::RepairInvalidValues()
{
	const float RepairedSensitivity = NormalizeMouseSensitivity(MouseSensitivity);
	const float RepairedVolume = NormalizeMasterVolume(MasterVolume);
	const bool bSensitivityChanged = !FMath::IsNearlyEqual(MouseSensitivity, RepairedSensitivity);
	const bool bVolumeChanged = !FMath::IsNearlyEqual(MasterVolume, RepairedVolume);

	MouseSensitivity = RepairedSensitivity;
	MasterVolume = RepairedVolume;
	return bSensitivityChanged || bVolumeChanged;
}
