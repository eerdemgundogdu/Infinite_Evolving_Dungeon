#include "IED_EnemyController.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/Character.h"

AIED_EnemyController::AIED_EnemyController()
{
	PrimaryActorTick.bCanEverTick = true;
	AttackRange = 150.0f;
}

void AIED_EnemyController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	PlayerTarget = UGameplayStatics::GetPlayerCharacter(GetWorld(), 0);
}

void AIED_EnemyController::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!PlayerTarget || !GetPawn()) return;

	float DistanceToPlayer = FVector::Dist(GetPawn()->GetActorLocation(), PlayerTarget->GetActorLocation());

	if (DistanceToPlayer > AttackRange)
	{
		MoveToActor(PlayerTarget, AttackRange - 10.0f);
	}
	else
	{
		StopMovement();
		FVector LookDir = PlayerTarget->GetActorLocation() - GetPawn()->GetActorLocation();
		LookDir.Z = 0.0f;
		GetPawn()->SetActorRotation(LookDir.Rotation());
	}
}