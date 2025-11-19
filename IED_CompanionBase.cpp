#include "IED_CompanionBase.h"
#include "IED_GeneticItem.h"

AIED_CompanionBase::AIED_CompanionBase()
{
	PrimaryActorTick.bCanEverTick = true;

	// Default to Body (Qilin)
	CurrentElement = ECompanionElement::Body;
	CurrentTargetEnemy = nullptr;
}

void AIED_CompanionBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AIED_CompanionBase::ProcessEvolution(UIED_GeneticItem* GeneticItem)
{
	if (!GeneticItem)
	{
		UE_LOG(LogTemp, Error, TEXT("Genetics: Null DNA provided"));
		return;
	}

	// Roll for mutation
	float Roll = FMath::FRand();

	if (Roll <= GeneticItem->MutationChance)
	{
		// Success
		if (GeneticItem->ElementID >= 0 && GeneticItem->ElementID <= 4)
		{
			CurrentElement = static_cast<ECompanionElement>(GeneticItem->ElementID);
			UE_LOG(LogTemp, Warning, TEXT("EVOLUTION: Mutated to Element ID %d"), (int32)CurrentElement);
			
			// TODO: VFX and Mesh swap
		}
		else
		{
			UE_LOG(LogTemp, Error, TEXT("Genetics: Invalid Element ID %d"), GeneticItem->ElementID);
		}
	}
	else
	{
		// Failed - absorb stats instead
		UE_LOG(LogTemp, Display, TEXT("Evolution failed. Absorbing stats."));
		ApplyHybridStats(GeneticItem->StatModifier);
	}
}

void AIED_CompanionBase::ActivateAbility(FGameplayTag AbilityTag)
{
	UE_LOG(LogTemp, Log, TEXT("Companion: Ability [%s]"), *AbilityTag.ToString());
	// TODO: GAS integration
}

void AIED_CompanionBase::ApplyHybridStats(float Modifier)
{
	UE_LOG(LogTemp, Log, TEXT("Companion stats buffed by: %f"), Modifier);
}