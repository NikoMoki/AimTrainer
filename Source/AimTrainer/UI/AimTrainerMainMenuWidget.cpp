#include "UI/AimTrainerMainMenuWidget.h"

#include "AimTrainer.h"
#include "Blueprint/WidgetTree.h"
#include "Components/Border.h"
#include "Components/Button.h"
#include "Components/Slider.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Components/VerticalBoxSlot.h"
#include "Core/AimTrainerSettingsSubsystem.h"
#include "Engine/GameInstance.h"
#include "Input/Events.h"
#include "InputCoreTypes.h"
#include "Internationalization/Text.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Persistence/AimTrainerSaveGame.h"
#include "Styling/SlateColor.h"

namespace
{
	FText FormatSettingValue(const float Value)
	{
		FNumberFormattingOptions Options;
		Options.SetMinimumFractionalDigits(2);
		Options.SetMaximumFractionalDigits(2);
		return FText::AsNumber(Value, &Options);
	}

	UTextBlock* MakeText(UWidgetTree* Tree, const FText& Text, const int32 FontSize = 20)
	{
		UTextBlock* TextBlock = Tree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass());
		TextBlock->SetText(Text);
		FSlateFontInfo Font = TextBlock->GetFont();
		Font.Size = FontSize;
		TextBlock->SetFont(Font);
		TextBlock->SetAutoWrapText(true);
		return TextBlock;
	}

	UButton* MakeButton(UWidgetTree* Tree, const FText& Label)
	{
		UButton* Button = Tree->ConstructWidget<UButton>(UButton::StaticClass());
		// UButton is keyboard-focusable by default.
		UTextBlock* ButtonText = MakeText(Tree, Label, 20);
		ButtonText->SetJustification(ETextJustify::Center);
		Button->SetContent(ButtonText);
		return Button;
	}

	void AddToPanel(UVerticalBox* Panel, UWidget* Widget, const float VerticalPadding = 7.0f)
	{
		UVerticalBoxSlot* Slot = Panel->AddChildToVerticalBox(Widget);
		Slot->SetPadding(FMargin(0.0f, VerticalPadding));
		Slot->SetHorizontalAlignment(HAlign_Fill);
	}
}

UAimTrainerMainMenuWidget::UAimTrainerMainMenuWidget(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	SetIsFocusable(true);
}

TSharedRef<SWidget> UAimTrainerMainMenuWidget::RebuildWidget()
{
	if (!bInterfaceBuilt && WidgetTree)
	{
		BuildInterface();
	}
	return Super::RebuildWidget();
}

