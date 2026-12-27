#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "GP_Specialization/Public/SmartObjects/SmartObjectTypes.h"
#include "FuzzyLogicTypes.generated.h"

// Snapshot of the data needed by the calculator.
USTRUCT(BlueprintType)
struct GP_SPECIALIZATION_API FFuzzyInput
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadWrite, Category = "Fuzzy Logic")
    TMap<FGameplayTag, float> NeedValues;

    UPROPERTY(BlueprintReadWrite, Category = "Fuzzy Logic")
    TArray<FSmartObjectAdvertisement> SmartObjects;

    UPROPERTY(BlueprintReadWrite, Category = "Fuzzy Logic")
    FGameplayTagContainer OwnedTags;
};
