#include "IED_PlayerState.h"

AIED_PlayerState::AIED_PlayerState()
{
	bIsHardcore = true;
	ThreatLevel = 100;
}

void AIED_PlayerState::HandleHardcoreDeath()
{
	if (!bIsHardcore) return;

	// The Fall: Strip elite status
	bIsHardcore = false;

	// Punishment: Reduce threat/challenge
	ThreatLevel = FMath::Max(0, ThreatLevel / 2);

	UE_LOG(LogTemp, Warning, TEXT("IED: The Fall occurred. Player is UNWORTHY. Threat reduced to %d."), ThreatLevel);
	
	if (OnCharacterDeath.IsBound())
	{
		OnCharacterDeath.Broadcast(this);
	}
}