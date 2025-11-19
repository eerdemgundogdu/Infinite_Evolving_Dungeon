#include "IED_GameDirector.h"

AIED_GameDirector::AIED_GameDirector()
{
	PrimaryActorTick.bCanEverTick = false;
}

void AIED_GameDirector::BeginPlay()
{
	Super::BeginPlay();
}

float AIED_GameDirector::CalculateThreatBudget(int32 PlayerLevel, int32 FloorDepth)
{
	// Base threat scales with player power
	float BaseThreat = (float)PlayerLevel;
	
	// Deeper floors = harder
	float FloorMultiplier = 1.0f + (FloorDepth * 0.2f);
	
	float TotalBudget = BaseThreat * FloorMultiplier;
	UE_LOG(LogTemp, Log, TEXT("Director: Budget set to %f"), TotalBudget);
	return TotalBudget;
}

void AIED_GameDirector::SpawnEnemies(const TArray<FTransform>& SpawnPoints, UIED_SpawnPool* Pool, float Budget)
{
	if (!Pool || SpawnPoints.Num() == 0)
	{
		UE_LOG(LogTemp, Warning, TEXT("Director: Missing pool or spawn points"));
		return;
	}

	float CurrentBudget = Budget;
	int32 SpawnIndex = 0;

	// Spend budget until empty or out of points
	while (CurrentBudget > 0 && SpawnIndex < SpawnPoints.Num())
	{
		FEnemySpawnData SelectedEnemy = SelectEnemy(Pool, CurrentBudget);
		
		if (SelectedEnemy.EnemyClass)
		{
			GetWorld()->SpawnActor<AActor>(SelectedEnemy.EnemyClass, SpawnPoints[SpawnIndex]);
			CurrentBudget -= SelectedEnemy.ThreatCost;
			UE_LOG(LogTemp, Log, TEXT("Spawned %s (Cost: %f). Rem: %f"), *SelectedEnemy.EnemyClass->GetName(), SelectedEnemy.ThreatCost, CurrentBudget);
		}
		else
		{
			// Can't afford anything else
			break;
		}

		SpawnIndex++;
	}
}

FEnemySpawnData AIED_GameDirector::SelectEnemy(UIED_SpawnPool* Pool, float MaxCost)
{
	FEnemySpawnData Result;
	Result.EnemyClass = nullptr;

	// 1. Filter valid candidates
	TArray<FEnemySpawnData> Candidates;
	float TotalWeight = 0.f;

	for (const FEnemySpawnData& Enemy : Pool->Enemies)
	{
		if (Enemy.ThreatCost <= MaxCost)
		{
			Candidates.Add(Enemy);
			TotalWeight += Enemy.SpawnWeight;
		}
	}

	if (Candidates.Num() == 0) return Result;

	// 2. Weighted random pick
	float RandomPoint = FMath::FRandRange(0.f, TotalWeight);
	float CurrentWeight = 0.f;

	for (const FEnemySpawnData& Candidate : Candidates)
	{
		CurrentWeight += Candidate.SpawnWeight;
		if (RandomPoint <= CurrentWeight)
		{
			return Candidate;
		}
	}

	return Candidates.Last();
}
