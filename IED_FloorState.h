#pragma once

#include "CoreMinimal.h"
#include "IED_FloorState.generated.h"

/**
 * Represents the persistent state of a dungeon floor.
 * Tracks the unique floor instance and world state for saving/loading.
 */
USTRUCT(BlueprintType)
struct FFloorState
{
	GENERATED_BODY()

	/** Unique Identifier for this floor instance. Used for saving/loading. */
	UPROPERTY(BlueprintReadWrite)
	FGuid FloorID;

	/** 
	 * Serialized binary data representing the world state.
	 * Includes destroyed walls, built traps, and opened chests.
	 */
	UPROPERTY(BlueprintReadWrite)
	TArray<uint8> WorldStateData;

	FFloorState()
	{
		FloorID = FGuid::NewGuid();
	}
};
