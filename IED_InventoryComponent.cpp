#include "IED_InventoryComponent.h"

UIED_InventoryComponent::UIED_InventoryComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UIED_InventoryComponent::AddVoxel(EVoxelType Type, int32 Amount)
{
	if (Amount <= 0) return;

	if (VoxelStorage.Contains(Type))
	{
		VoxelStorage[Type] += Amount;
	}
	else
	{
		VoxelStorage.Add(Type, Amount);
	}
}

bool UIED_InventoryComponent::ConsumeVoxel(EVoxelType Type, int32 Amount)
{
	if (!VoxelStorage.Contains(Type) || VoxelStorage[Type] < Amount)
	{
		return false;
	}

	VoxelStorage[Type] -= Amount;
	return true;
}

void UIED_InventoryComponent::AddGeneticItem(UIED_GeneticItem* NewItem)
{
	if (NewItem)
	{
		GeneticItems.Add(NewItem);
	}
}