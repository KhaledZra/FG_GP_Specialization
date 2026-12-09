#pragma once

#include "CoreMinimal.h"
#include "SmartObjectTypes.h"
#include "Components/SceneComponent.h"
#include "GP_Specialization/Public/Interfaces/SmartObjectTargetInterface.h"
#include "SmartObjectComponent.generated.h"

class USmartObjectDefinition;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSmartObjectUpgraded, int32, NewUpgradeLevel);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnSmartObjectInteractionEvent);

UCLASS(ClassGroup = (SmartObjects), meta = (BlueprintSpawnableComponent))
class GP_SPECIALIZATION_API USmartObjectComponent : public USceneComponent
{
	GENERATED_BODY()

public:
	USmartObjectComponent();

	const FGuid& GetObjectId() const { return ObjectId; }
	
	UFUNCTION(BlueprintPure, Category = "SmartObject")
	int32 GetUpgradeLevel() const { return UpgradeLevel; }
	
	const USmartObjectDefinition* GetDefinition() const { return Definition; }
	
	UFUNCTION(BlueprintPure, Category = "SmartObject")
	float GetInteractionProgress() const;

	UFUNCTION(BlueprintCallable, Category = "SmartObject")
	bool CanUpgrade() const;

	UFUNCTION(BlueprintCallable, Category = "SmartObject")
	bool Upgrade();

	FSmartObjectAdvertisement BuildAdvertisement(bool bIsClaimed) const;

	// Called internally by USmartObjectSubsystem
	bool BeginInteraction(const TScriptInterface<ISmartObjectTargetInterface>& Target);
	void AbortInteractionSilently();
	
	UPROPERTY(BlueprintAssignable, Category = "SmartObject")
	FOnSmartObjectUpgraded OnUpgraded;
	
	UPROPERTY(BlueprintAssignable, Category = "SmartObject")
	FOnSmartObjectInteractionEvent OnInteractionStarted;

	UPROPERTY(BlueprintAssignable, Category = "SmartObject")
	FOnSmartObjectInteractionEvent OnInteractionEnded;

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

private:
	void CompleteInteraction();
	void ApplyEffects(UObject* TargetObject) const;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SmartObject", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<USmartObjectDefinition> Definition;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SmartObject", meta = (ClampMin = "1", AllowPrivateAccess = "true"))
	int32 UpgradeLevel = 1;

	FGuid ObjectId;
	bool bIsInteracting = false;
	float InteractionElapsed = 0.f;
	float InteractionDuration = 1.f;
	TWeakObjectPtr<UObject> ActiveTarget;
};