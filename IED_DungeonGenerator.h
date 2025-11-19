#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "IED_DungeonGenerator.generated.h"

/**
 * Data structure for a single room in the procedural layout.
 */
USTRUCT(BlueprintType)
struct FRoomData
{
	GENERATED_BODY()

	/** The logical position of the room in the grid (X, Y). */
	UPROPERTY(BlueprintReadOnly)
	FIntVector GridPos;

	/** If true, this is a critical path room (Start, Boss, or Objective). */
	UPROPERTY(BlueprintReadOnly)
	bool bIsMainRoom;

	FRoomData() : GridPos(FIntVector::ZeroValue), bIsMainRoom(false) {}
	FRoomData(FIntVector Pos, bool bMain) : GridPos(Pos), bIsMainRoom(bMain) {}
};

/**
 * Procedural Dungeon Generator.
 * Uses a "Random Walker" algorithm to create organic, connected layouts.
 * Ensures that every floor feels unique yet navigable.
 */
UCLASS()
class AIED_DungeonGenerator : public AActor
{
	GENERATED_BODY()
	
public:	
	AIED_DungeonGenerator();

	/**
	 * Generates a new dungeon layout.
	 * @param Seed - The random seed for deterministic generation (important for Soul-Bound floors).
	 * @param RoomCount - The target number of rooms to generate.
	 */
	UFUNCTION(BlueprintCallable, Category = "IED|PCG")
	void GenerateDungeon(int32 Seed, int32 RoomCount);

	/** 
	 * The physical distance between room centers in Unreal Units (cm).
	 * Ensures rooms don't overlap. Default is 2000 (20 meters).
	 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "IED|PCG")
	float GridScale = 2000.0f;

	/** Returns the generated layout map for use by the Game Director and Minimap. */
	UFUNCTION(BlueprintCallable, Category = "IED|PCG")
	TMap<FIntVector, FRoomData> GetLayout() const { return Layout; }

	/**
	 * Converts a logical grid coordinate to a physical world location.
	 * Essential for spawning the actual Room Actors at the correct X/Y coordinates.
	 */
	UFUNCTION(BlueprintCallable, Category = "IED|PCG")
	FVector GetWorldPosition(FIntVector GridPos) const
	{
		return FVector(GridPos.X * GridScale, GridPos.Y * GridScale, 0.0f);
	}

protected:
	virtual void BeginPlay() override;

private:
	/** The master map of the dungeon layout. */
	TMap<FIntVector, FRoomData> Layout;

	/** Adds a room to the layout map. */
	void AddRoom(FIntVector Pos, bool bMain);

	/** Checks if a position is within the world bounds. */
	bool IsValidPosition(FIntVector Pos);
};
