#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "IED_EnemyController.generated.h"

UCLASS()
class AIED_EnemyController : public AAIController
{
	GENERATED_BODY()
	
public:
	AIED_EnemyController();

protected:
	virtual void OnPossess(APawn* InPawn) override;
	virtual void Tick(float DeltaTime) override;

private:
	UPROPERTY()
	AActor* PlayerTarget;
	
	float AttackRange;
};