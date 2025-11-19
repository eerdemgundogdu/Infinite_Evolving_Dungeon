#include "IED_EnemyBase.h"
#include "IED_GeneticItem.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/TimerManager.h"

AIED_EnemyBase::AIED_EnemyBase()
{
	PrimaryActorTick.bCanEverTick = true;

	MaxHealth = 50.0f;
	Health = MaxHealth;
	ThreatCost = 10.0f;
}

void AIED_EnemyBase::BeginPlay()
{
	Super::BeginPlay();
}

void AIED_EnemyBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

float AIED_EnemyBase::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	float ActualDamage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);

	Health -= ActualDamage;
	UE_LOG(LogTemp, Log, TEXT("%s took %.1f damage. Health: %.1f/%.1f"), *GetName(), ActualDamage, Health, MaxHealth);

	if (Health <= 0.0f)
	{
		Health = 0.0f;
		OnDeath();
	}

	return ActualDamage;
}

void AIED_EnemyBase::OnDeath_Implementation()
{
	UE_LOG(LogTemp, Warning, TEXT("%s died!"), *GetName());

	// TODO: Drop genetic material, XP, etc.
	
	SetLifeSpan(2.0f);
}

void AIED_EnemyBase::ApplyElementalStatus(EVoxelType ElementType, float Duration, float DamagePerTick)
{
	if (ElementType == EVoxelType::Fire)
	{
		GetWorld()->GetTimerManager().SetTimer(StatusTimerHandle, [this, DamagePerTick]()
		{
			this->TakeDamage(DamagePerTick, FDamageEvent(), nullptr, nullptr);
		}, 1.0f, true);

		FTimerHandle EndTimer;
		GetWorld()->GetTimerManager().SetTimer(EndTimer, [this]()
		{
			GetWorld()->GetTimerManager().ClearTimer(StatusTimerHandle);
		}, Duration, false);
	}
}