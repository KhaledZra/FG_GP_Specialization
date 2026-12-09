#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "GP_Specialization/Public/Interfaces/SmartObjectTargetInterface.h"
#include "UObject/Object.h"
#include "SmartObjectTypes.generated.h"

UENUM(BlueprintType)
enum class ESmartObjectEndReason : uint8
{
	Completed,   // Completed successfully
	Cancelled,   // Cancelled without completion
	Invalidated  // Object was destroyed or other reasons
};

USTRUCT(BlueprintType)
struct GP_SPECIALIZATION_API FSmartObjectClaimHandle
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly)
	FGuid ClaimToken;

	UPROPERTY(BlueprintReadOnly)
	FGuid ObjectId;

	bool IsValid() const { return ClaimToken.IsValid() && ObjectId.IsValid(); }

	// Overload == so we can compare handles
	bool operator==(const FSmartObjectClaimHandle& Other) const
	{
		return ClaimToken == Other.ClaimToken && ObjectId == Other.ObjectId;
	}
};

USTRUCT(BlueprintType)
struct GP_SPECIALIZATION_API FNeedEffectDelta
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FGameplayTag TargetTag;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float Magnitude = 0.f;
};

// Base struct for effects stored in UPrimaryDataAsset via FInstancedStruct
USTRUCT(BlueprintType)
struct GP_SPECIALIZATION_API FSmartObjectEffectBase
{
	GENERATED_BODY()

	virtual ~FSmartObjectEffectBase() = default;

	// Helps communicate to Fuzzy Logic and the AI Advisor
	virtual void AppendAdvertisedDeltas(TArray<FNeedEffectDelta>& OutDeltas, float UpgradeMultiplier) const {}

	// Apply the actual effect to the target
	virtual void Apply(UObject* TargetObject, float UpgradeMultiplier) const {}
};

// Concrete effect: modifies a single need/stat tag
USTRUCT(BlueprintType, meta = (DisplayName = "Modify Need / Tag Delta"))
struct GP_SPECIALIZATION_API FSmartObjectTagDeltaEffect : public FSmartObjectEffectBase
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    FGameplayTag TargetTag;

    UPROPERTY(EditAnywhere, BlueprintReadOnly)
    float BaseMagnitude = 25.f;

    virtual void AppendAdvertisedDeltas(TArray<FNeedEffectDelta>& OutDeltas, float UpgradeMultiplier) const override
    {
        if (TargetTag.IsValid())
        {
            OutDeltas.Add({ TargetTag, BaseMagnitude * UpgradeMultiplier });
        }
    }

    virtual void Apply(UObject* TargetObject, float UpgradeMultiplier) const override
    {
    	if (TargetTag.IsValid() && TargetObject && TargetObject->Implements<USmartObjectTargetInterface>())
    	{
    		ISmartObjectTargetInterface::Execute_ApplyTagDelta(TargetObject, TargetTag, BaseMagnitude * UpgradeMultiplier);
    	}
    }
};

USTRUCT(BlueprintType)
struct GP_SPECIALIZATION_API FSmartObjectUpgradeTier
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (ClampMin = "0"))
    int32 UpgradeCostGold = 50;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (ClampMin = "0.1"))
    float EffectMultiplier = 1.0f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (ClampMin = "0.1"))
    float DurationMultiplier = 1.0f;
};

// Data struct for required Fuzzy Logic, AI Advisor, and Debug Overlay
USTRUCT(BlueprintType)
struct GP_SPECIALIZATION_API FSmartObjectAdvertisement
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadOnly)
    FGuid ObjectId;

    UPROPERTY(BlueprintReadOnly)
    FName DisplayName = NAME_None;

    UPROPERTY(BlueprintReadOnly)
    FVector InteractionLocation = FVector::ZeroVector;

    UPROPERTY(BlueprintReadOnly)
    float DurationSeconds = 1.f;

    UPROPERTY(BlueprintReadOnly)
    int32 UpgradeLevel = 1;
	
	UPROPERTY(BlueprintReadOnly)
	bool bCanUpgrade = false;

	UPROPERTY(BlueprintReadOnly)
	int32 NextUpgradeCostGold = -1;

    UPROPERTY(BlueprintReadOnly)
    bool bIsClaimed = false;

    UPROPERTY(BlueprintReadOnly)
    FGameplayTagContainer RequiredTargetTags;

    UPROPERTY(BlueprintReadOnly)
    TArray<FNeedEffectDelta> AdvertisedDeltas;
};