#pragma once

#include "CoreMinimal.h"
#include "GP_Specialization/Public/SmartObjects/SmartObjectTypes.h"
#include "UObject/Interface.h"
#include "SmartObjectProviderInterface.generated.h"

DECLARE_MULTICAST_DELEGATE_TwoParams(
	FOnSmartObjectClaimEnded,
	const FSmartObjectClaimHandle& /*Handle*/,
	ESmartObjectEndReason /*Reason*/
);

UINTERFACE(MinimalAPI, meta = (CannotImplementInterfaceInBlueprint))
class USmartObjectProviderInterface : public UInterface
{
	GENERATED_BODY()
};


class GP_SPECIALIZATION_API ISmartObjectProviderInterface
{
	GENERATED_BODY()

public:
	// Returns all placed objects in the room with their current post-upgrade advertised values
	virtual void GetAllAdvertisements(TArray<FSmartObjectAdvertisement>& OutAdvertisements) const = 0;

	// Try to claim a smart object
	virtual bool TryClaimObject(const FGuid& ObjectId, AActor* Claimer, FSmartObjectClaimHandle& OutHandle) = 0;

	// Start the actual interaction with the claimed object
	virtual bool StartInteraction(
		const FSmartObjectClaimHandle& Handle,
		TScriptInterface<ISmartObjectTargetInterface> Target
	) = 0;

	// Release the claimed object
	virtual void ReleaseClaim(const FSmartObjectClaimHandle& Handle) = 0;

	// Event that fires when a claim ends by complete, cancel or invalidation
	virtual FOnSmartObjectClaimEnded& OnClaimEnded() = 0;
};
