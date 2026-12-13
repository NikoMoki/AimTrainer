#include "AimTrainerGameModeBase.h"

#include "Input/AimTrainerPlayerController.h"

AAimTrainerGameModeBase::AAimTrainerGameModeBase()
{
	PlayerControllerClass = AAimTrainerPlayerController::StaticClass();
	DefaultPawnClass = nullptr;
}

