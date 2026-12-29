#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Inventory/ItemDataAssets.h"
#include "EquipmentComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnEquipmentChanged,const TArray<FStatModifier>&,Modifiers);
UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class GP_SPECIALIZATION_API UEquipmentComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UEquipmentComponent();
	
	UPROPERTY(BlueprintAssignable)
	FOnEquipmentChanged OnEquipmentChanged;

protected:
	virtual void BeginPlay() override;

private:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = true))
	TMap<EEquipmentSlot, TObjectPtr<UItemDataAssets>> EquipmentSlots;

public:
	UFUNCTION(BlueprintCallable)
	bool EquipItem(UItemDataAssets* ItemDataAssets);
	
	UFUNCTION(BlueprintCallable)
	UItemDataAssets* UnequipItem(EEquipmentSlot EquipmentSlot);
	
	UFUNCTION(BlueprintPure)
	UItemDataAssets* GetEquippedItem(EEquipmentSlot EquipmentSlot) const;
	
	UFUNCTION(BlueprintCallable)
	TArray<FStatModifier> GetEquipmentModifiers() const;
};
