
#include "Inventory/InventoryContext.h"
#include "Inventory/InventoryComponent.h"
#include "GameFramework/Actor.h"


UInventoryContext::UInventoryContext()
{

	PrimaryComponentTick.bCanEverTick = false;


}

void UInventoryContext::BeginPlay()
{
	Super::BeginPlay();

	PlayerInventory = GetOwner()->FindComponentByClass<UInventoryComponent>();
	EquipmentInventory = GetOwner()->FindComponentByClass<UEquipmentComponent>();
}

bool UInventoryContext::PickupItem(UInventoryComponent* InventoryComponent, int32 CellIndex)
{
	if (!InventoryComponent || HeldItem) return false;

	HeldItem = InventoryComponent->RemoveItem(CellIndex);

	if (!HeldItem) return false;

	SourceInventory = InventoryComponent;
	OriginalCellIndex = CellIndex;

	return true;
}

bool UInventoryContext::PlaceItem(UInventoryComponent* InventoryComponent, int32 TargetIndex)
{
	if (!InventoryComponent || !HeldItem) return false;

	if (!InventoryComponent->AddItem(HeldItem, TargetIndex)) return false;

	return true;
}

void UInventoryContext::ClearHeldItem()
{
	HeldItem = nullptr;
	SourceInventory = nullptr;
	OriginalCellIndex = -1;
}

bool UInventoryContext::RetunrHeldItem()
{
	if (!HeldItem || !SourceInventory) return false;

	if (PlaceItem(SourceInventory, OriginalCellIndex))
	{
		ClearHeldItem();
		return true;
	}

	return false;
}

bool UInventoryContext::TryEquipFromInventory(int32 CellIndex)
{
	if (!PlayerInventory || !EquipmentInventory) return false;
	if (HeldItem) return false;
	
	UItemDataAssets* Item = PlayerInventory->GetItemAtCell(CellIndex);
	
	if (!Item )return false;
	if (!EquipmentInventory->EquipItem(Item)) return false;
		
	if (!PlayerInventory->RemoveItem(CellIndex))
	{
		EquipmentInventory->UnequipItem(Item->EquipmentSlot);
		return false;
	}
	
	return true;
}

bool UInventoryContext::TryUnequipToInventory(EEquipmentSlot Slot)
{
	if (!PlayerInventory || !EquipmentInventory) return false;
	if (HeldItem) return false;
	
	UItemDataAssets* Item = EquipmentInventory->GetEquippedItem(Slot);
	
	if (!Item) return false;
	
	for (int32 i = 0; i < PlayerInventory->GetCapacity(); i++)
	{
		if (PlayerInventory->GetItemAtCell(i)) continue;
		
		if (PlayerInventory->AddItem(Item, i))
		{
			if (!EquipmentInventory->UnequipItem(Slot))
			{
				PlayerInventory->RemoveItem(i);
				return false;
			}
			
			return true;
		}
	}
	
	return false;
}
