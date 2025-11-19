#include "IED_PlayerCharacter.h"
#include "IED_SpellCasterComponent.h"
#include "IED_PlayerState.h"
#include "GameFramework/CharacterMovementComponent.h"

AIED_PlayerCharacter::AIED_PlayerCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	// Create spell caster component
	SpellCaster = CreateDefaultSubobject<UIED_SpellCasterComponent>(TEXT("SpellCaster"));

	// Default stats
	MaxHealth = 100.0f;
	Health = MaxHealth;
	Level = 1;
}

void AIED_PlayerCharacter::BeginPlay()
{
	Super::BeginPlay();
}

void AIED_PlayerCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AIED_PlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	// Bind spell casting to left mouse or a key
	PlayerInputComponent->BindAction("CastSpell", IE_Pressed, this, &AIED_PlayerCharacter::CastSpell);
	PlayerInputComponent->BindAction("OpenSpellGrid", IE_Pressed, this, &AIED_PlayerCharacter::OpenSpellGrid);
}

void AIED_PlayerCharacter::CastSpell()
{
	if (SpellCaster)
	{
		SpellCaster->CastCurrentSpell();
	}
}

void AIED_PlayerCharacter::OpenSpellGrid()
{
	// This will be handled by the PlayerController's ToggleSpellGrid
	UE_LOG(LogTemp, Log, TEXT("Player requested spell grid (handled by controller)"));
}

bool AIED_PlayerCharacter::TakeDamage(float DamageAmount, AActor* DamageSource)
{
	Health -= DamageAmount;
	UE_LOG(LogTemp, Warning, TEXT("Player took %f damage. Health: %f/%f"), DamageAmount, Health, MaxHealth);

	if (Health <= 0.0f)
	{
		Health = 0.0f;
		
		// Check for permadeath
		AIED_PlayerState* PS = GetPlayerState<AIED_PlayerState>();
		if (PS && PS->bIsHardcore)
		{
			PS->HandleHardcoreDeath();
		}

		UE_LOG(LogTemp, Error, TEXT("Player died!"));
		return true;
	}

	return false;
}
