#include "IED_DynamicSpell.h"
#include "IED_EnemyBase.h"
#include "Components/SphereComponent.h"
#include "Kismet/GameplayStatics.h"
#include "DrawDebugHelpers.h"

AIED_DynamicSpell::AIED_DynamicSpell()
{
	PrimaryActorTick.bCanEverTick = false;

	// Standard projectile setup
	CollisionSphere = CreateDefaultSubobject<USphereComponent>(TEXT("CollisionSphere"));
	CollisionSphere->InitSphereRadius(15.0f);
	CollisionSphere->SetCollisionProfileName(TEXT("Projectile"));
	RootComponent = CollisionSphere;

	SpellMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("SpellMesh"));
	SpellMesh->SetupAttachment(CollisionSphere);
	SpellMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMovement"));
	ProjectileMovement->InitialSpeed = 0.f;
	ProjectileMovement->MaxSpeed = 0.f;
	ProjectileMovement->bRotationFollowsVelocity = true;
	ProjectileMovement->bShouldBounce = false;

	MaxLifetime = 10.0f;
	bHasDealtDamage = false;
}

void AIED_DynamicSpell::BeginPlay()
{
	Super::BeginPlay();

	CollisionSphere->OnComponentHit.AddDynamic(this, &AIED_DynamicSpell::OnSpellHit);
	SetLifeSpan(MaxLifetime);
}

void AIED_DynamicSpell::InitializeSpell(FSpellPayload Payload)
{
	CurrentPayload = Payload;

	// Configure movement based on the Shape detected by the Voxel Grid.
	// Configure movement based on the Shape detected by the Voxel Grid.
	switch (Payload.Shape)
	{
	case ESpellShape::Projectile:
		// Spear-like: fast, no gravity
		ProjectileMovement->InitialSpeed = 2000.f;
		ProjectileMovement->MaxSpeed = 2000.f;
		ProjectileMovement->ProjectileGravityScale = 0.f;
		break;

	case ESpellShape::AOE:
		// Grenade-like: arced, bounces
		ProjectileMovement->InitialSpeed = 1000.f;
		ProjectileMovement->MaxSpeed = 1000.f;
		ProjectileMovement->ProjectileGravityScale = 1.0f;
		ProjectileMovement->bShouldBounce = true;
		break;

	default:
		// Fizzle
		ProjectileMovement->InitialSpeed = 500.f;
		ProjectileMovement->MaxSpeed = 500.f;
		UE_LOG(LogTemp, Warning, TEXT("Spell Initialized: UNSTABLE Mode."));
		break;
	}

	// TODO: Set the material of the SpellMesh based on Payload.PrimaryElement.
}

void AIED_DynamicSpell::OnSpellHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	if (bHasDealtDamage || !OtherActor || OtherActor == GetOwner())
	{
		return;
	}

	bHasDealtDamage = true;

	if (CurrentPayload.Shape == ESpellShape::AOE)
	{
		TriggerAOEExplosion();
	}
	else
	{
		ApplyDamageToTarget(OtherActor);
	}

	// Destroy the projectile
	Destroy();
}

void AIED_DynamicSpell::ApplyDamageToTarget(AActor* Target)
{
	if (!Target) return;

	UGameplayStatics::ApplyDamage(Target, CurrentPayload.BaseDamage, GetInstigatorController(), this, UDamageType::StaticClass());

	AIED_EnemyBase* Enemy = Cast<AIED_EnemyBase>(Target);
	if (Enemy)
	{
		if (CurrentPayload.PrimaryElement == EVoxelType::Fire)
		{
			Enemy->ApplyElementalStatus(EVoxelType::Fire, 5.0f, 5.0f);
		}
	}
}

void AIED_DynamicSpell::TriggerAOEExplosion()
{
	FVector ExplosionLocation = GetActorLocation();
	float ExplosionRadius = 300.0f;

	// Visual debug
	DrawDebugSphere(GetWorld(), ExplosionLocation, ExplosionRadius, 12, FColor::Orange, false, 2.0f);

	// Find all actors in radius
	TArray<FHitResult> HitResults;
	FCollisionShape Sphere = FCollisionShape::MakeSphere(ExplosionRadius);
	
	bool bHit = GetWorld()->SweepMultiByChannel(
		HitResults,
		ExplosionLocation,
		ExplosionLocation,
		FQuat::Identity,
		ECC_Pawn,
		Sphere
	);

	if (bHit)
	{
		for (const FHitResult& Hit : HitResults)
		{
			AActor* HitActor = Hit.GetActor();
			if (HitActor && HitActor != GetOwner())
			{
				// Distance falloff
				float Distance = FVector::Dist(ExplosionLocation, HitActor->GetActorLocation());
				float DamageFalloff = 1.0f - (Distance / ExplosionRadius);
				float FinalDamage = CurrentPayload.BaseDamage * DamageFalloff;

				ApplyDamageToTarget(HitActor);
				UE_LOG(LogTemp, Log, TEXT("AOE hit %s for %.1f damage (falloff: %.2f)"), *HitActor->GetName(), FinalDamage, DamageFalloff);
			}
		}
	}

	UE_LOG(LogTemp, Warning, TEXT("AOE Explosion at %s! Radius: %.1f"), *ExplosionLocation.ToString(), ExplosionRadius);
}
