#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "IED_CompanionController.generated.h"

class AIED_CompanionBase;

/**
 * Defines the current behavioral state of the Companion AI.
 */
UENUM(BlueprintType)
enum class ECompanionState : uint8
{
	Passive_Follow UMETA(DisplayName = "Passive Follow"),
	Assist_Attack UMETA(DisplayName = "Assist Attack"),
	Active_Ability UMETA(DisplayName = "Active Ability")
};

/**
 * AI Controller for the Companion.
 * Manages state transitions between following the player and assisting in combat.
 */
UCLASS()
class AIED_CompanionController : public AAIController
{
	GENERATED_BODY()

public:
	AIED_CompanionController();

	/** The current state of the AI state machine. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "IED|AI")
	ECompanionState CurrentState;

	/** The enemy we are currently engaging in Assist mode. */
	UPROPERTY(BlueprintReadWrite, Category = "IED|AI")
	AActor* TargetEnemy;

	/** 
	 * Evaluates the environment and companion status to determine the next state.
	 * Called every tick.
	 */
	UFUNCTION(BlueprintCallable, Category = "IED|AI")
	void UpdateState();

protected:
	virtual void OnPossess(APawn* InPawn) override;
	virtual void Tick(float DeltaTime) override;

private:
	AIED_CompanionBase* ControlledCompanion;
	AActor* PlayerActor;
};