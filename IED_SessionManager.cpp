#include "IED_SessionManager.h"
#include "Kismet/GameplayStatics.h"

UIED_SessionManager::UIED_SessionManager()
{
}

void UIED_SessionManager::StartNewGame(FName LevelName)
{
	if (LevelName.IsNone()) return;

	UE_LOG(LogTemp, Log, TEXT("Session: Starting new singleplayer run on level %s"), *LevelName.ToString());
	UGameplayStatics::OpenLevel(this, LevelName);
}

void UIED_SessionManager::LoadGame(FString SlotName)
{
	UE_LOG(LogTemp, Log, TEXT("Session: Loading save slot %s"), *SlotName);
	// TODO: Load logic
}
