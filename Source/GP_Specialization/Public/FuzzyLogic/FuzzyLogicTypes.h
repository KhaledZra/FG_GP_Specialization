#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "FuzzyLogicTypes.generated.h"

UENUM(BlueprintType)
enum class EFuzzyDecisionStatus : uint8
{
	NotEvaluated       UMETA(DisplayName = "Not Evaluated"),
	Selected           UMETA(DisplayName = "Selected"),
	NoValidCandidates  UMETA(DisplayName = "No Valid Candidates"),
	NoPositiveScore    UMETA(DisplayName = "No Positive Score"),
	InvalidInput       UMETA(DisplayName = "Invalid Input")
};

USTRUCT(BlueprintType)
struct GP_SPECIALIZATION_API FFuzzyNeedInput
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Fuzzy Logic")
	FGameplayTag NeedTag;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Fuzzy Logic")
	float CurrentValue = 0.0f;
};

USTRUCT(BlueprintType)
struct GP_SPECIALIZATION_API FFuzzyScoringSettings
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Fuzzy Logic|Settings")
	float MaxNeedValue = 100.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Fuzzy Logic|Settings")
	float UrgencyExponent = 2.0f;
};
