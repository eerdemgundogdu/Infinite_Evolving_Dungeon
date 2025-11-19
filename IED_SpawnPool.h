#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "IED_SpawnPool.generated.h"

/**
 * Defines a single enemy entry in a spawn pool.
 * Used by the Game Director to "purchase" enemies using the Threat Budget.
 */
USTRUCT(BlueprintType)
struct FEnemySpawnData
{
	GENERATED_BODY()

	/** The actual actor class to spawn (e.g., BP_Goblin_Grunt). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<AActor> EnemyClass;

	/** 
	 * The cost to spawn this enemy. 
	 * Higher cost = stronger enemy. 
	 * Deducted from the Director's current Threat Budget.
	 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float ThreatCost;

	/** 
	 * The probability weight for this enemy to be chosen.
	 * Higher weight = more frequent spawns.
	 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float SpawnWeight;
};

/**
 * A collection of enemies that can spawn in a specific biome or difficulty tier.
 * Allows designers to create distinct ecological zones (e.g., "Magma Depths", "Crystal Caverns").
 */
UCLASS()
class UIED_SpawnPool : public UDataAsset
{
	GENERATED_BODY()

public:
	/** The list of available enemies in this pool. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "IED|Spawning")
	TArray<FEnemySpawnData> Enemies;
};
