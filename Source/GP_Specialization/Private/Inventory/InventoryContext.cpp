// Fill out your copyright notice in the Description page of Project Settings.


#include "Inventory/InventoryContext.h"

#include 	"Inventory/InventoryComponent.h"


// Sets default values for this component's properties
UInventoryContext::UInventoryContext()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;

	// ...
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
	
	if (!InventoryComponent->AddItem(HeldItem,TargetIndex)) return false;
	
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
	
	if (PlaceItem(SourceInventory,OriginalCellIndex))
	{
		ClearHeldItem();
		return true;
	}
	
	return false;
	
}
