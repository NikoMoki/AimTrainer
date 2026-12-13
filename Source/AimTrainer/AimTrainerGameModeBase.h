#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "AimTrainerGameModeBase.generated.h"

/** M1 menu-only game mode: no pawn or training gameplay is spawned. */
UCLASS()
class AIMTRAINER_API AAimTrainerGameModeBase : public AGameModeBase
{
	GENERATED_BODY()

public:
	AAimTrainerGameModeBase();
};
