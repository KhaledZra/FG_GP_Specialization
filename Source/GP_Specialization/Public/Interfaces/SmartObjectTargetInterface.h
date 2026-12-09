#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "GameplayTagContainer.h"
#include "SmartObjectTargetInterface.generated.h"

UINTERFACE(MinimalAPI, Blueprintable)
class USmartObjectTargetInterface : public UInterface
{
	GENERATED_BODY()
};


class GP_SPECIALIZATION_API ISmartObjectTargetInterface
{
	GENERATED_BODY()

public:
	// Apply delta to the target need/stat tag
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "SmartObjects")
	virtual void ApplyTagDelta(FGameplayTag Tag, float Delta) = 0;

	// Get current value for a need/stat tag
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "SmartObjects")
	virtual float GetTagValue(FGameplayTag Tag) const = 0;

	// Gets owned tags
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "SmartObjects")
	virtual void GetOwnedTags(FGameplayTagContainer& OutTags) const = 0;
};
