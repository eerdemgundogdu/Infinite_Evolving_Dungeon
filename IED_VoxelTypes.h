#pragma once

#include "CoreMinimal.h"
#include "IED_VoxelTypes.generated.h"

/**
 * The fundamental building blocks of the Voxel Spellcraft system.
 * Each type corresponds to a specific element or logic component.
 */
UENUM(BlueprintType)
enum class EVoxelType : uint8
{
	Empty UMETA(DisplayName = "Empty Space"),
	Fire UMETA(DisplayName = "Fire Voxel (Damage)"),
	Water UMETA(DisplayName = "Water Voxel (Control)"),
	Earth UMETA(DisplayName = "Earth Voxel (Structure)"),
	Life UMETA(DisplayName = "Life Voxel (Healing)"),
	Conductor UMETA(DisplayName = "Conductor (Connectivity)"),
	LogicGate UMETA(DisplayName = "Logic Gate (Modifier)")
};

/**
 * The physical form of the spell, determined by the arrangement of voxels.
 * The shape dictates the delivery method (Projectile, AOE, etc.).
 */
UENUM(BlueprintType)
enum class ESpellShape : uint8
{
	Unknown UMETA(DisplayName = "Unstable Form"),
	Projectile UMETA(DisplayName = "Linear Projectile (Spear)"),
	AOE UMETA(DisplayName = "Area of Effect (Hollow Cube)"),
	SelfBuff UMETA(DisplayName = "Self Buff (Solid Cube)"),
	Wall UMETA(DisplayName = "Defensive Wall (Plane)")
};

/**
 * Data structure representing a single voxel in the 3D grid.
 */
USTRUCT(BlueprintType)
struct FVoxelData
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite)
	EVoxelType Type;

	UPROPERTY(BlueprintReadWrite)
	FIntVector GridPosition;

	FVoxelData() : Type(EVoxelType::Empty), GridPosition(FIntVector::ZeroValue) {}
	FVoxelData(EVoxelType InType, FIntVector InPos) : Type(InType), GridPosition(InPos) {}
};

/**
 * The "Compiled" spell data, ready to be cast.
 * Contains all the calculated properties derived from the voxel grid.
 */
USTRUCT(BlueprintType)
struct FSpellPayload
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite)
	float BaseDamage;

	UPROPERTY(BlueprintReadWrite)
	EVoxelType PrimaryElement;

	UPROPERTY(BlueprintReadWrite)
	ESpellShape Shape;

	FSpellPayload() : BaseDamage(0.f), PrimaryElement(EVoxelType::Empty), Shape(ESpellShape::Unknown) {}
};