void UAimTrainerMainMenuWidget::BuildInterface()
{
	if (!WidgetTree)
	{
		UE_LOG(LogAimTrainer, Error, TEXT("Cannot build main menu: WidgetTree is unavailable."));
		return;
	}

	UBorder* RootBorder = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass(), TEXT("MenuRoot"));
	RootBorder->SetBrushColor(FLinearColor(0.015f, 0.020f, 0.035f, 1.0f));
	RootBorder->SetPadding(FMargin(48.0f));
	WidgetTree->RootWidget = RootBorder;

	UVerticalBox* RootLayout = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass(), TEXT("RootLayout"));
	RootBorder->SetContent(RootLayout);

	UTextBlock* Title = MakeText(WidgetTree, NSLOCTEXT("AimTrainer", "ApplicationTitle", "AIM TRAINER"), 48);
	Title->SetJustification(ETextJustify::Center);
	AddToPanel(RootLayout, Title, 12.0f);

	UTextBlock* Subtitle = MakeText(WidgetTree, NSLOCTEXT("AimTrainer", "CoreFoundationSubtitle", "Core Foundation - M1"), 22);
	Subtitle->SetJustification(ETextJustify::Center);
	AddToPanel(RootLayout, Subtitle, 12.0f);

	MainMenuPanel = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass(), TEXT("MainMenuPanel"));
	AddToPanel(RootLayout, MainMenuPanel, 16.0f);

	UButton* TrainingButton = MakeButton(WidgetTree, NSLOCTEXT("AimTrainer", "TrainingButton", "Training"));
	TrainingButton->SetIsEnabled(false);
	TrainingButton->SetToolTipText(NSLOCTEXT("AimTrainer", "TrainingUnavailableTooltip", "Training modes are intentionally excluded from M1."));
	AddToPanel(MainMenuPanel, TrainingButton);

	UTextBlock* TrainingStatus = MakeText(
		WidgetTree,
		NSLOCTEXT("AimTrainer", "TrainingUnavailable", "Training modes are not available in the Core Foundation milestone."),
		16);
	TrainingStatus->SetJustification(ETextJustify::Center);
	AddToPanel(MainMenuPanel, TrainingStatus);

	SettingsButton = MakeButton(WidgetTree, NSLOCTEXT("AimTrainer", "SettingsButton", "Settings"));
	SettingsButton->OnClicked.AddDynamic(this, &UAimTrainerMainMenuWidget::HandleSettingsClicked);
	AddToPanel(MainMenuPanel, SettingsButton);

	UButton* ExitButton = MakeButton(WidgetTree, NSLOCTEXT("AimTrainer", "ExitButton", "Exit"));
	ExitButton->OnClicked.AddDynamic(this, &UAimTrainerMainMenuWidget::HandleExitClicked);
	AddToPanel(MainMenuPanel, ExitButton);

	SettingsPanel = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass(), TEXT("SettingsPanel"));
	AddToPanel(RootLayout, SettingsPanel, 16.0f);

	UTextBlock* SettingsTitle = MakeText(WidgetTree, NSLOCTEXT("AimTrainer", "SettingsTitle", "SETTINGS"), 32);
	SettingsTitle->SetJustification(ETextJustify::Center);
	AddToPanel(SettingsPanel, SettingsTitle);

	AddToPanel(SettingsPanel, MakeText(WidgetTree, NSLOCTEXT("AimTrainer", "MouseSensitivityLabel", "Mouse sensitivity"), 18));
	SensitivitySlider = WidgetTree->ConstructWidget<USlider>(USlider::StaticClass(), TEXT("MouseSensitivitySlider"));
	SensitivitySlider->SetMinValue(UAimTrainerSaveGame::MinMouseSensitivity);
	SensitivitySlider->SetMaxValue(UAimTrainerSaveGame::MaxMouseSensitivity);
	SensitivitySlider->SetStepSize(0.05f);
	SensitivitySlider->IsFocusable = true;
	SensitivitySlider->OnValueChanged.AddDynamic(this, &UAimTrainerMainMenuWidget::HandleSensitivityChanged);
	AddToPanel(SettingsPanel, SensitivitySlider);
	SensitivityValueText = MakeText(WidgetTree, FText::GetEmpty(), 18);
	AddToPanel(SettingsPanel, SensitivityValueText);

	AddToPanel(SettingsPanel, MakeText(
		WidgetTree,
		NSLOCTEXT("AimTrainer", "MasterVolumeLabel", "Master volume (audio routing pending)"),
		18));
	MasterVolumeSlider = WidgetTree->ConstructWidget<USlider>(USlider::StaticClass(), TEXT("MasterVolumeSlider"));
	MasterVolumeSlider->SetMinValue(UAimTrainerSaveGame::MinMasterVolume);
	MasterVolumeSlider->SetMaxValue(UAimTrainerSaveGame::MaxMasterVolume);
	MasterVolumeSlider->SetStepSize(0.05f);
	MasterVolumeSlider->IsFocusable = true;
	MasterVolumeSlider->OnValueChanged.AddDynamic(this, &UAimTrainerMainMenuWidget::HandleMasterVolumeChanged);
	AddToPanel(SettingsPanel, MasterVolumeSlider);
	MasterVolumeValueText = MakeText(WidgetTree, FText::GetEmpty(), 18);
	AddToPanel(SettingsPanel, MasterVolumeValueText);

	SaveButton = MakeButton(WidgetTree, NSLOCTEXT("AimTrainer", "SaveSettingsButton", "Save settings"));
	SaveButton->OnClicked.AddDynamic(this, &UAimTrainerMainMenuWidget::HandleSaveClicked);
	AddToPanel(SettingsPanel, SaveButton);

	UButton* BackButton = MakeButton(WidgetTree, NSLOCTEXT("AimTrainer", "BackButton", "Back"));
	BackButton->OnClicked.AddDynamic(this, &UAimTrainerMainMenuWidget::HandleBackClicked);
	AddToPanel(SettingsPanel, BackButton);

	SaveStatusText = MakeText(WidgetTree, FText::GetEmpty(), 16);
	SaveStatusText->SetAutoWrapText(true);
	AddToPanel(SettingsPanel, SaveStatusText);

	bInterfaceBuilt = true;
}

void UAimTrainerMainMenuWidget::NativeConstruct()
{
	Super::NativeConstruct();

	if (const UWorld* World = GetWorld())
	{
		if (UGameInstance* GameInstance = World->GetGameInstance())
		{
			SettingsSubsystem = GameInstance->GetSubsystem<UAimTrainerSettingsSubsystem>();
		}
	}

	if (!SettingsSubsystem)
	{
		UE_LOG(LogAimTrainer, Error, TEXT("Main menu cannot access the settings subsystem."));
	}

	RefreshSettings();
	ShowMainMenu();
}

