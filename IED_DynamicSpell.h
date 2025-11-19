#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "IED_VoxelTypes.h"
#include "IED_DynamicSpell.generated.h"

/**
 * The physical manifestation of a compiled spell.
 * Behavior is determined by the FSpellPayload received from the Voxel Grid.
 */
UCLASS()
class AIED_DynamicSpell : public AActor
{
	GENERATED_BODY()
	
public:	
	AIED_DynamicSpell();

	/**
	 * Configures this spell based on the compiled voxel data.
	 * Must be called immediately after spawning.
	 */
	UFUNCTION(BlueprintCallable, Category = "IED|Spellcraft")
	void InitializeSpell(FSpellPayload Payload);

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "IED|Components")
	UStaticMeshComponent* SpellMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "IED|Components")
	UProjectileMovementComponent* ProjectileMovement;

	// Collision sphere for detecting hits
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "IED|Components")
	class USphereComponent* CollisionSphere;

	FSpellPayload CurrentPayload;

	// Lifetime before auto-destroy (seconds)
	UPROPERTY(EditDefaultsOnly, Category = "IED|Spellcraft")
	float MaxLifetime;

	// Has this spell already hit something?
	bool bHasDealtDamage;

private:
	UFUNCTION()
	void OnSpellHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);

	void ApplyDamageToTarget(AActor* Target);
	void TriggerAOEExplosion();
};
