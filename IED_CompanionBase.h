#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "IED_GeneticItem.h"
#include "GameplayTagContainer.h"
#include "IED_CompanionBase.generated.h"

/**
 * Defines the elemental archetype of the Companion.
 * Based on the Five Elements (Wu Xing) + Body.
 */
UENUM(BlueprintType)
enum class ECompanionElement : uint8
{
	Body UMETA(DisplayName = "Body (Physical/Qilin)"),
	Life UMETA(DisplayName = "Life (Healing/Azure Dragon)"),
	Earth UMETA(DisplayName = "Earth (Tank/White Tiger)"),
	Fire UMETA(DisplayName = "Fire (DPS/Vermilion Bird)"),
	Water UMETA(DisplayName = "Water (CC/Black Tortoise)")
};

/**
 * The base class for the player's Soul-Bound Companion.
 * Handles genetic evolution, elemental switching, and ability execution.
 */
UCLASS()
class AIED_CompanionBase : public ACharacter
{
	GENERATED_BODY()

public:
	AIED_CompanionBase();

	virtual void Tick(float DeltaTime) override;

	/** The current elemental form of the companion. Determines mesh and abilities. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "IED|Genetics")
	ECompanionElement CurrentElement;

	/** The enemy currently targeted by the AI. Set by the Controller or Player command. */
	UPROPERTY(BlueprintReadWrite, Category = "IED|AI")
	AActor* CurrentTargetEnemy;

	/**
	 * Attempts to evolve the companion using the provided Genetic Item.
	 * Uses RNG based on the item's MutationChance.
	 */
	UFUNCTION(BlueprintCallable, Category = "IED|Genetics")
	void ProcessEvolution(UIED_GeneticItem* GeneticItem);

	/**
	 * Triggers a specific ability (e.g., Ultimate) identified by a Gameplay Tag.
	 * Allows for flexible ability mapping without hardcoding function names.
	 */
	UFUNCTION(BlueprintCallable, Category = "IED|Combat")
	void ActivateAbility(FGameplayTag AbilityTag);

protected:
	/** 
	 * Called when evolution fails or when applying a hybrid buff.
	 * Increases base stats slightly to provide some progression.
	 */
	void ApplyHybridStats(float Modifier);
};