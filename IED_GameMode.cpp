#include "IED_GameMode.h"
#include "GameFramework/PlayerState.h"
#include "Kismet/GameplayStatics.h"

AIED_GameMode::AIED_GameMode()
{
}

void AIED_GameMode::SaveFloorState()
{
	// TODO: Serialize to SaveGame
	UE_LOG(LogTemp, Log, TEXT("Floor State Saved."));
}
