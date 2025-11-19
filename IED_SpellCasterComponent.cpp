#include "IED_SpellCasterComponent.h"
#include "IED_DynamicSpell.h"
#include "GameFramework/Character.h"
#include "GameFramework/PlayerController.h"
#include "Camera/CameraComponent.h"
#include "Kismet/GameplayStatics.h"

UIED_SpellCasterComponent::UIED_SpellCasterComponent()
{
	PrimaryComponentTick.bCanEverTick = false;

	// Create the voxel grid
	VoxelGrid = CreateDefaultSubobject<UIED_VoxelGrid>(TEXT("VoxelGrid"));

	CastCooldown = 0.5f;
	LastCastTime = -999.0f;
}

void UIED_SpellCasterComponent::BeginPlay()
{
	Super::BeginPlay();
}

bool UIED_SpellCasterComponent::CastCurrentSpell()
{
	float CurrentTime = GetWorld()->GetTimeSeconds();
	if (CurrentTime - LastCastTime < CastCooldown)
	{
		UE_LOG(LogTemp, Warning, TEXT("Spell on cooldown. Wait %.2f seconds."), CastCooldown - (CurrentTime - LastCastTime));
		return false;
	}

	if (!VoxelGrid || !SpellProjectileClass)
	{
		UE_LOG(LogTemp, Error, TEXT("SpellCaster: Missing VoxelGrid or SpellProjectileClass!"));
		return false;
	}

	FSpellPayload Payload = VoxelGrid->CompileSpell();

	if (Payload.Shape == ESpellShape::Unknown)
	{
		UE_LOG(LogTemp, Warning, TEXT("Spell compilation failed: Unknown shape."));
		return false;
	}

	FVector SpawnLocation = GetSpellSpawnLocation();
	FRotator SpawnRotation = GetSpellSpawnRotation();

	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = GetOwner();
	SpawnParams.Instigator = Cast<APawn>(GetOwner());

	AIED_DynamicSpell* Spell = GetWorld()->SpawnActor<AIED_DynamicSpell>(
		SpellProjectileClass,
		SpawnLocation,
		SpawnRotation,
		SpawnParams
	);

	if (Spell)
	{
		Spell->InitializeSpell(Payload);
		LastCastTime = CurrentTime;
		UE_LOG(LogTemp, Log, TEXT("Spell cast! Damage: %.1f, Shape: %d"), Payload.BaseDamage, (int32)Payload.Shape);
		return true;
	}

	return false;
}

FVector UIED_SpellCasterComponent::GetSpellSpawnLocation() const
{
	AActor* Owner = GetOwner();
	if (!Owner) return FVector::ZeroVector;

	// Spawn slightly in front of the character
	FVector ForwardVector = Owner->GetActorForwardVector();
	FVector OwnerLocation = Owner->GetActorLocation();
	
	return OwnerLocation + (ForwardVector * 100.0f) + FVector(0, 0, 50.0f);
}

FRotator UIED_SpellCasterComponent::GetSpellSpawnRotation() const
{
	AActor* Owner = GetOwner();
	if (!Owner) return FRotator::ZeroRotator;

	// Get player controller to use camera rotation
	APlayerController* PC = Cast<APlayerController>(Cast<APawn>(Owner)->GetController());
	if (PC)
	{
		FVector CameraLocation;
		FRotator CameraRotation;
		PC->GetPlayerViewPoint(CameraLocation, CameraRotation);
		return CameraRotation;
	}

	return Owner->GetActorRotation();
}
