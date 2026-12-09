#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "SmartObjectTypes.h"
#include "Engine/DataAsset.h"
#include "StructUtils/InstancedStruct.h"
#include "SmartObjectDefinition.generated.h"

UCLASS()
class GP_SPECIALIZATION_API USmartObjectDefinition : public UPrimaryDataAsset
{
	GENERATED_BODY()
    
public:
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "SmartObject")
    FName DisplayName = NAME_None;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "SmartObject", meta = (ClampMin = "0"))
    int32 PurchaseCostGold = 25;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "SmartObject", meta = (ClampMin = "0.1"))
    float BaseDurationSeconds = 3.0f;

    // The actor that is spawned when placed in the level
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "SmartObject")
    TSoftClassPtr<AActor> PlaceableActorClass;

    // Tags the that are required to be owned by the player
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "SmartObject")
    FGameplayTagContainer RequiredTargetTags;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "SmartObject", meta = (ExcludeBaseStruct))
    TArray<TInstancedStruct<FSmartObjectEffectBase>> Effects;

    // Index 0 = Level 1, so on.
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Upgrades")
    TArray<FSmartObjectUpgradeTier> UpgradeTiers;

    float GetEffectMultiplier(int32 Level) const
    {
        const int32 Index = Level - 1;
        return UpgradeTiers.IsValidIndex(Index) ? UpgradeTiers[Index].EffectMultiplier : 1.0f;
    }

    float GetEffectiveDuration(int32 Level) const
    {
        const int32 Index = Level - 1;
        const float Mult = UpgradeTiers.IsValidIndex(Index) ? UpgradeTiers[Index].DurationMultiplier : 1.0f;
        return FMath::Max(0.1f, BaseDurationSeconds * Mult);
    }

    int32 GetMaxUpgradeLevel() const
    {
        return FMath::Max(1, UpgradeTiers.Num());
    }
    
    // CurrentLevel = 1 looks up index 1 (which is Level 2's upgrade cost)
    UFUNCTION(BlueprintPure, Category = "Upgrades")
    int32 GetNextUpgradeCost(int32 CurrentLevel) const
    {
        return UpgradeTiers.IsValidIndex(CurrentLevel) ? UpgradeTiers[CurrentLevel].UpgradeCostGold : -1;
    }

    // For the AI Advisor
    void AppendBaseAdvertisedDeltas(TArray<FNeedEffectDelta>& OutDeltas, int32 Level = 1) const
    {
        const float Mult = GetEffectMultiplier(Level);
        for (const TInstancedStruct<FSmartObjectEffectBase>& Struct : Effects)
        {
            if (const FSmartObjectEffectBase* Effect = Struct.GetPtr<FSmartObjectEffectBase>())
            {
                Effect->AppendAdvertisedDeltas(OutDeltas, Mult);
            }
        }
    }

    virtual FPrimaryAssetId GetPrimaryAssetId() const override
    {
        return FPrimaryAssetId(FPrimaryAssetType(TEXT("SmartObjectDefinition")), GetFName());
    }
};
