#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "GP_Specialization/Public/SmartObjects/SmartObjectTypes.h"
#include "FuzzyLogicTypes.generated.h"

// Input data needed by the calculator.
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

// Advertised need effect.
USTRUCT(BlueprintType)
struct GP_SPECIALIZATION_API FFuzzyNeedScore
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadOnly, Category = "Fuzzy Logic")
    FGameplayTag NeedTag;

    UPROPERTY(BlueprintReadOnly, Category = "Fuzzy Logic")
    float CurrentValue = 0.0f;

    UPROPERTY(BlueprintReadOnly, Category = "Fuzzy Logic")
    float Urgency = 0.0f;

    UPROPERTY(BlueprintReadOnly, Category = "Fuzzy Logic")
    float AdvertisedGain = 0.0f;

    UPROPERTY(BlueprintReadOnly, Category = "Fuzzy Logic")
    float UsefulGain = 0.0f;

    UPROPERTY(BlueprintReadOnly, Category = "Fuzzy Logic")
    float Contribution = 0.0f;
};