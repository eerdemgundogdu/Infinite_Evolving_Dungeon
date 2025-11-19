#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "IED_GeneticItem.h"
#include "IED_EvolutionWidget.generated.h"

/**
 * Base class for the Companion Evolution UI.
 * Displays available mutations and handles selection.
 */
UCLASS()
class UIED_EvolutionWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	// List of DNA items available for mutation.
	UPROPERTY(BlueprintReadWrite, Category = "IED|UI")
	TArray<UIED_GeneticItem*> AvailableMutations;

	// Called when player selects a DNA strand.
	UFUNCTION(BlueprintCallable, Category = "IED|UI")
	void SelectMutation(UIED_GeneticItem* SelectedItem);

	// Event for BP to update the visual list.
	UFUNCTION(BlueprintImplementableEvent, Category = "IED|UI")
	void RefreshList();
};
