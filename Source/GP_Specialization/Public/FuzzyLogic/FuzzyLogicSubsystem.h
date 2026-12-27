#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "GP_Specialization/Public/FuzzyLogic/FuzzyLogicTypes.h"
#include "FuzzyLogicSubsystem.generated.h"

class AActor;

UCLASS(BlueprintType)
class GP_SPECIALIZATION_API UFuzzyLogicSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	// Returns a recommendation; does not claim or interact with the smart object, can return null
	UFUNCTION(BlueprintCallable, Category = "Fuzzy Logic")
	FFuzzyResult EvaluateNextObject(AActor* Adventurer);
};
