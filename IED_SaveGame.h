#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "IED_SaveGame.generated.h"

/**
 * Represents a single character slot in the save file.
 */
USTRUCT(BlueprintType)
struct FCharacterSlot
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite)
	FString CharacterName;

	// The most important flag. If false, this character is "Unworthy".
	UPROPERTY(BlueprintReadWrite)
	bool bIsHardcore;

	UPROPERTY(BlueprintReadWrite)
	int32 Level;

	UPROPERTY(BlueprintReadWrite)
	FString LastPlayedDate;
};

/**
 * SaveGame object to manage character slots and global progress.
 * Handles the persistence of "The Fall" and "Soul-Bound" data.
 */
UCLASS()
class UIED_SaveGame : public USaveGame
{
	GENERATED_BODY()

public:
	UIED_SaveGame();

	UPROPERTY(VisibleAnywhere, Category = "Basic")
	FString SaveSlotName;

	UPROPERTY(VisibleAnywhere, Category = "Basic")
	uint32 UserIndex;

	// List of all created characters.
	UPROPERTY(BlueprintReadWrite, Category = "IED|Save")
	TArray<FCharacterSlot> CharacterSlots;
};
