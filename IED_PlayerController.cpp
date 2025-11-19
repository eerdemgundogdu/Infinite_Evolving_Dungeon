#include "IED_PlayerController.h"
#include "Blueprint/UserWidget.h"

AIED_PlayerController::AIED_PlayerController()
{
	// Default to Game Mode (Control Character).
	bShowMouseCursor = false;
}

void AIED_PlayerController::BeginPlay()
{
	Super::BeginPlay();
}

void AIED_PlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	// Bind "Tab" or "I" to toggle the grid.
	InputComponent->BindAction("ToggleSpellGrid", IE_Pressed, this, &AIED_PlayerController::ToggleSpellGrid);
}

void AIED_PlayerController::ToggleSpellGrid()
{
	if (!SpellGridClass) return;

	// Create the widget if it doesn't exist.
	if (!SpellGridInstance)
	{
		SpellGridInstance = CreateWidget<UUserWidget>(this, SpellGridClass);
	}

	if (SpellGridInstance)
	{
		if (SpellGridInstance->IsInViewport())
		{
			// Hide Grid. Return to Game Mode.
			SpellGridInstance->RemoveFromParent();
			bShowMouseCursor = false;
			SetInputMode(FInputModeGameOnly());
			UE_LOG(LogTemp, Log, TEXT("UI: Closing Spell Grid."));
		}
		else
		{
			// Show Grid. Switch to UI Mode.
			SpellGridInstance->AddToViewport();
			bShowMouseCursor = true;
			SetInputMode(FInputModeGameAndUI());
			UE_LOG(LogTemp, Log, TEXT("UI: Opening Spell Grid."));
		}
	}
}
