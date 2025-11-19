#include "IED_CompanionController.h"
#include "IED_CompanionBase.h"
#include "Kismet/GameplayStatics.h"

AIED_CompanionController::AIED_CompanionController()
{
	PrimaryActorTick.bCanEverTick = true;
	CurrentState = ECompanionState::Passive_Follow;
}

void AIED_CompanionController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	
	ControlledCompanion = Cast<AIED_CompanionBase>(InPawn);
	PlayerActor = UGameplayStatics::GetPlayerCharacter(GetWorld(), 0);

	if (ControlledCompanion)
	{
		UE_LOG(LogTemp, Log, TEXT("Companion AI Initialized. Waiting for commands."));
	}
}

void AIED_CompanionController::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	if (!ControlledCompanion || !PlayerActor) return;

	// Evaluate state transitions.
	UpdateState();

	// Execute behavior based on current state.
	switch (CurrentState)
	{
	case ECompanionState::Passive_Follow:
		// Stick close to the player.
		MoveToActor(PlayerActor, 300.0f);
		break;

	case ECompanionState::Assist_Attack:
		if (TargetEnemy)
		{
			// Close the distance to the enemy.
			MoveToActor(TargetEnemy, 150.0f);
			// TODO: Trigger attack animation or ability here.
		}
		break;

	case ECompanionState::Active_Ability:
		// Hold position to cast a major spell.
		StopMovement();
		break;
	}
}

void AIED_CompanionController::UpdateState()
{
	// If the companion has been assigned a target (e.g. by the player attacking it), switch to Assist.
	if (ControlledCompanion && ControlledCompanion->CurrentTargetEnemy)
	{
		CurrentState = ECompanionState::Assist_Attack;
		TargetEnemy = ControlledCompanion->CurrentTargetEnemy;
	}
	else
	{
		// Default to following the master.
		CurrentState = ECompanionState::Passive_Follow;
		TargetEnemy = nullptr;
	}
}