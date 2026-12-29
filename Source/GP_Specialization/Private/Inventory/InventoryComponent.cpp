// Fill out your copyright notice in the Description page of Project Settings.


#include "Inventory/InventoryComponent.h"


UItemDataAssets* UInventoryComponent::RemoveItem(int32 CellIndex)
{
	if (!InventoryItems.Find(CellIndex)) return nullptr;

	TObjectPtr<UItemDataAssets> temp = InventoryItems[CellIndex];
	
	InventoryItems.Remove(CellIndex);
	OnInventoryChanged.Broadcast(CellIndex);

	return temp;
}

bool UInventoryComponent::AddItem(UItemDataAssets* ItemData, int32 TargetIndex)
{
	if (ItemData == nullptr) return false;
	if (TargetIndex < 0 || TargetIndex >= GetCapacity()) return false;
	if (InventoryItems.Find(TargetIndex)) return false;
	
	InventoryItems.Add(TargetIndex, ItemData);
	OnInventoryChanged.Broadcast(TargetIndex);
	return true;
}

UItemDataAssets* UInventoryComponent::GetItemAtCell(int32 cellIndex) const
{
	if (InventoryItems.Find(cellIndex))
	{
		return InventoryItems[cellIndex];
	}
	return nullptr;
}
