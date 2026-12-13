#include "CoreMinimal.h"

#include <limits>

#if WITH_DEV_AUTOMATION_TESTS

#include "Core/AimTrainerSettingsSubsystem.h"
#include "Engine/GameInstance.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/AutomationTest.h"
#include "Persistence/AimTrainerSaveGame.h"

namespace AimTrainerTests
{
	FString MakeTestSlot()
	{
		return FString::Printf(TEXT("AimTrainer.Automation.%s"), *FGuid::NewGuid().ToString(EGuidFormats::Digits));
	}

	UAimTrainerSettingsSubsystem* MakeSubsystem()
	{
		UGameInstance* TestGameInstance = NewObject<UGameInstance>(GetTransientPackage());
		return NewObject<UAimTrainerSettingsSubsystem>(TestGameInstance);
	}

	void Cleanup(const FString& SlotName)
	{
		if (UGameplayStatics::DoesSaveGameExist(SlotName, UAimTrainerSaveGame::SaveUserIndex))
		{
			UGameplayStatics::DeleteGameInSlot(SlotName, UAimTrainerSaveGame::SaveUserIndex);
		}
	}
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
	FAimTrainerSettingsDefaultsTest,
	"AimTrainer.Core.Settings.Defaults",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ClientContext | EAutomationTestFlags::EngineFilter)

bool FAimTrainerSettingsDefaultsTest::RunTest(const FString& Parameters)
{
	const UAimTrainerSaveGame* Defaults = NewObject<UAimTrainerSaveGame>(GetTransientPackage());
	TestEqual(TEXT("Default save version"), Defaults->SaveVersion, UAimTrainerSaveGame::CurrentVersion);
	TestTrue(TEXT("Default sensitivity"), FMath::IsNearlyEqual(Defaults->MouseSensitivity, UAimTrainerSaveGame::DefaultMouseSensitivity));
	TestTrue(TEXT("Default volume"), FMath::IsNearlyEqual(Defaults->MasterVolume, UAimTrainerSaveGame::DefaultMasterVolume));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
	FAimTrainerSettingsValidationTest,
	"AimTrainer.Core.Settings.Validation",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ClientContext | EAutomationTestFlags::EngineFilter)

bool FAimTrainerSettingsValidationTest::RunTest(const FString& Parameters)
{
	UAimTrainerSaveGame* Data = NewObject<UAimTrainerSaveGame>(GetTransientPackage());
	Data->MouseSensitivity = std::numeric_limits<float>::quiet_NaN();
	Data->MasterVolume = 100.0f;
	TestTrue(TEXT("Invalid values are repaired"), Data->RepairInvalidValues());
	TestTrue(TEXT("NaN sensitivity becomes default"), FMath::IsNearlyEqual(Data->MouseSensitivity, UAimTrainerSaveGame::DefaultMouseSensitivity));
	TestTrue(TEXT("Excess volume is clamped"), FMath::IsNearlyEqual(Data->MasterVolume, UAimTrainerSaveGame::MaxMasterVolume));

	Data->MouseSensitivity = -10.0f;
	Data->MasterVolume = std::numeric_limits<float>::quiet_NaN();
	Data->RepairInvalidValues();
	TestTrue(TEXT("Negative sensitivity is clamped"), FMath::IsNearlyEqual(Data->MouseSensitivity, UAimTrainerSaveGame::MinMouseSensitivity));
	TestTrue(TEXT("NaN volume becomes default"), FMath::IsNearlyEqual(Data->MasterVolume, UAimTrainerSaveGame::DefaultMasterVolume));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
	FAimTrainerPersistenceRoundTripTest,
	"AimTrainer.Core.Persistence.RoundTrip",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ClientContext | EAutomationTestFlags::EngineFilter)

bool FAimTrainerPersistenceRoundTripTest::RunTest(const FString& Parameters)
{
	const FString Slot = AimTrainerTests::MakeTestSlot();
	UAimTrainerSettingsSubsystem* Writer = AimTrainerTests::MakeSubsystem();
	Writer->ResetToDefaults();
	Writer->SetMouseSensitivity(2.35f);
	Writer->SetMasterVolume(0.45f);
	TestTrue(TEXT("Save succeeds"), Writer->SaveSettingsToSlot(Slot));
	TestTrue(TEXT("Save file exists"), UGameplayStatics::DoesSaveGameExist(Slot, UAimTrainerSaveGame::SaveUserIndex));

	UAimTrainerSettingsSubsystem* Reader = AimTrainerTests::MakeSubsystem();
	TestTrue(TEXT("Load succeeds"), Reader->LoadSettingsFromSlot(Slot));
	TestEqual(TEXT("Loaded status"), static_cast<int32>(Reader->GetPersistenceStatus()), static_cast<int32>(EAimTrainerPersistenceStatus::Loaded));
	TestTrue(TEXT("Sensitivity round-trips"), FMath::IsNearlyEqual(Reader->GetMouseSensitivity(), 2.35f));
	TestTrue(TEXT("Volume round-trips"), FMath::IsNearlyEqual(Reader->GetMasterVolume(), 0.45f));
	TestEqual(TEXT("Version round-trips"), Reader->GetSettingsData()->SaveVersion, UAimTrainerSaveGame::CurrentVersion);

	AimTrainerTests::Cleanup(Slot);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
	FAimTrainerPersistenceMissingTest,
	"AimTrainer.Core.Persistence.MissingSave",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ClientContext | EAutomationTestFlags::EngineFilter)

