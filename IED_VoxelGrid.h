#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "IED_VoxelTypes.h"
#include "IED_VoxelGrid.generated.h"

/**
 * The "Engine" of the Voxel Spellcraft system.
 * Manages the 3D grid of voxels and compiles them into executable spells.
 * This is where the "Engineering" happens—analyzing adjacency and geometry.
 */
UCLASS(Blueprintable, BlueprintType)
class UIED_VoxelGrid : public UObject
{
	GENERATED_BODY()

public:
	UIED_VoxelGrid();

	/** The raw data of the grid. Maps a 3D coordinate to voxel data. */
	UPROPERTY(BlueprintReadOnly, Category = "IED|Voxel")
	TMap<FIntVector, FVoxelData> GridData;

	/**
	 * Places or removes a voxel at the specified position.
	 * Updates the grid state for the next compilation.
	 */
	UFUNCTION(BlueprintCallable, Category = "IED|Voxel")
	void SetVoxel(FIntVector Position, EVoxelType Type);

	/**
	 * Analyzes the current grid configuration to generate a Spell Payload.
	 * Detects shapes (Linear, Cube, etc.) and calculates power based on voxel count and adjacency.
	 */
	UFUNCTION(BlueprintCallable, Category = "IED|Voxel")
	FSpellPayload CompileSpell();

private:
	// Returns a list of valid neighbor positions for a given coordinate.
	TArray<FIntVector> GetNeighbors(FIntVector Position);

	// Shape Detection Algorithms
	bool IsLinearShape(const TArray<FIntVector>& VoxelPositions);
	bool IsHollowCube(const TArray<FIntVector>& VoxelPositions);
};
