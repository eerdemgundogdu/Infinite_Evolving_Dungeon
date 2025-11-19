#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "IED_PlayerController.generated.h"

/**
 * Manages Input and UI state.
 * The bridge between the player's hands and the game world.
 */
UCLASS()
class AIED_PlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	AIED_PlayerController();

	// Toggles the Spell Grid UI (Voxel Crafting).
	UFUNCTION(BlueprintCallable, Category = "IED|UI")
	void ToggleSpellGrid();

protected:
	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;

	// The Widget class to spawn for the Spell Grid.
	UPROPERTY(EditDefaultsOnly, Category = "IED|UI")
	TSubclassOf<class UUserWidget> SpellGridClass;

	// The active instance of the Spell Grid.
	UPROPERTY()
	class UUserWidget* SpellGridInstance;
};