bool FAimTrainerPersistenceMissingTest::RunTest(const FString& Parameters)
{
	const FString Slot = AimTrainerTests::MakeTestSlot();
	AimTrainerTests::Cleanup(Slot);
	UAimTrainerSettingsSubsystem* Settings = AimTrainerTests::MakeSubsystem();
	TestTrue(TEXT("Missing save is a safe default-state result"), Settings->LoadSettingsFromSlot(Slot));
	TestEqual(TEXT("Missing-save status"), static_cast<int32>(Settings->GetPersistenceStatus()), static_cast<int32>(EAimTrainerPersistenceStatus::DefaultsMissingSave));
	TestTrue(TEXT("Missing-save sensitivity default"), FMath::IsNearlyEqual(Settings->GetMouseSensitivity(), UAimTrainerSaveGame::DefaultMouseSensitivity));
	TestTrue(TEXT("Missing-save volume default"), FMath::IsNearlyEqual(Settings->GetMasterVolume(), UAimTrainerSaveGame::DefaultMasterVolume));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
	FAimTrainerPersistenceInvalidDataTest,
	"AimTrainer.Core.Persistence.InvalidData",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ClientContext | EAutomationTestFlags::EngineFilter)

bool FAimTrainerPersistenceInvalidDataTest::RunTest(const FString& Parameters)
{
	const FString Slot = AimTrainerTests::MakeTestSlot();
	UAimTrainerSaveGame* InvalidData = NewObject<UAimTrainerSaveGame>(GetTransientPackage());
	InvalidData->MouseSensitivity = std::numeric_limits<float>::quiet_NaN();
	InvalidData->MasterVolume = 50.0f;
	TestTrue(TEXT("Invalid fixture saves"), UGameplayStatics::SaveGameToSlot(InvalidData, Slot, UAimTrainerSaveGame::SaveUserIndex));

	UAimTrainerSettingsSubsystem* Settings = AimTrainerTests::MakeSubsystem();
	TestTrue(TEXT("Repairable data loads"), Settings->LoadSettingsFromSlot(Slot));
	TestEqual(TEXT("Repair status"), static_cast<int32>(Settings->GetPersistenceStatus()), static_cast<int32>(EAimTrainerPersistenceStatus::LoadedWithRepairs));
	TestTrue(TEXT("Invalid loaded sensitivity is safe"), FMath::IsNearlyEqual(Settings->GetMouseSensitivity(), UAimTrainerSaveGame::DefaultMouseSensitivity));
	TestTrue(TEXT("Invalid loaded volume is clamped"), FMath::IsNearlyEqual(Settings->GetMasterVolume(), UAimTrainerSaveGame::MaxMasterVolume));

	AimTrainerTests::Cleanup(Slot);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
	FAimTrainerPersistenceUnsupportedVersionTest,
	"AimTrainer.Core.Persistence.UnsupportedVersion",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ClientContext | EAutomationTestFlags::EngineFilter)

bool FAimTrainerPersistenceUnsupportedVersionTest::RunTest(const FString& Parameters)
{
	AddExpectedMessagePlain(TEXT("has unsupported version 2"), ELogVerbosity::Error);
	const FString Slot = AimTrainerTests::MakeTestSlot();
	UAimTrainerSaveGame* FutureData = NewObject<UAimTrainerSaveGame>(GetTransientPackage());
	FutureData->SaveVersion = UAimTrainerSaveGame::CurrentVersion + 1;
	TestTrue(TEXT("Unsupported-version fixture saves"), UGameplayStatics::SaveGameToSlot(FutureData, Slot, UAimTrainerSaveGame::SaveUserIndex));

	UAimTrainerSettingsSubsystem* Settings = AimTrainerTests::MakeSubsystem();
	TestFalse(TEXT("Unsupported version reports failure"), Settings->LoadSettingsFromSlot(Slot));
	TestEqual(TEXT("Unsupported version error status"), static_cast<int32>(Settings->GetPersistenceStatus()), static_cast<int32>(EAimTrainerPersistenceStatus::Error));
	TestTrue(TEXT("Unsupported version falls back to sensitivity default"), FMath::IsNearlyEqual(Settings->GetMouseSensitivity(), UAimTrainerSaveGame::DefaultMouseSensitivity));
	TestTrue(TEXT("Failure is not reported as success"), !Settings->WasLastOperationSuccessful());

	AimTrainerTests::Cleanup(Slot);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(
	FAimTrainerPersistenceFailureTest,
	"AimTrainer.Core.Persistence.FailureHandling",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ClientContext | EAutomationTestFlags::EngineFilter)

bool FAimTrainerPersistenceFailureTest::RunTest(const FString& Parameters)
{
	AddExpectedMessagePlain(TEXT("Cannot save settings: the save slot is empty."), ELogVerbosity::Error);
	AddExpectedMessagePlain(TEXT("Cannot load settings: the save slot is empty."), ELogVerbosity::Error);
	UAimTrainerSettingsSubsystem* Settings = AimTrainerTests::MakeSubsystem();
	TestFalse(TEXT("Empty save slot is rejected"), Settings->SaveSettingsToSlot(TEXT("")));
	TestFalse(TEXT("Failed save is not successful"), Settings->WasLastOperationSuccessful());
	TestEqual(TEXT("Failed save status"), static_cast<int32>(Settings->GetPersistenceStatus()), static_cast<int32>(EAimTrainerPersistenceStatus::Error));

	TestFalse(TEXT("Empty load slot is rejected"), Settings->LoadSettingsFromSlot(TEXT("")));
	TestFalse(TEXT("Failed load is not successful"), Settings->WasLastOperationSuccessful());
	TestTrue(TEXT("Failed load restores defaults"), FMath::IsNearlyEqual(Settings->GetMouseSensitivity(), UAimTrainerSaveGame::DefaultMouseSensitivity));
	return true;
}

#endif // WITH_DEV_AUTOMATION_TESTS
