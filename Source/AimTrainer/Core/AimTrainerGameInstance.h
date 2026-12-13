#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "AimTrainerGameInstance.generated.h"

/** Defines application startup and shutdown responsibilities. */
UCLASS()
class AIMTRAINER_API UAimTrainerGameInstance : public UGameInstance
{
	GENERATED_BODY()

public:
	virtual void Init() override;
	virtual void Shutdown() override;
};
