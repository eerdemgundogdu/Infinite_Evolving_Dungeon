#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "IED_VoxelGrid.h"
#include "IED_SpellGridWidget.generated.h"

/**
 * Base class for the Voxel Crafting UI.
 * Handles data binding for the grid slots.
 */
UCLASS()
class UIED_SpellGridWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	// The Voxel Grid data to display.
	UPROPERTY(BlueprintReadWrite, Category = "IED|UI")
	UIED_VoxelGrid* TargetGrid;

	// Called when the player clicks "Compile".
	UFUNCTION(BlueprintCallable, Category = "IED|UI")
	void CompileSpell();

	// Event for BP to play animations (e.g., Success Flash).
	UFUNCTION(BlueprintImplementableEvent, Category = "IED|UI")
	void OnSpellCompiled(bool bSuccess);
};
