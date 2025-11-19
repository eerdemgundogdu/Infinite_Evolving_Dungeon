#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "IED_VoxelTypes.h"
#include "IED_GeneticItem.h"
#include "IED_InventoryComponent.generated.h"

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class UIED_InventoryComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	UIED_InventoryComponent();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Inventory")
	TMap<EVoxelType, int32> VoxelStorage;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Inventory")
	TArray<UIED_GeneticItem*> GeneticItems;

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	void AddVoxel(EVoxelType Type, int32 Amount);

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	bool ConsumeVoxel(EVoxelType Type, int32 Amount);

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	void AddGeneticItem(UIED_GeneticItem* NewItem);
};