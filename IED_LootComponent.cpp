#include "IED_LootComponent.h"
#include "Engine/DataTable.h"

UIED_LootComponent::UIED_LootComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UIED_LootComponent::GenerateLoot(AIED_PlayerState* PlayerState)
{
	if (!PlayerState)
	{
		UE_LOG(LogTemp, Error, TEXT("Loot Generation Failed: Null PlayerState."));
		return;
	}

	UDataTable* SelectedTable = nullptr;

	// The core check: Is the player still worthy of Ancient Loot?
	if (PlayerState->bIsHardcore)
	{
		SelectedTable = DT_Loot_Ancient;
		UE_LOG(LogTemp, Log, TEXT("Loot System: Player is HARDCORE. Accessing ANCIENT loot table."));
	}
	else
	{
		SelectedTable = DT_Loot_Standard;
		UE_LOG(LogTemp, Log, TEXT("Loot System: Player is UNWORTHY. Accessing STANDARD loot table."));
	}

	if (SelectedTable)
	{
		// TODO: Implement the actual row selection logic here.
		// For now, we confirm the table selection.
		UE_LOG(LogTemp, Log, TEXT("Loot Table Selected: %s"), *SelectedTable->GetName());
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Loot System Error: Selected Loot Table is missing! Check Blueprint assignments."));
	}
}
