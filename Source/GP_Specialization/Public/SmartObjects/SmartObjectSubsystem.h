#pragma once

#include "CoreMinimal.h"
#include "GP_Specialization/Public/Interfaces/SmartObjectProviderInterface.h"
#include "Subsystems/WorldSubsystem.h"
#include "SmartObjectSubsystem.generated.h"

class USmartObjectComponent;

UCLASS()
class GP_SPECIALIZATION_API USmartObjectSubsystem : public UWorldSubsystem, public ISmartObjectProviderInterface
{
	GENERATED_BODY()
	
public:
	// Lifecycle hooks called by USmartObjectComponent
	void RegisterSmartObject(USmartObjectComponent* Component);
	void UnregisterSmartObject(const FGuid& ObjectId);
	void NotifyInteractionEnded(const FGuid& ObjectId, ESmartObjectEndReason Reason);

	// ISmartObjectProviderInterface overrides
	virtual void GetAllAdvertisements(TArray<FSmartObjectAdvertisement>& OutAdvertisements) const override;
	virtual bool TryClaimObject(const FGuid& ObjectId, AActor* Claimer, FSmartObjectClaimHandle& OutHandle) override;
	virtual bool StartInteraction(
		const FSmartObjectClaimHandle& Handle,
		TScriptInterface<ISmartObjectTargetInterface> Target
	) override;
	virtual void ReleaseClaim(const FSmartObjectClaimHandle& Handle) override;
	virtual FOnSmartObjectClaimEnded& OnClaimEnded() override { return ClaimEndedDelegate; }

private:
	struct FActiveClaim
	{
		FSmartObjectClaimHandle Handle;
		TWeakObjectPtr<AActor> Claimer;
	};

	TMap<FGuid, TWeakObjectPtr<USmartObjectComponent>> RegisteredObjects;
	TMap<FGuid, FActiveClaim> ClaimsByToken;
	TMap<FGuid, FGuid> ObjectToClaimToken;

	FOnSmartObjectClaimEnded ClaimEndedDelegate;
};
