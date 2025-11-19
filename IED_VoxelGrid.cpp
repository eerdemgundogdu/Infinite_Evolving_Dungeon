#include "IED_VoxelGrid.h"

UIED_VoxelGrid::UIED_VoxelGrid()
{
}

void UIED_VoxelGrid::SetVoxel(FIntVector Position, EVoxelType Type)
{
	if (Type == EVoxelType::Empty)
	{
		GridData.Remove(Position);
	}
	else
	{
		FVoxelData NewVoxel(Type, Position);
		GridData.Add(Position, NewVoxel);
	}
}

FSpellPayload UIED_VoxelGrid::CompileSpell()
{
	FSpellPayload Payload;
	
	if (GridData.Num() == 0)
	{
		UE_LOG(LogTemp, Warning, TEXT("Compile failed: Empty grid"));
		return Payload;
	}

	// 1. Gather positions
	TArray<FIntVector> Positions;
	GridData.GetKeys(Positions);

	// 2. Primary Element (Majority vote)
	Payload.PrimaryElement = GridData[Positions[0]].Type; 

	// 3. Detect Shape
	if (IsLinearShape(Positions))
	{
		Payload.Shape = ESpellShape::Projectile;
		UE_LOG(LogTemp, Log, TEXT("Shape: PROJECTILE (Linear)"));
	}
	else if (IsHollowCube(Positions))
	{
		Payload.Shape = ESpellShape::AOE;
		UE_LOG(LogTemp, Log, TEXT("Shape: AOE (Hollow Cube)"));
	}
	else
	{
		Payload.Shape = ESpellShape::Unknown;
		UE_LOG(LogTemp, Warning, TEXT("Shape: UNKNOWN"));
	}

	// 4. Calc Power (Simple volume scaling)
	Payload.BaseDamage = Positions.Num() * 10.0f;

	return Payload;
}

TArray<FIntVector> UIED_VoxelGrid::GetNeighbors(FIntVector Position)
{
	TArray<FIntVector> Neighbors;
	Neighbors.Add(FIntVector(Position.X + 1, Position.Y, Position.Z));
	Neighbors.Add(FIntVector(Position.X - 1, Position.Y, Position.Z));
	Neighbors.Add(FIntVector(Position.X, Position.Y + 1, Position.Z));
	Neighbors.Add(FIntVector(Position.X, Position.Y - 1, Position.Z));
	Neighbors.Add(FIntVector(Position.X, Position.Y, Position.Z + 1));
	Neighbors.Add(FIntVector(Position.X, Position.Y, Position.Z - 1));
	return Neighbors;
}

bool UIED_VoxelGrid::IsLinearShape(const TArray<FIntVector>& VoxelPositions)
{
	if (VoxelPositions.Num() < 3) return false;

	FIntVector Min = VoxelPositions[0];
	FIntVector Max = VoxelPositions[0];

	for (const FIntVector& Pos : VoxelPositions)
	{
		Min.X = FMath::Min(Min.X, Pos.X);
		Min.Y = FMath::Min(Min.Y, Pos.Y);
		Min.Z = FMath::Min(Min.Z, Pos.Z);

		Max.X = FMath::Max(Max.X, Pos.X);
		Max.Y = FMath::Max(Max.Y, Pos.Y);
		Max.Z = FMath::Max(Max.Z, Pos.Z);
	}

	int32 SizeX = Max.X - Min.X + 1;
	int32 SizeY = Max.Y - Min.Y + 1;
	int32 SizeZ = Max.Z - Min.Z + 1;

	// Find dominant axis
	int32 MaxDim = FMath::Max3(SizeX, SizeY, SizeZ);
	int32 OtherDims = 0;

	if (MaxDim == SizeX) OtherDims = SizeY + SizeZ;
	else if (MaxDim == SizeY) OtherDims = SizeX + SizeZ;
	else OtherDims = SizeX + SizeY;

	// Linear if dominant axis is significantly larger
	return MaxDim > OtherDims * 2;
}

bool UIED_VoxelGrid::IsHollowCube(const TArray<FIntVector>& VoxelPositions)
{
	if (VoxelPositions.Num() < 8) return false;

	FIntVector Min = VoxelPositions[0];
	FIntVector Max = VoxelPositions[0];

	for (const FIntVector& Pos : VoxelPositions)
	{
		Min.X = FMath::Min(Min.X, Pos.X);
		Min.Y = FMath::Min(Min.Y, Pos.Y);
		Min.Z = FMath::Min(Min.Z, Pos.Z);

		Max.X = FMath::Max(Max.X, Pos.X);
		Max.Y = FMath::Max(Max.Y, Pos.Y);
		Max.Z = FMath::Max(Max.Z, Pos.Z);
	}

	int32 Volume = (Max.X - Min.X + 1) * (Max.Y - Min.Y + 1) * (Max.Z - Min.Z + 1);
	
	// Solid block check
	if (Volume <= VoxelPositions.Num()) return false;

	// Boundary check
	int32 BoundaryVoxels = 0;
	for (const FIntVector& Pos : VoxelPositions)
	{
		bool bOnBoundary = (Pos.X == Min.X || Pos.X == Max.X || 
						    Pos.Y == Min.Y || Pos.Y == Max.Y || 
						    Pos.Z == Min.Z || Pos.Z == Max.Z);
		
		if (bOnBoundary)
		{
			BoundaryVoxels++;
		}
	}

	// If > 90% are boundary, it's a shell
	float BoundaryRatio = (float)BoundaryVoxels / (float)VoxelPositions.Num();
	return BoundaryRatio > 0.9f;
}