FReply UAimTrainerMainMenuWidget::NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent)
{
	if (InKeyEvent.GetKey() == EKeys::Escape && SettingsPanel && SettingsPanel->GetVisibility() == ESlateVisibility::Visible)
	{
		ShowMainMenu();
		return FReply::Handled();
	}
	return Super::NativeOnKeyDown(InGeometry, InKeyEvent);
}

void UAimTrainerMainMenuWidget::ShowMainMenu()
{
	if (!MainMenuPanel || !SettingsPanel)
	{
		return;
	}
	SettingsPanel->SetVisibility(ESlateVisibility::Collapsed);
	MainMenuPanel->SetVisibility(ESlateVisibility::Visible);
	if (SettingsButton)
	{
		SettingsButton->SetKeyboardFocus();
	}
	UE_LOG(LogAimTrainer, Verbose, TEXT("Main menu is visible."));
}

void UAimTrainerMainMenuWidget::ShowSettings()
{
	if (!MainMenuPanel || !SettingsPanel)
	{
		return;
	}
	RefreshSettings();
	MainMenuPanel->SetVisibility(ESlateVisibility::Collapsed);
	SettingsPanel->SetVisibility(ESlateVisibility::Visible);
	if (SensitivitySlider)
	{
		SensitivitySlider->SetKeyboardFocus();
	}
	UE_LOG(LogAimTrainer, Log, TEXT("Settings screen opened."));
}

void UAimTrainerMainMenuWidget::RefreshSettings()
{
	if (!SettingsSubsystem)
	{
		if (SaveStatusText)
		{
			SaveStatusText->SetText(NSLOCTEXT("AimTrainer", "SettingsUnavailable", "Settings system unavailable."));
		}
		if (SensitivitySlider) SensitivitySlider->SetIsEnabled(false);
		if (MasterVolumeSlider) MasterVolumeSlider->SetIsEnabled(false);
		if (SaveButton) SaveButton->SetIsEnabled(false);
		return;
	}

	if (SensitivitySlider) SensitivitySlider->SetValue(SettingsSubsystem->GetMouseSensitivity());
	if (MasterVolumeSlider) MasterVolumeSlider->SetValue(SettingsSubsystem->GetMasterVolume());
	if (SensitivityValueText) SensitivityValueText->SetText(FormatSettingValue(SettingsSubsystem->GetMouseSensitivity()));
	if (MasterVolumeValueText) MasterVolumeValueText->SetText(FormatSettingValue(SettingsSubsystem->GetMasterVolume()));
	if (SaveStatusText) SaveStatusText->SetText(FText::FromString(SettingsSubsystem->GetLastPersistenceMessage()));
}

void UAimTrainerMainMenuWidget::HandleSettingsClicked()
{
	ShowSettings();
}

void UAimTrainerMainMenuWidget::HandleBackClicked()
{
	ShowMainMenu();
}

void UAimTrainerMainMenuWidget::HandleSaveClicked()
{
	if (!SettingsSubsystem)
	{
		if (SaveStatusText)
		{
			SaveStatusText->SetText(NSLOCTEXT("AimTrainer", "SaveUnavailable", "Cannot save: settings system unavailable."));
		}
		return;
	}

	const bool bSaved = SettingsSubsystem->SaveSettings();
	if (SaveStatusText)
	{
		SaveStatusText->SetText(FText::FromString(SettingsSubsystem->GetLastPersistenceMessage()));
	}
	UE_LOG(LogAimTrainer, Log, TEXT("Settings save requested from UI. Success=%s"), bSaved ? TEXT("true") : TEXT("false"));
}

void UAimTrainerMainMenuWidget::HandleExitClicked()
{
	UE_LOG(LogAimTrainer, Log, TEXT("Exit requested from the main menu."));
	UKismetSystemLibrary::QuitGame(this, GetOwningPlayer(), EQuitPreference::Quit, false);
}

void UAimTrainerMainMenuWidget::HandleSensitivityChanged(const float Value)
{
	if (SensitivityValueText) SensitivityValueText->SetText(FormatSettingValue(Value));
	if (SettingsSubsystem)
	{
		SettingsSubsystem->SetMouseSensitivity(Value);
		if (SaveStatusText) SaveStatusText->SetText(NSLOCTEXT("AimTrainer", "UnsavedChanges", "Unsaved changes."));
	}
}

void UAimTrainerMainMenuWidget::HandleMasterVolumeChanged(const float Value)
{
	if (MasterVolumeValueText) MasterVolumeValueText->SetText(FormatSettingValue(Value));
	if (SettingsSubsystem)
	{
		SettingsSubsystem->SetMasterVolume(Value);
		if (SaveStatusText) SaveStatusText->SetText(NSLOCTEXT("AimTrainer", "UnsavedChanges", "Unsaved changes."));
	}
}
