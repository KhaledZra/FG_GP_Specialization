

#pragma once

#include "CoreMinimal.h"
#include "ItemDataAssets.h"
#include "Components/ActorComponent.h"
#include "Equipment/EquipmentComponent.h"
#include "InventoryContext.generated.h"

class UInventoryComponent;
UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class GP_SPECIALIZATION_API UInventoryContext : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UInventoryContext();
	
protected:
	virtual void BeginPlay() override;

private:
	UPROPERTY()
	TObjectPtr<UItemDataAssets> HeldItem = nullptr;

	UPROPERTY()
	TObjectPtr<UInventoryComponent> SourceInventory = nullptr;

	int32 OriginalCellIndex = -1;

	UPROPERTY()
	TObjectPtr<UEquipmentComponent> EquipmentInventory = nullptr;
	UPROPERTY()
	TObjectPtr<UInventoryComponent> PlayerInventory = nullptr;

public:
	UItemDataAssets* GetHeldItem() const { return HeldItem; }

	bool PickupItem(UInventoryComponent* InventoryComponent, int32 CellIndex);

	bool PlaceItem(UInventoryComponent* InventoryComponent, int32 TargetIndex);

	void ClearHeldItem();

	bool RetunrHeldItem();
	
	UFUNCTION(BlueprintCallable)
	bool TryEquipFromInventory(int32 CellIndex);
	
	UFUNCTION(BlueprintCallable)
	bool TryUnequipToInventory(EEquipmentSlot Slot);
};
