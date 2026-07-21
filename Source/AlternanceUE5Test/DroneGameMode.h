#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "DroneGameMode.generated.h"

/**
 * Minimal game mode: default pawn is ADronePawn (override in BP if needed).
 */
UCLASS()
class ALTERNANCEUE5TEST_API ADroneGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ADroneGameMode();
};
