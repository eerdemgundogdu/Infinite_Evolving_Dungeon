#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "IED_GeneticItem.generated.h"

/**
 * Represents a strand of DNA harvested from a fallen enemy.
 * Used to evolve the Companion, potentially changing its element or boosting its stats.
 */
UCLASS(Blueprintable, BlueprintType)
class UIED_GeneticItem : public UObject
{
	GENERATED_BODY()

public:
	/** 
	 * The elemental essence contained in this DNA.
	 * 0: Body (Physical), 1: Life, 2: Earth, 3: Fire, 4: Water.
	 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Genetics")
	int32 ElementID;

	/** 
	 * The probability (0.0 to 1.0) that this DNA will successfully mutate the Companion.
	 * Higher rarity items usually have higher mutation chances.
	 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Genetics")
	float MutationChance;

	/** 
	 * If mutation fails, or if this is a hybrid item, this modifier is applied to the Companion's base stats.
	 * Ensures that even a failed evolution isn't a total waste.
	 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Genetics")
	float StatModifier;
};
