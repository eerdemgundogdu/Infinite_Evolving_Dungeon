#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "IED_VoxelGrid.h"
#include "IED_SpellCasterComponent.generated.h"

class AIED_DynamicSpell;

/**
 * Component responsible for managing the player's spell casting.
 * Maintains the voxel grid, compiles spells, and spawns projectiles.
 */
UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class UIED_SpellCasterComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	UIED_SpellCasterComponent();

	// The voxel grid used for spell engineering.
	UPROPERTY(BlueprintReadOnly, Category = "IED|Spellcraft")
	UIED_VoxelGrid* VoxelGrid;

	// The class to spawn when casting a spell.
	UPROPERTY(EditDefaultsOnly, Category = "IED|Spellcraft")
	TSubclassOf<AIED_DynamicSpell> SpellProjectileClass;

	// Cooldown between casts (seconds).
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "IED|Spellcraft")
	float CastCooldown;

	/**
	 * Compiles the current voxel grid and spawns a spell projectile.
	 * Returns true if cast was successful.
	 */
	UFUNCTION(BlueprintCallable, Category = "IED|Spellcraft")
	bool CastCurrentSpell();

	/**
	 * Returns the voxel grid for UI manipulation.
	 */
	UFUNCTION(BlueprintCallable, Category = "IED|Spellcraft")
	UIED_VoxelGrid* GetVoxelGrid() const { return VoxelGrid; }

protected:
	virtual void BeginPlay() override;

private:
	float LastCastTime;
	
	// Helper to get spawn location for projectiles.
	FVector GetSpellSpawnLocation() const;
	FRotator GetSpellSpawnRotation() const;
};
