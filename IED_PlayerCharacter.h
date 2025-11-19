#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "IED_PlayerCharacter.generated.h"

class UIED_SpellCasterComponent;
class AIED_CompanionBase;

/**
 * The player's avatar in the dungeon.
 * Handles movement, spell casting, and companion management.
 */
UCLASS()
class AIED_PlayerCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AIED_PlayerCharacter();

	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	// The spell casting component that manages voxel grid and spell execution.
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "IED|Combat")
	UIED_SpellCasterComponent* SpellCaster;

	// Reference to the player's companion.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "IED|Companion")
	AIED_CompanionBase* Companion;

	// Current health. When it reaches 0, trigger permadeath check.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "IED|Stats")
	float Health;

	// Maximum health.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "IED|Stats")
	float MaxHealth;

	// Player level, used for difficulty scaling.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "IED|Stats")
	int32 Level;

	// Applies damage to this character. Returns true if death occurred.
	UFUNCTION(BlueprintCallable, Category = "IED|Combat")
	bool TakeDamage(float DamageAmount, AActor* DamageSource);

protected:
	virtual void BeginPlay() override;

private:
	// Input handlers
	void CastSpell();
	void OpenSpellGrid();
};
