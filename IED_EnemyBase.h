#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "IED_VoxelTypes.h"
#include "IED_EnemyBase.generated.h"

/**
 * Base class for all enemies in the dungeon.
 * Handles health, damage reception, and death.
 */
UCLASS()
class AIED_EnemyBase : public ACharacter
{
	GENERATED_BODY()

public:
	AIED_EnemyBase();

	virtual void Tick(float DeltaTime) override;

	// Current health.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "IED|Stats")
	float Health;

	// Maximum health.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "IED|Stats")
	float MaxHealth;

	// Threat cost for the Game Director's budget.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "IED|AI")
	float ThreatCost;

	// Override to handle damage from spells and other sources.
	virtual float TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser) override;

protected:
	virtual void BeginPlay() override;

	UFUNCTION(BlueprintNativeEvent, Category = "IED|Combat")
	void OnDeath();
	virtual void OnDeath_Implementation();

public:
	UFUNCTION(BlueprintCallable, Category = "Combat")
	void ApplyElementalStatus(EVoxelType ElementType, float Duration, float DamagePerTick);

protected:
	FTimerHandle StatusTimerHandle;

};
