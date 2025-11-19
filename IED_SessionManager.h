#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "IED_SessionManager.generated.h"

/**
 * Manages the singleplayer game session.
 * Handles level transitions and save slot management.
 */
UCLASS()
class UIED_SessionManager : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	UIED_SessionManager();

	// Starts a new singleplayer run.
	UFUNCTION(BlueprintCallable, Category = "IED|Session")
	void StartNewGame(FName LevelName);

	// Loads an existing run.
	UFUNCTION(BlueprintCallable, Category = "IED|Session")
	void LoadGame(FString SlotName);
};
