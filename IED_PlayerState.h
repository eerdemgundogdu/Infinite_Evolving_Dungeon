#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "IED_PlayerState.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnCharacterDeath, AIED_PlayerState*, VictimState);

/**
 * Handles Hardcore status and permadeath logic.
 */
UCLASS()
class AIED_PlayerState : public APlayerState
{
	GENERATED_BODY()

public:
	AIED_PlayerState();

	// True = Eligible for Ancient Loot. False = Unworthy.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "IED|Hardcore")
	bool bIsHardcore;

	// Broadcasts on death/status change.
	UPROPERTY(BlueprintAssignable, Category = "IED|Events")
	FOnCharacterDeath OnCharacterDeath;

	// Triggers "The Fall" -> downgrades status to Unworthy.
	UFUNCTION(BlueprintCallable, Category = "IED|Hardcore")
	void HandleHardcoreDeath();

protected:
	// Difficulty score. Halved on permadeath.
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "IED|Stats")
	int32 ThreatLevel;
};