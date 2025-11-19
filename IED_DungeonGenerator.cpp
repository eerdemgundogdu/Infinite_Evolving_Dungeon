#include "IED_DungeonGenerator.h"

AIED_DungeonGenerator::AIED_DungeonGenerator()
{
	PrimaryActorTick.bCanEverTick = false;
}

void AIED_DungeonGenerator::BeginPlay()
{
	Super::BeginPlay();
}

void AIED_DungeonGenerator::GenerateDungeon(int32 Seed, int32 RoomCount)
{
	Layout.Empty();
	
	// Seed RNG for deterministic layouts (Soul-Bound)
	FMath::RandInit(Seed);

	FIntVector CurrentPos = FIntVector::ZeroValue;
	AddRoom(CurrentPos, true); // Start room

	int32 RoomsCreated = 1;
	int32 MaxIterations = RoomCount * 3;
	int32 Iterations = 0;

	UE_LOG(LogTemp, Log, TEXT("DungeonGen: Starting walk. Seed: %d"), Seed);

	while (RoomsCreated < RoomCount && Iterations < MaxIterations)
	{
		Iterations++;

		// Random Walk (N, S, E, W)
		int32 Dir = FMath::RandRange(0, 3);
		FIntVector NextPos = CurrentPos;

		switch (Dir)
		{
		case 0: NextPos.X += 1; break;
		case 1: NextPos.X -= 1; break;
		case 2: NextPos.Y += 1; break;
		case 3: NextPos.Y -= 1; break;
		}

		if (IsValidPosition(NextPos))
		{
			CurrentPos = NextPos;
			
			if (!Layout.Contains(CurrentPos))
			{
				AddRoom(CurrentPos, false);
				RoomsCreated++;
			}
		}
	}

	UE_LOG(LogTemp, Log, TEXT("DungeonGen: Complete. Rooms: %d"), Layout.Num());
}

void AIED_DungeonGenerator::AddRoom(FIntVector Pos, bool bMain)
{
	Layout.Add(Pos, FRoomData(Pos, bMain));
	
	// Verify spacing
	FVector WorldPos = GetWorldPosition(Pos);
	UE_LOG(LogTemp, Log, TEXT("Added Room Grid[%d, %d] -> World[%f, %f]"), Pos.X, Pos.Y, WorldPos.X, WorldPos.Y);
}

bool AIED_DungeonGenerator::IsValidPosition(FIntVector Pos)
{
	// 20x20 bounds
	return FMath::Abs(Pos.X) <= 10 && FMath::Abs(Pos.Y) <= 10;
}
