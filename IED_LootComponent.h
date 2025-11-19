#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "IED_PlayerState.h"
#include "IED_LootComponent.generated.h"

/**
 * Component responsible for determining loot drops based on the player's "Worthiness".
 * Enforces the "Status-Based Permadeath" mechanic by restricting loot tables.
 */
UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class UIED_LootComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	UIED_LootComponent();

	/**
	 * Generates loot for the given player.
	 * Checks the bIsHardcore flag to decide between Ancient and Standard tables.
	 */
	UFUNCTION(BlueprintCallable, Category = "IED|Loot")
	void GenerateLoot(AIED_PlayerState* PlayerState);

protected:
	/** 
	 * High-tier loot table. Only accessible if bIsHardcore is true. 
	 * Contains Ancient and Legendary items.
	 */
	UPROPERTY(EditDefaultsOnly, Category = "IED|Loot")
	UDataTable* DT_Loot_Ancient;

	/** 
	 * Standard loot table. Used for "Unworthy" players.
	 * Contains basic resources and common gear.
	 */
	UPROPERTY(EditDefaultsOnly, Category = "IED|Loot")
	UDataTable* DT_Loot_Standard;
};
