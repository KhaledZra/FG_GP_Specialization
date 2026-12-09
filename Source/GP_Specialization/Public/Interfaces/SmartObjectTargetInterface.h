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
	void ApplyTagDelta(FGameplayTag Tag, float Delta);

	// Get current value for a need/stat tag
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "SmartObjects")
	float GetTagValue(FGameplayTag Tag) const;

	// Gets owned tags
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "SmartObjects")
	void GetOwnedTags(FGameplayTagContainer& OutTags) const;
};
