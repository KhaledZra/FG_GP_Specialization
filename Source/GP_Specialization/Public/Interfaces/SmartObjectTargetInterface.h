#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "GameplayTagContainer.h"
#include "SmartObjectTargetInterface.generated.h"

UINTERFACE(MinimalAPI, meta = (BlueprintNativeEvent))
class USmartObjectTargetInterface : public UInterface
{
	GENERATED_BODY()
};


class GP_SPECIALIZATION_API ISmartObjectTargetInterface
{
	GENERATED_BODY()

public:
	// Apply delta to the target need/stat tag
	virtual void ApplyTagDelta(FGameplayTag Tag, float Delta) = 0;

	// Get current value for a need/stat tag
	virtual float GetTagValue(FGameplayTag Tag) const = 0;

	// Gets owned tags
	virtual void GetOwnedTags(FGameplayTagContainer& OutTags) const = 0;
};
