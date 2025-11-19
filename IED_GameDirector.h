#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "IED_SpawnPool.h"
#include "IED_GameDirector.generated.h"

/**
 * The "Director" AI that manages game difficulty and pacing.
 * Inspired by Left 4 Dead's AI Director, it monitors player stress and performance
 * to dynamically adjust the "Threat Budget" and spawn waves.
 */
UCLASS()
class AIED_GameDirector : public AActor
{
	GENERATED_BODY()
	
public:	
	AIED_GameDirector();

	/**
	 * Calculates how much "Threat" the Director can spend on this wave.
	 * Formula: PlayerLevel * FloorMultiplier.
	 */
	UFUNCTION(BlueprintCallable, Category = "IED|Director")
	float CalculateThreatBudget(int32 PlayerLevel, int32 FloorDepth);

	/**
	 * Spends the calculated budget to spawn enemies at the given locations.
	 * Uses a weighted random selection from the provided Spawn Pool.
	 */
	UFUNCTION(BlueprintCallable, Category = "IED|Director")
	void SpawnEnemies(const TArray<FTransform>& SpawnPoints, UIED_SpawnPool* Pool, float Budget);

protected:
	virtual void BeginPlay() override;

private:
	/**
	 * Helper function to pick an enemy that fits within the remaining budget.
	 */
	FEnemySpawnData SelectEnemy(UIED_SpawnPool* Pool, float MaxCost);
};
