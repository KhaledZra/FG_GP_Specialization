#pragma once

#include "CoreMinimal.h"
#include "GP_Specialization/Public/Interfaces/SmartObjectProviderInterface.h"
#include "Subsystems/WorldSubsystem.h"
#include "SmartObjectSubsystem.generated.h"

class USmartObjectComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(
	FOnSmartObjectClaimEndedBP,
	const FSmartObjectClaimHandle&, Handle,
	ESmartObjectEndReason, Reason
);

UCLASS(BlueprintType)
class GP_SPECIALIZATION_API USmartObjectSubsystem : public UWorldSubsystem, public ISmartObjectProviderInterface
{
	GENERATED_BODY()
	
public:
	// Lifecycle hooks called by USmartObjectComponent
	void RegisterSmartObject(USmartObjectComponent* Component);
	void UnregisterSmartObject(const FGuid& ObjectId);
	void NotifyInteractionEnded(const FGuid& ObjectId, ESmartObjectEndReason Reason);

	// ISmartObjectProviderInterface overrides
	UFUNCTION(BlueprintCallable, BlueprintPure = false, Category = "SmartObjects")
	virtual void GetAllAdvertisements(TArray<FSmartObjectAdvertisement>& OutAdvertisements) const override;
	
	UFUNCTION(BlueprintCallable, Category = "SmartObjects")
	virtual bool TryClaimObject(const FGuid& ObjectId, AActor* Claimer, FSmartObjectClaimHandle& OutHandle) override;
	
	UFUNCTION(BlueprintCallable, Category = "SmartObjects")
	virtual bool StartInteraction(
		const FSmartObjectClaimHandle& Handle,
		TScriptInterface<ISmartObjectTargetInterface> Target
	) override;
	
	UFUNCTION(BlueprintCallable, Category = "SmartObjects")
	virtual void ReleaseClaim(const FSmartObjectClaimHandle& Handle) override;
	
	UFUNCTION(BlueprintPure, Category = "SmartObjects|Debug")
	static FString FormatAdvertisement(const FSmartObjectAdvertisement& Ad);
	
	UFUNCTION(BlueprintCallable, Category = "SmartObjects")
	bool TryUpgradeObject(const FGuid& ObjectId);
	
	// Interface OnClaimEnded function only available in C++
	virtual FOnSmartObjectClaimEnded& OnClaimEnded() override { return ClaimEndedDelegate; }
	
	// Blueprint version of OnClaimEnded
	UPROPERTY(BlueprintAssignable, Category = "SmartObjects")
	FOnSmartObjectClaimEndedBP OnClaimEndedBP;

private:
	void BroadcastClaimEnded(const FSmartObjectClaimHandle& Handle, ESmartObjectEndReason Reason);
	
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
