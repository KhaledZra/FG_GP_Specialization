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

// Smart object total score and reasoning
USTRUCT(BlueprintType)
struct GP_SPECIALIZATION_API FFuzzyObjectScore
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadOnly, Category = "Fuzzy Logic")
    FSmartObjectAdvertisement Advertisement;

    UPROPERTY(BlueprintReadOnly, Category = "Fuzzy Logic")
    float TotalScore = 0.0f;

    UPROPERTY(BlueprintReadOnly, Category = "Fuzzy Logic")
    TArray<FFuzzyNeedScore> NeedScores;

    UPROPERTY(BlueprintReadOnly, Category = "Fuzzy Logic")
    bool bIsEligible = false;

    UPROPERTY(BlueprintReadOnly, Category = "Fuzzy Logic")
    FString ExclusionReason;
};

// Result and debug data
USTRUCT(BlueprintType)
struct GP_SPECIALIZATION_API FFuzzyResult
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadOnly, Category = "Fuzzy Logic")
    bool bHasSelection = false;

    UPROPERTY(BlueprintReadOnly, Category = "Fuzzy Logic")
    FSmartObjectAdvertisement SelectedObject;

    UPROPERTY(BlueprintReadOnly, Category = "Fuzzy Logic")
    float SelectedScore = 0.0f;

    UPROPERTY(BlueprintReadOnly, Category = "Fuzzy Logic")
    TArray<FFuzzyObjectScore> AllObjectScores;

    UPROPERTY(BlueprintReadOnly, Category = "Fuzzy Logic")
    FString StatusMessage;
};
