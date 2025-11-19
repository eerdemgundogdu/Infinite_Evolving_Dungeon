#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "IED_FloorState.h"
#include "IED_GameMode.generated.h"

/**
 * Central authority.
 * Manages the "Tether" - binding the singleplayer save to this floor.
 */
UCLASS()
class AIED_GameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AIED_GameMode();

	// Active floor state.
	UPROPERTY(BlueprintReadWrite, Category = "IED|World")
	FFloorState CurrentFloorState;

	// Saves state to disk.
	void SaveFloorState();
};
